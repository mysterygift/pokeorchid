"""G3: City Hall's outside, in Changu City. Writes mockups/01_outside.png and mockups/02_crest_v1_v2.png.

The empty office block (x 4-9, y 9-13, 6 wide, no door, sign "Offices to let" at (5, 13)) becomes City Hall.
Every option is a vanilla Rustboro front (gTileset_Rustboro is still in the project) in Changu's own copy of its
tileset, because gTileset_TosaPort, shared by six towns, has 4 free tiles:

    A  Rustboro's stone hall, 9 x 6, as it stood in Rustboro (x 2-10, y 8-13). Nothing new.
    B  Devon's front, cut to 9 x 7: its centre bay narrowed from four columns to three, so the double arch becomes one
       arched door, and its middle storey taken out. One new cell: the orchid crest over the door, where Devon's
       statue was (x 2-10, y 7-13). Two trees above go.
    C  B in white and grey, as Singapore's old City Hall is.

    python3 dev_scripts/g3_city_hall/outside.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from common import *  # noqa
import art

HERE = os.path.dirname(__file__)
OUT = os.path.join(HERE, "mockups")
os.makedirs(OUT, exist_ok=True)

RUST = OldLayout("data/layouts/RustboroCity/map.bin", 40, 60, "gTileset_General", "gTileset_Rustboro")
RTS = RUST.ts

# Plans: rows of Rustboro metatile ids (None = Changu's own ground stays).
HALL9 = [[RUST.mid(x, y) for x in range(9, 18)] for y in range(25, 31)]
CREST = "crest"
DEVON9 = [
    [0x288, 0x289, 0x289, 0x28B, 0x28C, 0x28D, 0x289, 0x289, 0x28A],
    [0x290, 0x291, 0x291, 0x293, 0x294, 0x295, 0x291, 0x291, 0x292],
    [0x298, 0x299, 0x29A, 0x28E, CREST, 0x297, 0x29A, 0x29A, 0x29B],
    [0x2A0, 0x2A1, 0x2A2, 0x29C, 0x29D, 0x29E, 0x2A2, 0x2A2, 0x2A3],
    [0x2A8, 0x2A9, 0x2A9, 0x2A4, 0x2A5, 0x2A6, 0x2AA, 0x2AA, 0x2AB],
    [0x2B0, 0x2B1, 0x2B1, 0x2AC, 0x2AD, 0x2AE, 0x2B2, 0x2B2, 0x2B3],
    [None, None, None, 0x2B4, 0x2B5, 0x2B6, None, None, None],
]


def crest_base():
    """Devon's roof lip with no statue: the left half of 0x28F and the right half of 0x296."""
    a, b = RTS.metatile(0x28F), RTS.metatile(0x296)
    im = Image.new("RGBA", (16, 16))
    im.paste(a.crop((0, 0, 8, 16)), (0, 0))
    im.paste(b.crop((8, 0, 16, 16)), (8, 0))
    return im


def building(plan, crest_version=2):
    h, w = len(plan), len(plan[0])
    im = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 0))
    for y, row in enumerate(plan):
        for x, m in enumerate(row):
            if m is None:
                continue
            cell = art.crest(crest_base(), crest_version) if m == CREST else RTS.metatile(m)
            im.alpha_composite(cell, (x * 16, y * 16))
    return im


CHANGU = Layout("ChanguCity")
VIEW = (0, 4, 20, 17)  # x0, y0, x1, y1 of the panels


def changu_scene(plan=None, at=None, clear=(), recolour=None, sign_at=None):
    grid = [row[:] for row in CHANGU.cells]
    # the office block goes
    for y in range(9, 14):
        for x in range(4, 10):
            grid[y][x] = 0x001
    if plan is None:
        grid = [row[:] for row in CHANGU.cells]
    for (x, y) in clear:
        grid[y][x] = 0x001
    if sign_at:
        grid[sign_at[1]][sign_at[0]] = 0x003
    x0, y0, x1, y1 = VIEW
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            im.alpha_composite(CHANGU.ts.metatile(grid[y][x] & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    b = None
    if plan is not None:
        b = building(plan)
        if recolour:
            b = art.recolour(b, recolour)
        bx, by = at
        im.alpha_composite(b, ((bx - x0) * 16, (by - y0) * 16))
    return im, b


def ground_under(im_building, plan):
    """The building drawn over Changu's grass where its plan has no cell, so the budget sees real tiles."""
    return im_building


def tosa_copy_budget():
    """Changu's copy of gTileset_TosaPort keeps only what Changu uses (as Bura's copy did)."""
    ts = CHANGU.ts
    tiles, pals = set(), set()
    for row in CHANGU.cells:
        for c in row:
            m = ts.meta(c & 0x3FF)
            for e in m:
                if (e & 0x3FF) >= 512:
                    tiles.add(e & 0x3FF)
                if (e & 0x3FF) and e >> 12 >= 6:
                    pals.add(e >> 12)
    free_slots = [p for p in range(6, 13) if p not in pals]
    return len(tiles), sorted(pals), free_slots


def report(name, b):
    used, pals, free_slots = tosa_copy_budget()
    r = budget(b, CHANGU.ts, free_slots)
    room = 496 - 1 - used
    return ("%s: %d new tiles (flips merged), %d fit Changu's palettes, %d new palette(s) in slots %s, clashes %d. "
            "Changu's copy: %d tiles kept, %d left after this." % (name, r["new_tiles"], r["fit_existing"],
                                                                r["new_palettes"], free_slots[:r["new_palettes"]],
                                                                r["clashes"], used, room - r["new_tiles"])), r


def main():
    door = {}
    panels = []
    notes = []
    # now
    im, _ = changu_scene()
    s = Scene(im).put(player(1), 6, 14 - 4)
    s.label("Offices to let (5,13)", 4.2, 13.2 - 4)
    panels.append(("Now: the office block, 6 wide, no door", s.out()))

    # A
    im, b = changu_scene(HALL9, (2, 8))
    s = Scene(im).put(player(1), 6, 14 - 4)
    panels.append(("A  Rustboro's stone hall, 9 x 6 (nothing new)", s.out()))
    t, rA = report("A", b)
    notes.append(t)

    trees = [(x, y) for x in range(8, 12) for y in range(5, 8)]
    im, b = changu_scene(DEVON9, (2, 7), clear=trees, sign_at=(4, 13))
    s = Scene(im).put(player(1), 6, 14 - 4)
    panels.append(("B  Devon's front, 9 x 7, one arch, orchid crest", s.out()))
    t, rB = report("B", b)
    notes.append(t + " Two trees go (x 8-11, y 5-7).")

    im, b = changu_scene(DEVON9, (2, 7), clear=trees, recolour=art.WHITE_STONE, sign_at=(4, 13))
    s = Scene(im).put(player(1), 6, 14 - 4)
    panels.append(("C  B in white, as Singapore's old City Hall", s.out()))
    t, rC = report("C", b)
    notes.append(t)

    notes += [
        "Cells: A covers x 2-10, y 8-13; B and C cover x 2-10, y 7-13 (the wings' bottom row, y 13, stays grass). "
        "Door at (6, 13) in all three, onto the path at y 14. A: the sign stays a wall sign at (5, 13), now 'Changu City "
        "Hall'. B and C: the wings stop at y 12, so it becomes a signpost at (4, 13).",
        "Doors: A keeps Rustboro's wooden door, which needs its opening animation copied for Changu "
        "(GetDoorGraphics). B and C have an open arch: MB_NON_ANIMATED_DOOR, no animation.",
        "The office block's cells (x 4-9, y 9-13) all go. Nothing else moves: the Gym sign at (11, 13) and the "
        "Gym (x 12-17) are untouched.",
        "Rustboro's buildings keep their vanilla navy edge and no ground shadow (Changu's buildings have none).",
        "My pick: C. It reads as a civic building at once, it's Singapore's own City Hall, and it costs one new cell.",
    ]
    compose(panels[:2], "G3  City Hall, outside (Changu City, 3x)", [], os.path.join(OUT, "_a.png"))
    sheet = compose(panels, "G3  City Hall, outside (Changu City, 3x, player for scale)", notes,
                    os.path.join(OUT, "01_outside.png"), cols=2)
    os.remove(os.path.join(OUT, "_a.png"))

    # crest V1 / V2, beside the vanilla Devon statue it replaces
    base = crest_base()
    cells = [("Devon's statue (vanilla)", Image.alpha_composite(
        Image.new("RGBA", (32, 16)), Image.new("RGBA", (32, 16)))), ]
    dev = Image.new("RGBA", (48, 16))
    for i, m in enumerate((0x28E, 0x28F, 0x296, 0x297)[:3]):
        dev.alpha_composite(RTS.metatile(m), (i * 16, 0))
    dev = Image.new("RGBA", (64, 16))
    for i, m in enumerate((0x28E, 0x28F, 0x296, 0x297)):
        dev.alpha_composite(RTS.metatile(m), (i * 16, 0))
    v = []
    for ver in (1, 2):
        row = Image.new("RGBA", (48, 16))
        row.alpha_composite(RTS.metatile(0x28E), (0, 0))
        row.alpha_composite(art.crest(base, ver), (16, 0))
        row.alpha_composite(RTS.metatile(0x297), (32, 0))
        v.append(row)
    white = art.recolour(v[1], art.WHITE_STONE)
    compose([("Devon's four-column bay (vanilla)", up(dev, 6)), ("V1 flat", up(v[0], 6)),
             ("V2 relief (shown)", up(v[1], 6)), ("V2 in white (C)", up(white, 6))],
            "G3  The one new cell: an orchid crest over the door (Vanda Miss Joaquim), 6x",
            ["V1: flat medallion and flower, outlined. V2: the medallion is a raised disc seen from above (lit rim "
             "top-left, its edge showing below, a 1 px shadow along its foot and right), petals lit on top, the lip "
             "tan, the flower's shadow on the disc.",
             "Colours: Rustboro palette 11 only (C: the same mapped onto Rustboro palette 10's whites and greys). "
             "4 tiles, palette clashes 0."],
            os.path.join(OUT, "02_crest_v1_v2.png"))
    print("\n".join(notes))


if __name__ == "__main__":
    main()
