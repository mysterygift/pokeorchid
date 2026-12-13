"""gTileset_OrchardAvenue and the avenue's layout (docs/orchid/orchard_avenue.md).

Reads the INSTALLED gTileset_HawkerCentre, so rerun this after that tileset changes. The shell, the cafe and the
florist are the hawker centre's, the signs come from signs.py and the shutter is the Cold Storage's roller door
(gTileset_TosaPort) with its slats repeated.

Counter goods follow the hawker centre's 3/4 view pass (hawker_tileset/art_depth.py) and use its helpers: solids are
their footprint pulled upwards with the top in full, everything stands on the counter's top face (checked in stand())
with a shadow to the lower right, and outlines are lighter along the top and left. The shutter closes onto the counter,
so the counter's top still shows.

Metatile ids:
  0x200-0x23F   the hawker centre's own, same ids: floors, rails, stall shell, furniture
  0x240-0x2DF   the stalls, 4x4 each (3 columns of stall and its right pillar), two across the Porymap picker:
                id = 0x240 + type / 2 * 32 + type % 2 * 4 + row * 8 + column, type = ORCHARD_SHOP_*, 0 = shuttered
                src/orchard_avenue.c relies on this.
  0x2E0-0x2E5   the arrivals board, 3x2: the station's departure board (gTileset_UrbanInterior) made wider and stood on
                two posts

usage: .venv/bin/python dev_scripts/orchard_avenue/build.py [--paint-layout]
  overwrites data/tilesets/secondary/orchard_avenue (and any Porymap edits to it)
  --paint-layout   also overwrites data/layouts/ChanguAirport_OrchardAvenue
"""
import os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [HERE, os.path.join(ROOT, "dev_scripts/rail_tileset"), os.path.join(ROOT, "dev_scripts/hawker_tileset")]
import tsio             # noqa: E402
import kit as K         # noqa: E402
import signs            # noqa: E402
import art_depth as D   # noqa: E402

HAWKER = tsio.Pair("primary/building", "secondary/hawker_centre")
PORT = tsio.Pair("primary/general", "secondary/tosa_port")
STATION = tsio.Pair("primary/building", "secondary/urban_interior")
K.TS_DIR = os.path.join(ROOT, "data/tilesets/secondary/orchard_avenue")
K.PALETTES = {s: [K.BLACK] + [K.snap(c) for c in HAWKER.s.pals[s][1:]] for s in (6, 7, 8)}
K.PALETTES.update({s: [K.BLACK] + list(leg.values()) for s, leg in signs.PALETTES.items()})
assert all(len(p) <= 16 for p in K.PALETTES.values())

SHOPS = [None, "Raffle", "Salon", "Dojo", "Market", "Florist", "Antiques", "Cafe", "Nursery"]   # ORCHARD_SHOP_* order
OWN = {"Cafe": "Kopi", "Florist": "Berry"}                                                  # hawker stalls used whole
HID = {}
for line in open(os.path.join(ROOT, "include/constants/metatile_labels.h")):
    if line.startswith("#define METATILE_HawkerCentre_"):
        name, val = line.split()[1:3]
        HID[name[len("METATILE_HawkerCentre_"):]] = int(val, 16)


def layer(pair, mid, n):
    """one layer of a metatile as Art, or None if it is empty"""
    a = K.Art()
    for q, e in enumerate(pair.meta(mid)[n * 4:n * 4 + 4]):
        t, pal = pair.tile(e & 0x3FF), pair.pal(e >> 12)
        for y in range(8):
            for x in range(8):
                c = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                if c:
                    a.put((q & 1) * 8 + x, (q >> 1) * 8 + y, K.snap(pal[c]))
    return None if a.empty() else a


def solid(a):
    """index 0 shows as black where nothing is drawn behind it"""
    out = K.Art(16, 16, None)
    for y in range(16):
        for x in range(16):
            out.px[y][x] = a.px[y][x] if a else None
    return out


def hawker(name):
    mid = HID[name] if isinstance(name, str) else name
    attr = HAWKER.attr(mid)
    return K.Metatile(hex(mid), layer(HAWKER, mid, 0), layer(HAWKER, mid, 1), attr & 0xFF, attr >> 12)


def sign_parts(shop):
    spec = next(s for s in signs.SIGNS if s[0] == shop)
    im = signs.sign(*spec[1:]).load()
    out = []
    for col in range(3):
        a = K.Art()
        for y in range(1, 16):                     # row 0 is the strip above the sign: the fascia behind shows there
            for x in range(16):
                a.put(x, y, im[col * 16 + x, y])
        out.append(a)
    return out


COUNTER_TOP = 8             # the counter's top face is rows 0-8; its front edge and front are below


def laid(shop, w, h, x, y):
    """the shop's sign icon as an object: outline lighter along the top and left"""
    _, pal, _, path, _, colours = next(s for s in signs.SIGNS if s[0] == shop)
    leg, a = signs.PALETTES[pal], K.Art()
    icon = signs.cut(path, w, h)
    put = {(i, j): signs.match(c, leg, colours) for j, row in enumerate(icon) for i, c in enumerate(row) if c}
    for (i, j), c in put.items():
        if c == leg["K"] and ((i - 1, j) not in put or (i, j - 1) not in put):
            c = leg["d"]
        a.put(x + i, y + j, c)
    return a, [(x + i, y + j) for i, j in put if (i, j + 1) not in put or (i + 1, j) not in put]


def goods(shop):
    """(left, right): each (Art, cells to cast a shadow from)"""
    leg = signs.PALETTES[next(s for s in signs.SIGNS if s[0] == shop)[1]]
    a = K.Art()
    if shop == "Raffle":                           # a ticket, and the draw tub
        left = laid(shop, 14, 9, 1, 0)
        right = D.pan(a, leg, 2, 0, 11, 5, 3, ["U", "U", "u"], [(3, 2, "W"), (6, 2, "W"), (5, 3, "W"), (8, 3, "c")])
    elif shop == "Salon":                          # a ribbon, and bottles
        left = laid(shop, 13, 9, 1, 0)
        right = a, D.drums(a, leg, [(1, 1, "j", "jGg", "g", "K"), (6, 1, "h", "hAa", "a", "K"),
                                    (11, 1, "j", "jGg", "g", "K")])
    elif shop == "Dojo":                           # a glove, and tins
        left = laid(shop, 10, 9, 3, 0)
        right = a, D.drums(a, leg, [(2, 0, "h", "hAa", "a", "K"), (8, 0, "j", "jGg", "g", "K")], w=5, d=4, h=4)
    elif shop == "Market":                         # a ball, and sprays
        ball = K.art(leg, """
...addd...
..arrrrr..
.aWWrrrrK.
.aWrrrrrK.
arrrKKrrrK
dKKKWWKKKK
.dWWKKWlK.
..dWllMK..
...KKKK...
""".replace("M", "d"), w=10)
        left = K.Art()
        left.blit(ball, 3, 0)
        left = left, [(3 + x, y) for x in range(10) for y in range(9) if ball.px[y][x] and (x > 6 or y > 6)]
        right = a, D.drums(a, leg, [(1, 1, "h", "hAa", "a", "K"), (6, 1, "j", "jGg", "g", "K"),
                                    (11, 1, "h", "hAa", "a", "K")])
    elif shop == "Antiques":                       # an urn, and a chest
        left = laid(shop, 10, 9, 3, 0)
        mouth = D.oval(8, 3)                       # you can see into it
        for x, y in mouth:
            left[0].put(4 + x, y, leg["X" if (x, y) in D.ring(mouth) else "K"])
        box = D.slab(13, 5)
        D.extrude(a, 1, 0, box, 3, [leg["h"], leg["A"]], [leg["A"], leg["A"], leg["a"]], leg["a"], leg["K"], lip=leg["h"])
        for y in range(1, 7):
            a.put(4, y, leg["a"]), a.put(10, y, leg["a"])
        a.put(7, 5, leg["W"]), a.put(7, 6, leg["K"])
        right = a, [(1 + i, j + 3) for i, j in box]
    else:                                          # an egg, and a nest of them
        left = laid(shop, 8, 9, 4, 0)
        nest = D.oval(13, 6)
        D.extrude(a, 1, 0, nest, 2, [leg["a"]], [leg["h"], leg["A"], leg["a"]], leg["a"], leg["K"], lip=leg["h"])
        for x, y in ((3, 1), (6, 1), (9, 1)):
            for i, j in D.oval(4, 4):
                a.put(x + i, y + j, leg["y" if i == 3 or j == 3 else "j" if (i, j) == (2, 1) else "c"])
        right = a, [(1 + i, j + 2) for i, j in nest]
    return stand(left), stand(right)


def stand(thing):
    """goods stand on the counter: nothing may reach its front edge"""
    a, cells = thing
    assert all(a.px[y][x] is None for y in range(COUNTER_TOP + 1, 16) for x in range(16)), "hangs over the front"
    assert cells, "no shadow"
    return thing


def counter(shop, thing):
    """the steel counter with the sign's colour along it"""
    _, pal, ramp = next(s for s in signs.SIGNS if s[0] == shop)[:3]
    leg = signs.PALETTES[pal]
    base = hawker("Counter_Berry_Mid")
    pink = [signs.PALETTES[12][c] for c in "aAh"]
    top = base.top.recolour(dict(zip(pink, (leg[c] for c in signs.H.RAMP[ramp].values()))))
    steel = base.bottom
    if thing:
        steel = D.cast(steel.copy(), thing[1])
        top.blit(thing[0], 0, 0)
    return K.Metatile("", steel, top, base.behaviour, base.layer)


def shutter():
    """the Cold Storage's 2x2 roller door as 3x2 metatiles, in the stall shell's palette"""
    src = [[None] * 32 for _ in range(32)]
    for i, mid in enumerate((0x3AB, 0x3AC, 0x3AD, 0x3AE)):
        for n in (0, 1):
            a = layer(PORT, mid, n)
            for y in range(16) if a else ():
                for x in range(16):
                    if a.px[y][x]:
                        src[i // 2 * 16 + y][i % 2 * 16 + x] = a.px[y][x]
    rows = [6, 6, 6, 7, 8] + [9, 10, 11, 12] * 5 + [25, 26, 27] + [28, 29, 30, 31]
    cols = [0, 1] + [2 + x % 6 for x in range(44)] + [30, 31]
    assert len(rows) == 32 and len(cols) == 48
    shell = K.PALETTES[7][1:]
    big = K.Art(48, 32)
    for y, sy in enumerate(rows):
        for x, sx in enumerate(cols):
            big.px[y][x] = signs.nearest(src[sy][sx], shell)
    for y in (21, 22):                             # the handle, in the middle of the last slat
        for x in range(13, 19):
            big.px[5 + 16 + y - 21][21 + x - 13] = signs.nearest(src[y][x], shell)
    return big


def stall(shop):
    """rows of 4 metatiles: sign, back wall, floor, counter; the last column is the pillar"""
    if shop is None:
        blank = [K.Art(16, 16) for _ in range(3)]
        frame = signs.sign(9, "A", None, (0, 0), "").load()
        ramp = dict(zip([signs.PALETTES[9][c] for c in "aAh"], [signs.PALETTES[9][c] for c in "dll"]))
        steel = signs.PALETTES[9]
        for col in range(3):
            for y in range(1, 16):
                for x in range(16):
                    c = ramp.get(frame[col * 16 + x, y], frame[col * 16 + x, y])
                    blank[col].put(x, y, steel["d"] if c == steel["W"] else c)
        door, fascia = shutter(), hawker("Fascia")
        rows = [[K.Metatile("", fascia.bottom, b, 0, K.LAYER_COVERED) for b in blank]]
        rows += [[K.Metatile("", door.crop(c * 16, r * 16), None, 0, K.LAYER_NORMAL) for c in range(3)] for r in range(2)]
        bare = hawker("Counter_Berry_Mid")         # the shutter's shadow falls along the back of the counter
        steel = D.shadow(bare.bottom.copy(), 0, 0, {(x, y) for x in range(16) for y in (0, 1, 2)})
        rows += [[K.Metatile("", steel, None, 0, K.LAYER_NORMAL) for _ in range(3)]]
    elif shop in OWN:
        n = OWN[shop]
        wall = ("BackWall_Bowls", "BackWall_Menu", "BackWall_Utensils") if n == "Kopi" else \
               ("BackWall_Berry", "BackWall_Menu", "BackWall_Berry")
        rows = [[hawker("Sign_%s_%s" % (n, p)) for p in "LMR"], [hawker(w) for w in wall],
                [hawker("Kit_%s_L" % n), hawker("KitchenFloor"), hawker("Kit_%s_R" % n)],
                [hawker("Counter_%s_%s" % (n, p)) for p in ("L", "Mid", "R")]]
    else:
        fascia = hawker("Fascia")
        left, right = goods(shop)
        rows = [[K.Metatile("", fascia.bottom, p, 0, K.LAYER_COVERED) for p in sign_parts(shop)],
                [hawker("BackWall_Shelf"), hawker("BackWall_Menu"), hawker("BackWall_Shelf")],
                [hawker("KitchenFloor") for _ in range(3)],
                [counter(shop, left), counter(shop, None), counter(shop, right)]]
    return [r + [hawker("Pillar_" + p)] for r, p in zip(rows, ("Top", "Plate", "Mid", "Base"))]


def arrivals_board():
    """2 rows of 3 metatiles. The writing is the station board's own, on a longer board"""
    k, d, l, s, w, _, _, _, navy, night, _, teal, mid, pale, yellow = K.PALETTES[7][1:]
    src = {}
    for i, name in enumerate((0x2D9, 0x2DA)):
        a = layer(STATION, name, 1)
        for y in range(16):
            for x in range(16):
                src[i * 16 + x, y] = a.px[y][x]
    a = K.Art(48, 32)

    def rect(x, y, w_, h, c):
        for j in range(y, y + h):
            for i in range(x, x + w_):
                a.put(i, j, c)

    def writing(y, row, rows, colour, gap):
        """part of the station board's face: its left end, some of it again, then its right end"""
        for j in range(rows):
            for x, sx in [(5 + i, 5 + i) for i in range(14)] + [(21 + i, 11 + i) for i in range(gap)] + \
                         [(38 + i, 23 + i) for i in range(5)]:
                c = src[sx - 1, row + j]
                if c and sum(c) > 400:
                    a.put(x, y + j, colour)

    for x in (6, 38):                              # the posts, like the hall's bollards
        rect(x, 22, 4, 8, s), rect(x + 3, 22, 1, 8, l), rect(x, 22, 4, 1, d)
        rect(x, 26, 4, 3, mid), rect(x, 26, 4, 1, pale), rect(x + 3, 27, 1, 2, teal)
        rect(x - 1, 22, 1, 8, d), rect(x + 4, 22, 1, 8, k), rect(x, 30, 4, 1, k)
    rect(2, 0, 44, 1, d), rect(1, 1, 1, 21, d), rect(46, 1, 1, 21, k), rect(2, 22, 44, 1, k)
    rect(2, 1, 44, 3, s)                           # its top, seen from above
    rect(2, 4, 44, 18, l), rect(45, 4, 1, 18, d), rect(2, 21, 44, 1, d)
    rect(4, 5, 40, 15, night), rect(4, 5, 40, 4, teal)
    writing(6, 5, 1, w, 0)
    for n, y in enumerate((10, 15)):
        writing(y, 8, 2, yellow, 0 if n else 8), writing(y + 3, 11, 1, l, 8 if n else 0)
    for x in (1, 46):
        a.px[0][x] = None
    under = {(x, y) for x0 in (6, 38) for x in range(x0, x0 + 8) for y in range(28, 32)}
    out = []
    for row in range(2):
        for col in range(3):
            floor = solid(hawker("Floor").bottom)
            D.shadow(floor, -col * 16, -row * 16, under)
            out.append(K.Metatile("", floor, a.crop(col * 16, row * 16), 0, K.LAYER_COVERED))
    return out


def metatiles():
    out = [hawker(0x200 + i) for i in range(0x40)]
    void = hawker("Void")
    stalls = [stall(s) for s in SHOPS] + [[[void] * 4] * 4]
    for pair in range(0, len(stalls), 2):
        for row in range(4):
            out += stalls[pair][row] + stalls[pair + 1][row]
    assert len(out) == 0xE0
    return out + arrivals_board()


W, H, DOOR = 35, 13, 17
LAYOUT = os.path.join(ROOT, "data/layouts/ChanguAirport_OrchardAvenue")


def paint():
    """(metatile label or id, walkable) per block; every plot is shuttered, the game draws the open shops"""
    g = [[("Floor", True)] * W for _ in range(H)]

    def put(x, y, what, walk=False):
        g[y][x] = (what, walk)

    for y in range(H):
        put(0, y, "Void"), put(W - 1, y, "Void")
    for y, part in enumerate(("Top", "Plate", "Mid", "Base")):
        put(1, y, "Pillar_" + part)
        for plot in range(8):
            for c in range(4):
                put(2 + plot * 4 + c, y, 0x240 + y * 8 + c)
    for x in range(2, W - 2):
        put(x, 4, "Walkway_ShadeN", True)
        put(x, H - 1, "Edge_S_Rail")
    put(1, 4, "Walkway_Edge_W_Rail"), put(W - 2, 4, "Walkway_Edge_E_Rail")
    for y in range(5, H - 1):
        put(1, y, "Edge_W_Rail"), put(W - 2, y, "Edge_E_Rail")
    put(1, H - 1, "Edge_SW"), put(W - 2, H - 1, "Edge_SE")
    for x in (5, 10, 24, 29):
        put(x, H - 2, "RoofPillar_Top", True), put(x, H - 1, "RoofPillar_Base")
    for x in (6, 12, 22, 28):                      # somewhere to sit
        put(x - 1, 8, "Stool"), put(x, 8, "Table"), put(x + 1, 8, "Stool")
    for i in range(6):
        put(8 + i % 3, 7 + i // 3, 0x2E0 + i)
    for x in (15, 19, 2, W - 3):
        put(x, H - 2, "PottedPalm")
    put(13, H - 2, "Bin"), put(21, H - 2, "Bin")
    for y in range(5, H - 1):                      # the way in
        put(DOOR, y, "Walkway", True)
    put(DOOR, H - 1, "Exit_Steps", True)
    return g


def block(what, walk):
    return (HID[what] if isinstance(what, str) else what) | (0x3000 if walk else 0x0400)


def main(argv):
    defs = metatiles()
    bank, data, attrs = K.pack(defs)
    assert len(bank.tiles) <= 512, len(bank.tiles)
    K.write_tileset(bank, data, attrs)
    print(len(bank.tiles), "tiles,", len(data), "metatiles")
    if "--paint-layout" in argv:
        os.makedirs(LAYOUT, exist_ok=True)
        blocks = [block(*b) for row in paint() for b in row]
        open(os.path.join(LAYOUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(blocks), *blocks))
        open(os.path.join(LAYOUT, "border.bin"), "wb").write(struct.pack("<4H", *[block("Void", False)] * 4))
        print("painted", W, "x", H)


if __name__ == "__main__":
    main(sys.argv[1:])
