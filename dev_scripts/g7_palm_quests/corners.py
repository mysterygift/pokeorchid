"""Mockups: the corners a Ranger opens after two of Palm's quests (G7, reward B). Nothing here touches the game.

Each corner is a clearing cut out of woods that are already on the map, with a one-cell gap that a Ranger stands in until
the quest is done. Only metatiles the map already uses: no new tiles. The clearing's grass would have its own wild table
(a small check in GetCurrentMapWildMonHeaderId for the player standing inside the clearing), so no new map either.

A  The quiet pond -> North Tosa Reserve, the woods south-west of the path (x 4-15, y 89-97), gap at (16-17, 92).
B  The farm       -> South Tosa Reserve, the woods east of the river (x 32-45, y 39-47), gap at (46-47, 44).
"""
import os
import sys
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "water_plant")]
import layout_view  # noqa: E402
import minis  # noqa: E402
import wall  # noqa: E402

OUT = os.path.join(HERE, "mockups")
GRASS, TALL, FLOWERS = 0x001, 0x00D, 0x004
TRUNK = (0x1DC, 0x1DD)       # bottom of a tree, on grass
CROWN = (0x1CE, 0x1CF)       # top of a tree, on grass


def pair_row(g, y, x0, x1, ids):
    for x in range(x0, x1 + 1):
        g[y][x] = ids[(x - x0) % 2]


def fill(g, x0, y0, x1, y1, m):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            g[y][x] = m


def pond(g, x, y, w, h):
    """the reserve's own pond pieces: top 0b0 0b1.. 0b2, sides 0b8 / 0ba, water 0a1, bank 002 below"""
    g[y][x] = 0x0B0
    for i in range(1, w - 1):
        g[y][x + i] = 0x0B1
    g[y][x + w - 1] = 0x0B2
    for j in range(1, h):
        g[y + j][x] = 0x0B8
        for i in range(1, w - 1):
            g[y + j][x + i] = 0x0A1
        g[y + j][x + w - 1] = 0x0BA
    for i in range(w):
        g[y + h][x + i] = 0x002


def clearing(g, x0, x1, top, bottom):
    """trunks along row top, grass to bottom-1, crowns along row bottom (top and bottom odd, like the tree rows)"""
    pair_row(g, top, x0, x1, TRUNK)
    fill(g, x0, top + 1, x1, bottom - 1, GRASS)
    pair_row(g, bottom, x0, x1, CROWN)


def gap(g, x0, x1, y):
    pair_row(g, y - 1, x0, x1, TRUNK)
    fill(g, x0, y, x1, y, GRASS)
    pair_row(g, y + 1, x0, x1, CROWN)


def edit_a(g):
    clearing(g, 4, 15, 89, 97)
    gap(g, 16, 17, 92)
    pond(g, 8, 90, 5, 4)
    fill(g, 4, 90, 6, 96, TALL)
    fill(g, 7, 95, 8, 96, TALL)
    fill(g, 13, 94, 15, 96, TALL)
    g[90][14] = g[90][15] = FLOWERS
    g[94][10] = g[94][11] = GRASS


def edit_b(g):
    clearing(g, 32, 45, 39, 47)
    gap(g, 46, 47, 44)
    fill(g, 33, 40, 37, 43, TALL)
    fill(g, 40, 41, 44, 46, TALL)
    fill(g, 32, 45, 33, 46, TALL)
    for x, y in ((38, 40), (39, 40), (38, 45), (39, 46), (44, 40), (45, 40), (34, 45), (35, 46)):
        g[y][x] = FLOWERS


CROWN_IN, TRUNK_ON_CROWN, TOP = (0x1D4, 0x1D5), (0x1E4, 0x1E5), CROWN


def step_down(g, x, y):
    """the woods above come two rows further down at columns x, x+1 (y = the clearing's trunk row, odd)"""
    pair_row(g, y, x, x + 1, TRUNK_ON_CROWN)
    pair_row(g, y + 1, x, x + 1, CROWN_IN)
    pair_row(g, y + 2, x, x + 1, TRUNK)


def step_up(g, x, y):
    """the woods below come two rows further up (y = the clearing's crown row, odd)"""
    pair_row(g, y - 2, x, x + 1, CROWN)
    pair_row(g, y - 1, x, x + 1, CROWN_IN)
    pair_row(g, y, x, x + 1, TRUNK_ON_CROWN)


def lone_tree(g, x, y):
    """a tree standing on its own, as the reserves have them: crown top, crown, trunk (y = crown top, odd)"""
    pair_row(g, y, x, x + 1, CROWN)
    pair_row(g, y + 1, x, x + 1, CROWN_IN)
    pair_row(g, y + 2, x, x + 1, TRUNK)


L_POND = [  # the North Reserve's own L-shaped pond (its rows 22-28, x 22-27), grass where its tree stood
    [0x0B0, 0x0B1, 0x0B1, 0x0B2, GRASS, GRASS],
    [0x0B8, 0x0A1, 0x0A1, 0x0BA, GRASS, GRASS],
    [0x0B8, 0x0A1, 0x0A1, 0x0C2, 0x0B1, 0x0B2],
    [0x0B8, 0x0A1, 0x0A1, 0x0A1, 0x0A1, 0x0BA],
    [0x0B8, 0x0A1, 0x0A1, 0x0A1, 0x0A1, 0x0BA],
    [0x002] * 6,
]


def edit_a2(g):
    clearing(g, 4, 15, 89, 97)
    gap(g, 16, 17, 92)
    for j, r in enumerate(L_POND):
        for i, m in enumerate(r):
            g[90 + j][7 + i] = m
    fill(g, 4, 90, 6, 94, TALL)
    fill(g, 13, 93, 15, 96, TALL)
    fill(g, 6, 95, 9, 96, TALL)
    step_down(g, 14, 89)
    step_up(g, 4, 97)
    g[90][12] = g[91][12] = FLOWERS


def edit_b2(g):
    clearing(g, 32, 45, 39, 47)
    gap(g, 46, 47, 44)
    step_down(g, 32, 39)
    step_down(g, 42, 39)
    step_up(g, 44, 47)
    step_up(g, 36, 47)
    lone_tree(g, 38, 41)
    fill(g, 34, 40, 36, 43, TALL)
    fill(g, 40, 43, 43, 46, TALL)
    fill(g, 32, 44, 35, 46, TALL)
    for x, y in ((36, 44), (37, 44), (40, 41), (41, 41), (38, 46), (39, 46), (44, 41), (45, 41)):
        g[y][x] = FLOWERS


CORNERS = [
    dict(tag="A", quest="The quiet pond", lid="LAYOUT_NORTH_TOSA_RESERVE", edit=edit_a, edit2=edit_a2, crop=(0, 80, 28, 100),
         where="North Tosa Reserve: a hollow with a pond in the woods south-west of the path",
         ranger=("pokemon_ranger_m.png", 17, 92), aside=(18, 91), player_in=(11, 95),
         mons=["shelmet", "karrablast"], v2="uneven edges, the reserve's own L-shaped pond",
         note="Shelmet and Karrablast, found nowhere else in Tosa (both live in damp woods; trading one for the other "
              "evolves both, a nod to Palm's strange energy)"),
    dict(tag="B", quest="The farm", lid="LAYOUT_SOUTHTOSARESERVE", edit=edit_b, edit2=edit_b2, crop=(24, 30, 54, 50),
         where="South Tosa Reserve: a meadow in the woods east of the river, near Telok Town",
         ranger=("pokemon_ranger_f.png", 47, 44), aside=(48, 43), player_in=(38, 43),
         mons=["wooloo"], v2="uneven edges and a lone tree",
         note="Wooloo, found nowhere else: farm Pokemon let back into the wild, the point of Palm's finding"),
]


def draw(c, opened, cut=True, v2=False):
    x0, y0, x1, y1 = c["crop"]
    im = layout_view.render(c["lid"], edit=(c["edit2"] if v2 else c["edit"]) if cut else None).convert("RGBA")
    def put(img, cell):
        x, y = cell
        im.alpha_composite(img, (x * 16, y * 16 - 16))
    name, rx, ry = c["ranger"]
    if cut:
        if opened:
            put(wall.person(name, 0), c["aside"])
            put(wall.person("brendan/walking.png", 0), c["player_in"])
        else:
            put(wall.person(name, 2, flip=True), (rx, ry))
            put(wall.person("brendan/walking.png", 2), (rx + 2, ry))
    return im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16))


def mon_strip(names, width):
    im = Image.new("RGBA", (width // 3, 36), (30, 32, 40, 255))
    for i, n in enumerate(names):
        s = minis.sprite(n)
        im.alpha_composite(s, (4 + i * 36 + (32 - s.width) // 2, 34 - s.height))
    return im.resize((im.width * 3, im.height * 3), Image.NEAREST)


def main():
    sheets = []
    for c in CORNERS:
        panels = [wall.label(draw(c, False, cut=False), "%s now (unchanged)" % c["tag"]),
                  wall.label(draw(c, False), "%s V1 before '%s': a Ranger in the gap" % (c["tag"], c["quest"])),
                  wall.label(draw(c, True), "%s V1 after: the Ranger steps aside" % c["tag"]),
                  wall.label(draw(c, True, v2=True), "%s V2 after: %s" % (c["tag"], c["v2"]))]
        r = wall.row(panels, gap=10)
        strip = wall.label(mon_strip(c["mons"], r.width), "Lives here: " + ", ".join(m.capitalize() for m in c["mons"]), c["note"], scale=1)
        sheets.append(wall.label(wall.column([r, strip]), "%s  %s" % (c["tag"], c["where"]), scale=1))
    out = wall.label(wall.column(sheets, gap=20),
                     "Ranger corners (mockup, not installed): existing tiles only, 0 new tiles, no new map", scale=1)
    p = os.path.join(OUT, "ranger_corners.png")
    out.save(p)
    print(p, out.size)


if __name__ == "__main__":
    main()
