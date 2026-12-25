"""Round 2 checks: each outside beside the building it comes from, the new pieces V1 beside V2, and the tile budgets."""
import os
import sys

from kit import *
import inside2
import new_tiles as N
import outside2 as O

sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402


def vanilla(src, rows):
    b = Board(len(rows[0]), len(rows) + 2)
    for y in range(len(rows) + 2):
        for x in range(len(rows[0])):
            b.put(src, 0x001, x, y)
    for y, r in enumerate(rows):
        for x, m in enumerate(r):
            b.put(src, m, x, y)
    b.who("brendan/walking", len(rows[0]) // 2, len(rows) + 1, 0)
    return b.render()


def outside_checks():
    rust = Source("general", "rustboro", "Rustboro")
    slate = Source("general", "slateport", "Slateport")
    rb = vanilla(rust, [[0x220] + [0x221] * 6 + [0x222, 0x223], [0x228] + [0x229] * 6 + [0x22A, 0x22B],
                        [0x230] + [0x231] * 7 + [0x233], [0x238, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x23B],
                        [0x238, 0x23A, 0x239, 0x239, 0x227, 0x239, 0x239, 0x23A, 0x23B],
                        [0x240, 0x241, 0x241, 0x241, 0x22F, 0x241, 0x241, 0x241, 0x243]])
    om = vanilla(slate, [[0x295] + [0x296] * 5 + [0x297], [0x29D] + [0x29E] * 5 + [0x29F], [0x29D] + [0x29E] * 5 + [0x29F],
                         [0x2A5] + [0x2A6] * 5 + [0x2A7], [0x2AD, 0x268, 0x2BD, 0x2BE, 0x2BF, 0x269, 0x2AF],
                         [0x2B5, 0x2B6, 0x2C5, 0x2C6, 0x2D7, 0x2B6, 0x2B7]])
    te = vanilla(O.T, [[0x396] + [0x397] * 6 + [0x398], [0x399, 0x39A, 0x3A5, 0x39A, 0x39A, 0x3A6, 0x39A, 0x39B],
                       [0x39C] + [0x39D] * 6 + [0x39E], [0x39F, 0x3AB, 0x3AC, 0x3A0, 0x3A7, 0x3A0, 0x3A9, 0x3A1],
                       [0x3A2, 0x3AD, 0x3AE, 0x3A3, 0x3A3, 0x3A3, 0x3AA, 0x3A4]])
    cells = []
    for (name, look), (vname, v) in zip(O.LOOKS, (("vanilla Rustboro block", rb), ("vanilla Oceanic Museum (Slateport)", om),
                                                  ("Tosa Port terminal (Inka City)", te))):
        b, _ = O.build(look)
        mine = b.render().crop(((O.X0 - 1) * 16, (O.Y0 - 4) * 16, (O.X0 + 10) * 16, (O.Y0 + 8) * 16))
        cells += [(vname, v), (name[:1] + " as drawn", mine)]
    sheet("04_checks_outside.png", "Outside: each look beside the vanilla building it comes from (same scale)", cells, 3,
          "Proportions kept: B and C have 4 rows of roof over 2 of wall; A keeps Rustboro's own. Light from the top left.",
          cols=2)


def in_context(art, pal, wall, who=None, shadow=None):
    """a piece on a strip of the room: on the Dome wall (wall=True) or the studio floor, with a person for scale"""
    w = art.w // 16 + 2
    b = Board(w, 4 if wall else 3)
    D = inside2.D
    for x in range(w):
        if wall:
            b.put(D, 0x350, x, 0), b.put(D, 0x20C, x, 1), b.put(D, 0x20C, x, 2), b.put(D, 0x214, x, 3)
        for y in range(4 if wall else 3):
            if not wall:
                b.put(D, inside2.blue(x, y), x, y)
    inside2.stamp(b, art, 1, 1 if wall else 0, pal, "new")
    if shadow:
        inside2.shade(b, 1, 0, shadow)
    if who:
        b.who(who, w - 1, (3 if wall else 2), 1 if not wall else 0)
    return b.render()


def new_tile_sheet():
    rows = []
    for name, v1, v2, p in N.PIECES:
        wall = name in ("monitor bank", "gallery window")
        who = "scientist_1" if name == "vision mixer" else "cameraman" if name == "studio light" else None
        rows.append((name, [in_context(v1(), inside2.PAL[p], wall, who), in_context(v2(), inside2.PAL[p], wall, who,
                                                                         N.mixer_shadow() if name == "vision mixer" else None)]))
    im = depth.sheet("New pieces: V1 (first pass) and V2 (depth pass)",
                     "Palettes the room already loads: Dome 10, Dome 7, Building primary 2. Matte, "
                     "coloured outlines, tops seen.", rows, 4, ("V1", "V2"))
    im.save(os.path.join(OUT, "06_new_tiles_v1_v2.png"))
    print("06_new_tiles_v1_v2.png", im.size)


def budget():
    from tsio import Tileset
    have = set()
    for d in ("primary/general", "secondary/tosa_port"):
        ts = Tileset(d)
        for t in ts.tiles:
            have.add(canon(tuple(v for r in t for v in r)))
    tp = Tileset("secondary/tosa_port")
    print("Tosa Port tiles.png holds", len(tp.tiles), "tile slots of 512")
    for name, look in O.LOOKS:
        b, _ = O.build(look)
        s = O.site(b)
        s.settle()
        need = set()
        for st in s.q.values():
            for l in st:
                if l.t != CLEAR and canon(l.t) not in have:
                    need.add(canon(l.t))
        pals = {tuple(l.pal) for st in s.q.values() for l in st}
        print(name, "new tiles for Bura's tileset:", len(need), "palettes:", len(pals))
    for V in (1, 2):
        inside2.V = V
        b = inside2.rooms()
        b.settle()
        sec, prim, pals = set(), set(), {}
        for st in b.q.values():
            for l in st:
                if l.t == CLEAR:
                    continue
                (prim if l.src == "building" else sec).add(canon(l.t))
                pals.setdefault(tuple(l.pal), set()).add(l.src)
        print("inside V%d: secondary tiles %d (Building primary tiles used as they are: %d)" % (V, len(sec), len(prim)))
        for k, v in pals.items():
            print("   palette", k[1:4], sorted(v))
    inside2.V = 2


if __name__ == "__main__":
    outside_checks()
    new_tile_sheet()
    budget()
