"""The farm's later stages, as two more layouts the game copies pieces out of (Allotment_DrawFarm in src/allotment.c):

  PinestampAllotments           the farm overgrown, with nothing built. The map the player walks on
  PinestampAllotments_Cleared   pieces 1 to 4 cleared
  PinestampAllotments_Built     the same with all seven upgrades

Clearing a piece copies its rectangle (LAND) from Cleared. An upgrade copies its own (UPGRADES) from Built. Roads and tree tops that are cut
through at the edge of a piece are then tidied up by tidy(), which the game does in the same way.
So any of the three can be edited in Porymap: what's drawn inside a rectangle is what appears.

Run:   .venv/bin/python dev_scripts/pinestamp_allotments/stages.py              -> checks every combination, and draws mockups/stage_*.png
       ... stages.py --install    -> writes the two layouts, if they aren't there yet (--again to write over them)
"""
import itertools, os, struct, sys
import world as W
import install_map as I

NAMES = ("PinestampAllotments_Cleared", "PinestampAllotments_Built")
ROCK, GRASS = 0x0e0, W.GRASS
# upgrade: (the piece it needs, its rectangles). The same as sUpgradeRects in src/allotment.c
UPGRADES = {"scarecrow": (1, [(27, 24, 27, 25)]), "shed": (2, [(14, 9, 14, 9), (18, 9, 18, 9), (20, 7, 21, 7)]), "compost": (2, [(20, 9, 21, 10)]),
            "barn": (2, [(3, 2, 11, 7)]), "sprinklers": (2, [(2, 9, 2, 10)]), "greenhouse": (4, [(22, 31, 26, 34)]), "tractor": (2, [(5, 11, 7, 11)])}
BEDS = {W.B1: 0, W.B2: 1, W.B3: 3, W.B4: 4}                                          # and the piece each is on
ROAD = {W.SAND + a + b for a in (-8, 0, 8) for b in (-1, 0, 1)}


def cleared():
    w = W.farm("new", people=False, land=4)
    for x, y in ((27, 24), (27, 25), (14, 9), (18, 9)):
        w.set(x, y, GRASS)
    for y in range(14, 18):
        w.set(0, y, ROCK)                                                           # the road to the ranch, until phase 8
    return w


def built():
    c, w = cleared(), cleared(); P = w.piece; B4Y = W.B4[1]
    P("Scarecrow", 27, 24)
    P("Crate of tomatoes", 14, 9), P("Crate of squash", 18, 9), P("Wheelbarrow", 20, 7)
    P("Compost bay", 20, 9)
    w.set(7, 6, GRASS), P("Barn", 5, 2), P("Bale stack", 10, 5), P("Sacks of seed", 4, 6), P("Hay bale", 3, 7)
    P("Hand pump", 2, 9)
    w.set(24, 34, GRASS), P("Greenhouse", 23, 31), P("Crate of tomatoes", 26, 34), P("Rain butt", 22, 33)
    for x, y in BEDS:
        w.bed(x, y, fence=False, sprinklers=True)
    for y in range(B4Y, B4Y + 8):
        w.g[W.B4[0] + 8, y] = c.g[W.B4[0] + 8, y]                                   # its gate's at the back, so the way round to the front row stays open
    return w


def grid(w, over=()):
    """(metatile, collision, elevation) per cell, as the game stores it. over: the pieces still overgrown"""
    kit, g = I.kit_cells(), {}
    for (x, y), m in w.g.items():
        if any(x0 <= x <= x1 and y0 <= y <= y1 for p in over for x0, y0, x1, y1 in W.LAND[p]) or m in I.CROPS:
            c = I.WALL
        elif m == 0x14c:
            c = (1, 3)
        elif m > 511:
            c = kit[m]
        else:
            c = I.WALL if m in I.BLOCKED else I.OPEN
        g[x, y] = (m,) + c
    return g


def sprinkler_cells(a, b):
    """what the sprinklers add to each bed"""
    return {k for k in a if a[k] != b[k] and any(x <= k[0] <= x + 9 and y <= k[1] <= y + 7 for x, y in BEDS)}


def tidy(g, w=48, h=42):
    """roads get their edges back, and trees the tips that show against what's behind them"""
    road = lambda x, y: not (0 <= x < w and 0 <= y < h) or g[x, y][0] in ROAD       # noqa: E731
    out = dict(g)
    for (x, y), c in g.items():
        m = c[0]; up = g.get((x, y - 1), (0,))[0]; down = g.get((x, y + 1), (0,))[0]
        if m in ROAD:
            n, s, e, t = road(x, y - 1), road(x, y + 1), road(x + 1, y), road(x - 1, y)
            m = W.SAND + (0 if n == s else -8 if not n else 8) + (0 if e == t else -1 if not t else 1)
        elif m in (GRASS, 0x1ce, 0x1cf):
            m = 0x1ce + down - 0x1d4 if down in (0x1d4, 0x1d5) else GRASS
        elif m in (0x1dc, 0x1dd, 0x1e4, 0x1e5):
            m = (0x1e4 if down in (0x1d4, 0x1d5) else 0x1dc) + (m & 1)
        out[x, y] = (m,) + c[1:]
    return out


def compose(base, clear, full, land, ups):
    g = dict(base)
    for p in land:
        for x0, y0, x1, y1 in W.LAND[p]:
            g.update({(x, y): clear[x, y] for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)})
    for u in ups:
        piece, rects = UPGRADES[u]
        if piece in land:
            for x0, y0, x1, y1 in rects:
                g.update({(x, y): full[x, y] for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)})
    if "sprinklers" in ups:
        for x, y in sprinkler_cells(clear, full):
            if any(bx <= x <= bx + 9 and by <= y <= by + 7 and p in (0, *land) for (bx, by), p in BEDS.items()):
                g[x, y] = full[x, y]
    return tidy(g)


TRACTOR = [(5, 11), (6, 11), (7, 11)]
GOALS = {0: [(47, 15), (38, 12), (33, 22), (30, 6)], 1: [(22, 23), (22, 25), (22, 28)], 2: [(16, 10), (7, 7), (7, 8), (20, 11)], 3: [(9, 22), (9, 24), (1, 15)], 4: [(13, 35), (13, 33), (24, 35)]}


def check(base, clear, full):
    n = 0
    for r in range(5):
        for land in itertools.combinations((1, 2, 3, 4), r):
            # each piece has to touch one that can be walked to: 1 from the start, the rest through 1
            if land and 1 not in land:
                continue
            for ups in ((), tuple(UPGRADES)):
                g = compose(base, clear, full, land, ups); seen = I.reach(g, (47, 15)); n += 1
                lost = [c for p in (0, *land) for c in GOALS[p] if c not in seen and not (ups and c in TRACTOR)]
                assert not lost, (land, ups, lost)
                for q in (1, 2, 3, 4):                                              # and what's left can be walked up to
                    if q not in land and (q == 1 or 1 in land):
                        assert any((x + a, y + b) in seen for x0, y0, x1, y1 in W.LAND[q] for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)
                                   for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))), (land, q)
                assert not any(x0 <= x <= x1 and y0 <= y <= y1 for q in range(1, 6) if q not in land for x0, y0, x1, y1 in W.LAND[q] for x, y in seen), land
    return n


def draw(g, path):
    w = W.World(48, 42); w.g = {k: v[0] for k, v in g.items()}; w.draw().convert("RGB").save(path)


def main():
    a, b, c = W.farm("new", people=False), cleared(), built()
    base, clear, full = grid(a, range(1, 6)), grid(b, (5,)), grid(c, (5,))
    for x, y in TRACTOR:
        full[x, y] = (full[x, y][0], 1, 0)                                          # it's a sprite, and these are the cells it stands on
    moved = {k: (hex(base[k][0]), hex(v[0])) for k, v in tidy(base).items() if v != base[k]}
    print("tidying the overgrown farm changes", moved)
    print(check(base, clear, full), "combinations can all be walked")
    print("sprinklers:", sorted(sprinkler_cells(clear, full)))
    for n, land, ups in (("1", (1,), ()), ("12", (1, 2), ("scarecrow", "shed")), ("13", (1, 3), ()), ("14", (1, 4), ()), ("123", (1, 2, 3), ("scarecrow", "shed", "compost", "barn")), ("1234", (1, 2, 3, 4), ()), ("all", (1, 2, 3, 4), tuple(UPGRADES))):
        draw(compose(base, clear, full, land, ups), os.path.join(W.OUT, "stage_%s.png" % n))
    if "--install" in sys.argv:
        for name, g in zip(NAMES, (clear, full)):
            d = os.path.join(W.ROOT, "data/layouts", name); f = os.path.join(d, "map.bin")
            if os.path.exists(f) and "--again" not in sys.argv:
                print(name, "is already there: edit it in Porymap"); continue
            os.makedirs(d, exist_ok=True)
            open(f, "wb").write(I.pack(g, 48, 42)); open(os.path.join(d, "border.bin"), "wb").write(open(os.path.join(I.TOWN, "border.bin"), "rb").read())
            print("written", name)


if __name__ == "__main__":
    main()
