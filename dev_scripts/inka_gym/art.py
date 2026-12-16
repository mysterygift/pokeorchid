"""Inka City Gym (Frea, Ice): the tiles. The Cold Storage interior as it is (floors, ice, walls, containers, props), plus the
machines: one-cell-wide containers so a load can turn, steel decks at three heights, belts, pits with platform tracks,
coolant pools, and the crane.

Every metatile is (bottom, top) in kit.Art form, drawn only in the Cold Storage palettes. defs() lists them all with their
behaviours; nothing here writes to the tilesets."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [os.path.join(ROOT, "dev_scripts", d) for d in ("cold_storage_tileset", "tile_depth")]
import art_depth as D                                                 # noqa: E402
import art_interior as A                                              # noqa: E402
import kit                                                            # noqa: E402
from kit import Art, LAYER_COVERED, LAYER_NORMAL, Metatile            # noqa: E402

F, W, P = A.FLOOR, D.WALL, D.PROP
KINDS = {0: "Long", 1: "Step", 2: "Reefer"}
LEG = {"Long": A.C_RUST, "Step": A.C_AMBER, "Reefer": A.C_NAVY}


# ------------------------------------------------------------------ containers, three cells long, one wide
def box_h(kind):
    """the approved 3-cell container; the step one has a ladder on its long side, the reefer ice on its roof"""
    leg = LEG[kind]
    c = leg.__getitem__
    a = D.container_h(leg, 3, label=kind == "Long")
    if kind == "Reefer":
        ice_roof(a, c, 48, 16)
        a.blit(D.icicles(40, 1, 6).recolour({W["e"]: c("f"), W["i"]: c("i")}), 4, 16)
    if kind == "Step":
        ladder(a, c, 18, 10, 30)
    return a


def box_v(kind):
    """the same container end-on: 48 rows of roof, then the doors. Same parts as D.container_v, one cell wide"""
    leg = LEG[kind]
    c = leg.__getitem__
    w, top = 16, 48
    a = Art(w, 64)
    for y in range(top):
        a.rect(0, y, w - 1, y, c(D.ROOF[y % 8]))
    D.roof_frame(a, c, w, top)
    D.face(a, c, top, w, True)
    a.rect(4, top + 1, 11, top + 1, c("1")), a.rect(4, top + 2, 11, top + 11, c("3"))
    a.rect(7, top + 1, 7, top + 12, c("1"))
    for y in (top + 4, top + 9):
        a.rect(4, y, 11, y, c("2"))
    for bx in (5, 9):
        a.rect(bx, top, bx, top + 12, c("l")), a.rect(bx + 1, top, bx + 1, top + 12, c("M"))
    a.rect(5, top + 7, 10, top + 7, c("M")), a.rect(5, top + 8, 10, top + 8, c("d"))
    if kind == "Reefer":
        ice_roof(a, c, w, top)
    return a


def ice_roof(a, c, w, h):
    """a sheet of ice inside the roof's rim, the Cold Storage ice pattern in the container's own colours"""
    for y in range(3, h - 3):
        for x in range(3, w - 2):
            t = (x + y) % 16
            a.put(x, y, c("W") if t == 4 else c("f") if t in (3, 5, 11) else c("i"))


def ladder(a, c, x, y0, y1, w=12):
    """rungs standing 1 px proud of the side, hooked over the roof's edge"""
    for y in range(y0, y1 + 1):
        a.put(x + 1, y, c("l")), a.put(x + 2, y, c("d")), a.put(x + w - 3, y, c("l")), a.put(x + w - 2, y, c("d"))
        if (y - y0) % 4 == 1:
            a.rect(x + 3, y, x + w - 4, y, c("l")), a.rect(x + 3, y + 1, x + w - 4, y + 1, c("n"))


# ------------------------------------------------------------------ decks
# the higher the deck the paler its plates, and each height has its own edge paint: 1 yellow, 2 blue, 3 white (frosted)
DECK = {1: dict(base="c", line="b", lit="e", edge="y", shade="Y"),
        2: dict(base="e", line="c", lit="W", edge="i", shade="i"),
        3: dict(base="l", line="k", lit="W", edge="W", shade="j")}


def deck_top(h, open_):
    """steel planks, with a painted edge on every side in `open_` (letters NESW) where the deck stops"""
    s = DECK[h]
    a = Art(16, 16, F[s["base"]])
    for y in (3, 7, 11, 15):
        a.rect(0, y, 15, y, F[s["line"]])
    for y in (0, 4, 8, 12):
        a.rect(0, y, 15, y, F[s["lit"]])
    for x, y in ((3, 2), (12, 2), (7, 6), (3, 10), (12, 10), (7, 14)):
        a.put(x, y, F[s["line"]])
    e, d = F[s["edge"]], F[s["shade"]]
    if "N" in open_:
        a.rect(0, 0, 15, 0, F["a"]), a.rect(0, 1, 15, 2, e)
    if "S" in open_:
        a.rect(0, 12, 15, 14, e), a.rect(0, 15, 15, 15, d)
    if "W" in open_:
        a.rect(0, 0, 0, 15, F["a"]), a.rect(1, 1 if "N" in open_ else 0, 2, 15, e)
    if "E" in open_:
        a.rect(13, 1 if "N" in open_ else 0, 14, 15, e), a.rect(15, 0, 15, 15, F["K"])
    return a


def deck_face(foot, open_, lad=False):
    """one storey of the deck's side: matte riveted plate between posts. foot: it stands on the floor"""
    a = Art(16, 16, W["d"])
    a.rect(0, 0, 15, 0, W["n"]), a.rect(0, 1, 15, 1, W["a"])
    a.rect(0, 2, 15, 2, W["b"])
    a.rect(0, 7, 15, 7, W["a"]), a.rect(0, 8, 15, 8, W["b"])
    for x in (3, 12):
        a.put(x, 5, W["n"]), a.put(x, 11, W["n"])
    a.rect(0, 14, 15, 14, W["a"]), a.rect(0, 15, 15, 15, W["K"] if foot else W["n"])
    if "W" in open_:
        a.rect(0, 0, 0, 15, W["a"]), a.rect(1, 1, 2, 14, W["b"])
    if "E" in open_:
        a.rect(13, 1, 14, 14, W["a"]), a.rect(15, 0, 15, 15, W["K"])
    if lad:
        c = {"l": W["e"], "d": W["n"], "n": W["a"]}.__getitem__
        ladder(a, c, 2, 0, 15)
    return a


# ------------------------------------------------------------------ pits, tracks, platforms, pools, belts
def pit(north, west):
    """a sunken service channel: the floor's edge at the back, then the dark"""
    a = Art(16, 16, F["K"])
    for y in range(2, 16, 4):
        a.rect(0, y, 15, y, F["p"])
    if west:
        a.rect(0, 0, 1, 15, F["p"]), a.rect(2, 0, 2, 15, F["X"])
    if north:
        a.rect(0, 0, 15, 0, F["c"]), a.rect(0, 1, 15, 5, F["q"]), a.rect(0, 5, 15, 5, F["p"]), a.rect(0, 6, 15, 8, F["X"])
        for x in (3, 11):
            a.put(x, 3, F["K"])
    return a


def track(ways):
    """the platform's rails over the pit, to the sides in `ways`"""
    a = Art()
    for d in ways:
        if d in "EW":
            x0, x1 = (0, 7) if d == "W" else (8, 15)
            for y in (4, 10):
                a.rect(x0, y, x1, y, F["e"]), a.rect(x0, y + 1, x1, y + 1, F["a"])
        else:
            y0, y1 = (0, 7) if d == "N" else (8, 15)
            for x in (4, 10):
                a.rect(x, y0, x, y1, F["e"]), a.rect(x + 1, y0, x + 1, y1, F["a"])
    return a


ARROW = {"E": ["......#.....", "......##....", ".########...", ".#########..", ".########...", "......##....", "......#....."]}
ARROW["W"] = [r[::-1] for r in ARROW["E"]]


def arrow(d):
    """the painted floor arrow, 11 or so px"""
    pts = [(x - 5, y - 3) for y, r in enumerate(ARROW["E"]) for x, ch in enumerate(r) if ch == "#"]
    turn = {"E": lambda x, y: (x, y), "W": lambda x, y: (-x, y), "S": lambda x, y: (y, x), "N": lambda x, y: (y, -x)}[d]
    return {(7 + p[0], 7 + p[1]) for p in (turn(x, y) for x, y in pts)}


def platform(d):
    """the moving platform: a pale plate with its running direction painted on it"""
    a = Art()
    a.rect(0, 0, 15, 13, F["K"]), a.rect(0, 0, 14, 0, F["a"]), a.rect(0, 0, 0, 12, F["a"])
    a.rect(1, 1, 14, 12, F["e"]), a.rect(1, 1, 14, 1, F["W"]), a.rect(1, 1, 1, 12, F["W"])
    a.rect(1, 13, 14, 14, F["q"]), a.rect(0, 15, 15, 15, F["K"]), a.rect(0, 13, 0, 14, F["K"]), a.rect(15, 13, 15, 14, F["K"])
    for x, y in arrow(d):
        a.put(x, y - 1 if d in "NS" else y, F["Y"])
    return a


def pool(north, west):
    """liquid coolant, not walkable until a reefer freezes it"""
    a = Art(16, 16, F["i"])
    for x, y, n in ((2, 4, 5), (10, 7, 4), (4, 11, 6), (12, 14, 4), (0, 14, 2)):
        a.rect(x, y, min(15, x + n), y, F["j"])
    for x, y in ((4, 3), (6, 10), (11, 6)):
        a.rect(x, y, x + 1, y, F["k"])
    if west:
        a.rect(0, 0, 0, 15, F["q"]), a.rect(1, 0, 1, 15, F["p"])
    if north:
        a.rect(0, 0, 15, 2, F["q"]), a.rect(0, 3, 15, 3, F["p"])
    return a


def belt(d, frame=0):
    """a conveyor: rubber between two pale rails, chevrons running along it"""
    a = Art(16, 16, F["p"])
    vertical = d in "NS"
    for i in range(16):
        for k in range(3, 13):
            off = abs(k - 7.5)
            t = (i + (off if d in "ES" else -off) - frame * 2 * (1 if d in "ES" else -1)) % 8
            col = F["y"] if 3 <= t < 5 and 4 <= k <= 11 else F["q"] if 5 <= t < 6 and 4 <= k <= 11 else F["p"]
            a.put(*((k, i) if vertical else (i, k)), col)
    for k, ch in ((0, "c"), (1, "e"), (2, "K"), (13, "K"), (14, "c"), (15, "K")):
        a.rect(*((k, 0, k, 15) if vertical else (0, k, 15, k)), F[ch])
    return a


def bay_marks(corner):
    """the yellow corner marks that show where a container can stand"""
    a = A.deck()
    x, y = (1, 13) ["E" in corner], (1, 13) ["S" in corner]
    a.rect(x, 1 if y == 1 else 6, x + 1, 9 if y == 1 else 14, F["y"])
    a.rect(1 if x == 1 else 6, y, 9 if x == 1 else 14, y + 1, F["y"])
    return a


# ------------------------------------------------------------------ crane mast and panels
AM = A.C_AMBER


def mast(part):
    """the crane's column, one cell wide and three high: foot, shaft, shaft, head"""
    a, c = Art(), AM.__getitem__
    if part == "Top":
        a = Art(16, 16, None)
        for y in range(16):
            for x in range(16):
                if min(x, 15 - x) + min(y, 15 - y) >= 2:
                    a.put(x, y, c("M") if 3 <= x <= 12 and 3 <= y <= 12 else c("3"))
        a.rect(2, 0, 13, 0, c("2")), a.rect(1, 1, 14, 1, c("5")), a.rect(0, 2, 0, 13, c("2")), a.rect(1, 2, 1, 13, c("5"))
        a.rect(15, 2, 15, 13, c("K")), a.rect(4, 4, 11, 11, c("d")), a.rect(5, 5, 10, 10, c("l"))
        a.rect(1, 14, 14, 14, c("4")), a.rect(2, 15, 13, 15, c("2"))
        return a
    a.rect(2, 0, 13, 15, c("3")), a.rect(2, 0, 2, 15, c("2")), a.rect(3, 0, 4, 15, c("5"))
    a.rect(11, 0, 12, 15, c("2")), a.rect(13, 0, 13, 15, c("K"))
    for y in range(0, 16, 8):                             # lattice between the corner posts, matte
        for k in range(6):
            a.put(5 + k, y + k, c("1")), a.put(10 - k, y + k, c("1"))
        a.rect(5, y + 7, 10, y + 7, c("2"))
    if part == "Foot":
        a.rect(0, 8, 15, 15, c("M")), a.rect(0, 8, 15, 8, c("l")), a.rect(0, 8, 0, 15, c("d"))
        a.rect(1, 11, 14, 14, c("d")), a.rect(15, 8, 15, 15, c("K")), a.rect(0, 15, 15, 15, c("K"))
        for x in (3, 12):
            a.put(x, 9, c("n"))
    return a


def doorway():
    """the way to the next hall, set in the wall: a steel frame and the clear plastic strips of a cold store"""
    a = D.wall()
    a.rect(0, 4, 15, 31, W["a"]), a.rect(0, 4, 15, 4, W["e"]), a.rect(0, 5, 0, 31, W["e"]), a.rect(15, 5, 15, 31, W["n"])
    a.rect(1, 5, 14, 6, W["c"]), a.rect(1, 7, 14, 7, W["n"]), a.rect(2, 8, 13, 31, W["N"])
    for x in (2, 5, 8, 11):                               # strips, the dark hall behind showing at the joints and the foot
        a.rect(x, 8, x + 1, 28, W["I"]), a.rect(x, 8, x, 27, W["i"])
    a.rect(2, 8, 13, 9, W["n"])
    return a


SCREEN = {"Crane": [".##...", "..#.#.", "..###.", "......"], "Belt": ["......", ".#..#.", "######", ".#..#."], "Plat": ["..##..", ".####.", "......", ".####."],
          "Reset": [".###..", ".#..#.", ".#.##.", "..#..."]}


def panel(kind):
    """the Cold Storage console with a picture of what it works on its screen"""
    a, base = D.console(True)
    a.rect(2, 2, 7, 6, W["n"])
    for y, r in enumerate(SCREEN[kind]):
        for x, ch in enumerate(r):
            if ch == "#":
                a.put(2 + x, 2 + y, W["y"] if kind != "Reset" else W["r"])
    return a, base


# ------------------------------------------------------------------ the list
def flags(n):
    return "".join(ch for i, ch in enumerate("NESW") if n >> i & 1)


def over(a, b):
    """b drawn on a copy of a"""
    return a.copy().blit(b)


def defs():
    """[kit.Metatile]. `walk` is not used here: the painter sets collision and height per map cell"""
    mb = kit.behaviours()
    out = []

    def add(label, bottom, top=None, beh="MB_NORMAL", layer=None):
        layer = layer if layer is not None else LAYER_COVERED if beh == "MB_ICE" or top is not None else LAYER_NORMAL
        out.append(Metatile(label, bottom, top, mb[beh], layer))

    plate, ice = A.deck(), A.ice(0)
    for name, base, beh in (("Floor", plate, "MB_NORMAL"), ("Ice", ice, "MB_ICE")):
        add(name, base, None, beh)
        for s, n, w in (("N", 1, 0), ("W", 0, 1), ("NW", 1, 1)):
            add(f"{name}_Shade{s}", A.shaded(base, north=bool(n), west=bool(w)), None, beh)
    add("Ice_B", A.ice(1), None, "MB_ICE")
    under = plate.copy()
    under.px = [[A.SHADE.get(c, c) for c in r] for r in under.px]
    add("Floor_Under", under)
    add("Floor_Hazard", A.hazard()), add("Floor_Frost", A.frosty()), add("Floor_Drain", A.drain())
    add("Exit", A.exit_mat(), None, "MB_SOUTH_ARROW_WARP"), add("Void", A.void())
    for c in ("NW", "NE", "SW", "SE"):
        add("Bay_" + c, bay_marks(c))
    for lab in ("N", "S", "W", "E", "NW", "NE", "SW", "SE", "Fill"):
        add("Cap_" + lab, D.cap(lab))
    for name, a in (("Wall", D.wall()), ("Wall_Pipes", D.wall_pipes()), ("Wall_Frost", D.wall_frost()), ("Wall_Gauge", D.wall_gauge())):
        add(name + "_Upper", a.cell(0, 0)), add(name + "_Lower", a.cell(0, 1))
    for name, row in (("Upper", 0), ("Lower", 1)):
        add("Door_" + name, doorway().cell(0, row), None, "MB_NON_ANIMATED_DOOR" if row else "MB_NORMAL")
    add("Wall_Mid", D.wall().crop(0, 6))
    v = D.wall_vent()
    for cx, col in enumerate("LR"):
        add("Wall_Vent_Upper_" + col, v.cell(cx, 0)), add("Wall_Vent_Lower_" + col, v.cell(cx, 1))
    # containers: solid ones under the sprites, and "Over" ones that a walker on the floor passes behind or beneath
    for kind in LEG:
        h, vv, beh = box_h(kind), box_v(kind), "MB_ICE" if kind == "Reefer" else "MB_NORMAL"
        for ry, row in enumerate(("Top", "Face")):
            for cx, col in enumerate("LMR"):
                a, b = h.cell(cx, ry), beh if row == "Top" else "MB_NORMAL"
                add(f"{kind}_H_{row}_{col}", a, None, b), add(f"{kind}_H_{row}_{col}_Over", plate, a, b, LAYER_NORMAL)
        for ry, row in enumerate(("Top_N", "Top_M", "Top_S", "Face_S")):
            a, b = vv.cell(0, ry), beh if ry < 3 else "MB_NORMAL"
            add(f"{kind}_V_{row}", a, None, b), add(f"{kind}_V_{row}_Over", plate, a, b, LAYER_NORMAL)
    for h in DECK:
        for n in range(16):
            add(f"Deck{h}_{flags(n)}", deck_top(h, flags(n)))
    for foot in (0, 1):
        for n, o in enumerate(("", "E", "W", "EW")):
            add(f"Side{'Foot' if foot else 'Mid'}_{o}", deck_face(foot, o))
            add(f"Side{'Foot' if foot else 'Mid'}_{o}_Ladder", deck_face(foot, o, True))
    for n in range(4):
        add(f"Pit_{'N' * (n & 1)}{'W' * (n >> 1)}", pit(n & 1, n >> 1)), add(f"Pool_{'N' * (n & 1)}{'W' * (n >> 1)}", pool(n & 1, n >> 1))
    for n in range(2):                                    # every way the rails can meet, with and without the pit's back wall
        for k in range(16):
            add(f"Track{'_' if n else ''}_{flags(k)}", pit(n, 0), track(flags(k)))
    for d in "NESW":
        add("Platform_" + d, pit(0, 0), platform(d))
        add("Belt_" + d, belt(d), None, {"N": "MB_WALK_NORTH", "E": "MB_WALK_EAST", "S": "MB_WALK_SOUTH", "W": "MB_WALK_WEST"}[d])
    for part in ("Foot", "Shaft"):
        add("Mast_" + part, plate, mast(part))
    add("Mast_Top", plate, mast("Top"))
    for kind in SCREEN:
        prop, base = panel(kind)
        for h in (0, 1, 2, 3):
            floor = plate if h == 0 else deck_top(h, "")
            add(f"Panel_{kind}_{h}", *D.stand((prop, base), floor))
    for name, p in (("Crate", D.crate()), ("IceBlock", D.ice_block()), ("Barrel", D.barrel()), ("Cone", D.cone()), ("FishBoxes", D.fish_boxes())):
        add(name, *D.stand(p, plate))
    return out


LEGENDS = D.LEGENDS


def pack():
    ds = defs()
    pk = kit.Packer(LEGENDS)
    data, attrs = pk.pack(ds)
    return pk, data, attrs, ds


if __name__ == "__main__":
    from PIL import Image
    pk, data, attrs, ds = pack()
    print("tiles", pk.bank.new_count + 1, "metatiles", len(ds))
    cols = 24
    im = Image.new("RGB", (cols * 17, (len(ds) // cols + 1) * 17), (90, 0, 90))
    for i, m in enumerate(data):
        im.paste(pk.render_metatile(m).convert("RGB"), (i % cols * 17, i // cols * 17))
    kit.up(im, 3).save(sys.argv[1])
