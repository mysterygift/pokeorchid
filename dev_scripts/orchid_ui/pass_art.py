"""
Pokétopia Pass art (PROPOSED, design review): a passport book that replaces the Frontier Pass.

Layers (bottom-up, as planned for the ROM):
    BG3  scrolling BW grid (backdrop.GRID_PAL)
    BG2  the book: leather cover, paper pages, gutter, page edges, security print (PASS_PAL, pal 0)
    BG1  the current spread's art: map, photo frame, stamp spaces, pills (PASS_PAL copy, pal 1;
         map colours pal 2) -> palette-faded to paper during a page turn, swapped while invisible
    BG0  text windows (left page / right page), transparent, pal 1
    OBJ  index tabs, gold cursor (ring / brackets), symbols, map markers, trainer photo,
         and the affine cover / page leaf (2x3 OBJs sharing one matrix, pivot on the spine)

All drawing uses palette indices; PASS_PAL follows kit role order so kit primitives work:
    1 INK  2 INK_SOFT  3 WHITE  4 PAPER  5 PAPER_SHADE  6 PAPER_DARK
    7-9 LEATHER (teal) dark / mid / light   10 PRINT (pale security-print teal)
    11-13 GOLD dark / mid / light (selection AND cover foil)   14-15 player name fg / shadow
"""
import math
import os
from PIL import Image
from kit import *
import kit_ext as K
from battle_ext import big_round_box, mask_box, round_mask, silhouette, NAME_MALE, NAME_FEMALE
from gamefont import draw_text, text_width

W, H = 240, 160
PAPER, PAPER_SHADE, PAPER_DARK = PANEL, PANEL_SHADE, PANEL_DARK
LEATHER_DARK, LEATHER, LEATHER_LIGHT, PRINT = ACCENT_DARK, ACCENT, ACCENT_LIGHT, ACCENT_PALE
GOLD_DARK, GOLD, GOLD_LIGHT = SELECT_DARK, SELECT, SELECT_LIGHT
NAME_FG, NAME_SH = SPARE_A, SPARE_B


def pass_palette(gender="M"):
    fg, sh = NAME_MALE if gender == "M" else NAME_FEMALE
    cols = {
        TRANSPARENT: (0, 0, 0), INK: (40, 40, 64), INK_SOFT: (112, 112, 136), WHITE: (248, 248, 240),
        PAPER: (240, 232, 208), PAPER_SHADE: (208, 200, 168), PAPER_DARK: (160, 152, 120),
        LEATHER_DARK: (16, 72, 88), LEATHER: (32, 120, 136), LEATHER_LIGHT: (88, 176, 176),
        PRINT: (216, 228, 200),
        GOLD_DARK: (216, 128, 32), GOLD: (248, 208, 88), GOLD_LIGHT: (248, 240, 168),
        NAME_FG: fg, NAME_SH: sh,
    }
    return [snap(cols[i]) for i in range(16)]


# Map palette (BG pal 2): a printed tourist map on the passport page.
M_INK, M_SEA_DK, M_WHITE, M_PAPER, M_SHADE, M_SEA, M_SEA_LT, M_SAND, M_SAND_DK, \
    M_GRASS_LT, M_GRASS, M_GRASS_DK, M_ROAD, M_RAIL, M_ROOF = range(1, 16)
MAP_PAL = [snap(c) for c in [
    (0, 0, 0), (40, 40, 64), (56, 120, 176), (248, 248, 240), (240, 232, 208), (208, 200, 168),
    (104, 168, 208), (168, 208, 224), (240, 224, 160), (208, 184, 112),
    (168, 216, 120), (112, 176, 88), (56, 120, 72), (248, 240, 216), (112, 112, 136), (216, 96, 72)]]

# Colour fields for facility / place markers (OBJ palettes): system_ext.RAMPS + an orange.
RAMPS = {
    "red": ((248, 160, 136), (224, 80, 64), (152, 32, 48)),
    "yellow": ((248, 224, 120), (224, 168, 32), (152, 96, 16)),
    "green": ((160, 224, 120), (80, 168, 72), (32, 104, 56)),
    "blue": ((152, 192, 248), (72, 128, 216), (40, 72, 152)),
    "purple": ((216, 168, 240), (152, 88, 200), (88, 40, 136)),
    "orange": ((248, 192, 120), (216, 120, 48), (144, 64, 24)),
    "teal": ((144, 224, 216), (48, 168, 160), (24, 104, 104)),
    "slate": ((200, 200, 216), (128, 128, 152), (72, 72, 96)),
}

# ------------------------------------------------------------------ facilities + places
# slot = vanilla frontier facility the Orchid facility reuses (constants/orchid_facilities.h)
FACILITIES = [
    dict(key="spire", name="BATTLE SPIRE", short="SPIRE", slot="TOWER", col="blue", symbol="Summit Stamp",
         brain="Spire Tycoon", desc="100 puzzle floors.\nThe Tycoon waits\nat the very top."),
    dict(key="club", name="BATTLE CLUB", short="CLUB", slot="ARENA", col="purple", symbol="Groove Stamp",
         brain="Club Owner", desc="A nightclub streak.\nThe vibe gets wilder\nas the night goes on."),
    dict(key="garden", name="BATTLE GARDEN", short="GARDEN", slot="PIKE", col="green", symbol="Bloom Stamp",
         brain="Orchid Queen", desc="Catch a team of six\nwith Safari Balls,\nthen beat 7 trainers."),
    dict(key="market", name="BATTLE MARKET", short="MARKET", slot="PALACE", col="red", symbol="Spice Stamp",
         brain="Head Chef", desc="Win ingredients at\nthe stalls, cook the\norder, serve it."),
    dict(key="factory", name="BATTLE FACTORY", short="FACTORY", slot="FACTORY", col="yellow",
         symbol="Knowledge Stamp", brain="Factory Head", desc="Rent three Pokémon,\nswap after each win.\nNo own team needed."),
    dict(key="dungeon", name="BATTLE DUNGEON", short="DUNGEON", slot="PYRAMID", col="orange",
         symbol="Brave Stamp", brain="Dungeon Keeper", desc="30 dark floors with\nrelics, shops and a\nminiboss every 7."),
]
FAC = {f["key"]: f for f in FACILITIES}

PLACES = [
    dict(key="gate", name="POKéTOPIA GATE", pict="rail", desc="Tosa Rail station.\nTrains to Juran City\nevery hour."),
    dict(key="corral", name="CORRAL CITY", pict="city", desc="Beach city and home\nof Marina's Gym.\nPokémon Center here."),
    dict(key="marina", name="CORRAL MARINA", pict="anchor", desc="Boats to the small\nislands off the coast."),
    dict(key="safari", name="NIGHT SAFARI", pict="moon", desc="Spot Pokémon that\nonly come out after\ndark."),
]

# ------------------------------------------------------------------ pictograms (white + 1px shadow)
PICT = {
    "badge": ["...XXXXX...",
              "..X.....X..",
              ".X...X...X.",
              ".X..XXX..X.",
              ".X.XXXXX.X.",
              ".X..XXX..X.",
              ".X..X.X..X.",
              "..X.....X..",
              "...XXXXX..."],
    "spire": [".....X.....",
              "....XXX....",
              "....X.X....",
              "...XXXXX...",
              "...X.X.X...",
              "...XXXXX...",
              "..XXXXXXX..",
              "..X.X.X.X..",
              "..XXXXXXX..",
              ".XXXXXXXXX.",
              "XXXXXXXXXXX"],
    "club": ["...XXXXXXX",
             "...XXXXXXX",
             "...X.....X",
             "...X.....X",
             "...X.....X",
             ".XXX...XXX",
             "XXXX..XXXX",
             "XXXX..XXXX",
             ".XX....XX."],
    "garden": ["...XXX...",
               "..XX.XX..",
               "XXX.X.XXX",
               "X.XXXXX.X",
               "XXX.X.XXX",
               "..XX.XX..",
               "...XXX...",
               "....X..XX",
               "XX..X.XX.",
               ".XX.XXX..",
               "...XX...."],
    "market": ["..X..X..X..",
               ".X..X..X...",
               "..X..X..X..",
               "...........",
               "XXXXXXXXXXX",
               "XXXXXXXXXXX",
               ".XXXXXXXXX.",
               "..XXXXXXX..",
               "...XXXXX...",
               "..XXXXXXX.."],
    "factory": ["....XXX....",
                "..X.XXX.X..",
                ".XXXXXXXXX.",
                "..XXX.XXX..",
                "XXXX...XXXX",
                "XXX.....XXX",
                "XXXX...XXXX",
                "..XXX.XXX..",
                ".XXXXXXXXX.",
                "..X.XXX.X..",
                "....XXX...."],
    "dungeon": ["..X...X.",
                "...X.X..",
                "..XXXX..",
                ".XXXXXX.",
                ".XX..XX.",
                "..XXXX..",
                "XXXXXXXX",
                ".XXXXXX.",
                "..XXXX..",
                "...XX...",
                "...XX...",
                "...XX..."],
    "rail": ["..XXXXXXX..",
             ".XXXXXXXXX.",
             ".X.......X.",
             ".X.......X.",
             ".XXXXXXXXX.",
             ".XX.XXX.XX.",
             ".XXXXXXXXX.",
             "..XX...XX..",
             ".XX.....XX."],
    "city": ["....XX.....",
             "...XXXX....",
             "..XXXXXX...",
             ".XXXXXXXX..",
             "..X.XX.X.XX",
             "..XXXXXXXXX",
             "..X.XX.XX.X",
             "..XXXXXXXXX",
             "..XX.XXXXXX"],
    "anchor": ["....XXX....",
               "....X.X....",
               "....XXX....",
               "..XXXXXXX..",
               ".....X.....",
               "X....X....X",
               "XX...X...XX",
               ".XX..X..XX.",
               "..XXXXXXX..",
               "....XXX...."],
    "moon": ["...XXXX..",
             ".XXXX....",
             "XXXX.....",
             "XXX......",
             "XXX....X.",
             "XXXX..XXX",
             ".XXXXX.X.",
             "..XXXXX..",
             "...XXX..."],
    # tabs
    "id": ["XXXXXXXXXXX",
           "X.........X",
           "X.XXX.....X",
           "X.XXX.XXX.X",
           "X..X......X",
           "X.XXX.XXX.X",
           "X.XXX.....X",
           "X.........X",
           "XXXXXXXXXXX"],
    "map": ["XX......XX.",
            "XXXX..XXXX.",
            "XXXXXXXX.X.",
            "X.XXX.XX.XX",
            "X.XXX.XX.XX",
            "X.XXX.XX.XX",
            "X.XXX.XX.XX",
            "XX.XXXXXXXX",
            "XXXX..XXXX.",
            "..XX....XX."],
    "stamp": ["...XXXXX...",
              "...XXXXX...",
              "....XXX....",
              "....XXX....",
              "..XXXXXXX..",
              ".XXXXXXXXX.",
              ".XXXXXXXXX.",
              "...........",
              "XXXXXXXXXXX"],
    "records": ["XXXXXXXXXX",
                "X.XXXXXX.X",
                "X.XXXXXX.X",
                ".XXXXXXXX.",
                "..XXXXXX..",
                "....XX....",
                "....XX....",
                "..XXXXXX..",
                "..XXXXXX.."],
    "bp": ["XXX....XXX",
           ".XXX..XXX.",
           "..XXXXXX..",
           "..XXXXXX..",
           ".XXXXXXXX.",
           ".XXX..XXX.",
           ".XXX..XXX.",
           ".XXXXXXXX.",
           "..XXXXXX.."],
    "video": ["XXXXXXXXXXX",
              "X.X.X.X.X.X",
              "XXXXXXXXXXX",
              "XX..XX..XXX",
              "XX...X...XX",
              "XX..XX..XXX",
              "XXXXXXXXXXX",
              "X.X.X.X.X.X",
              "XXXXXXXXXXX"],
    "card": ["XXXXXXXXXXX",
             "X.........X",
             "X.XX.XXXX.X",
             "X.XX......X",
             "X.XX.XXX..X",
             "X.........X",
             "XXXXXXXXXXX"],
    "brain": ["...XXX...",
              "..XXXXX..",
              "..XXXXX..",
              "...XXX...",
              ".........",
              ".XXXXXXX.",
              "XXXXXXXXX",
              "XXXX.XXXX",
              "XXXX.XXXX"],
    "check": ["......XX",
              ".....XX.",
              "XX..XX..",
              ".XXXX...",
              "..XX...."],
}


def pict_size(key):
    rows = PICT[key]
    return max(len(r) for r in rows) + 1, len(rows) + 1


def pict(cv, x, y, key, fg=WHITE, shadow=INK):
    silhouette(cv, x, y, PICT[key], fg, shadow)


def pict_centred(cv, x, y, w, h, key, fg, shadow):
    pw, ph = pict_size(key)
    pict(cv, x + (w - pw + 1) // 2, y + (h - ph + 1) // 2, key, fg, shadow)


# ------------------------------------------------------------------ geometry
COVER = (4, 6, 220, 150)          # leather, open book
SPINE = 114                       # first column of the right page
PAGE_T, PAGE_B = 10, 148          # paper rows
LPAGE = (9, SPINE - 1)            # x range of the left page
RPAGE = (SPINE, 218)              # x range of the right page
CLOSED_W = 110                    # closed book: one page + leather
TAB_X = RPAGE[1] + 1              # tabs come out from between the pages: root at the paper edge, over the leather
TAB_Y0, TAB_PITCH, TAB_H, TAB_W = 18, 22, 20, 18   # TAB_W = length from the paper edge
TAB_OUT = 3                       # selected tab pokes out further
TABS = [("id", "PASS", "blue"), ("map", "MAP", "green"), ("stamp", "STAMPS", "red"), ("badge", "BADGES", "purple")]


def guilloche(cv, x0, x1, y0, y1, colour=PRINT, step=16):
    """Security print: two interleaved sine 'ropes' per band, very pale (only on paper pixels).
    Tile-periodic (24 px across, 32 px down, on absolute coordinates) so the BG2 tiles dedupe."""
    for base in range(0, H, step):
        if base + 4 < y0 or base - 4 > y1:
            continue
        band = (base // step) % 2
        for ph in (0.0, math.pi):
            for x in range(x0, x1 + 1):
                y = base + 8 + round(2.4 * math.sin(x * 2 * math.pi / 24 + ph + band * math.pi / 2))
                if y0 <= y <= y1 and cv.get(x, y) == PAPER:
                    cv.set(x, y, colour)


def book_base(cv, left=True, right=True):
    """BG2: open book. left/right = which halves are shown (opening shows the right half first)."""
    x0, y0, w, h = COVER
    if left and right:
        big_round_box(cv, x0, y0, w, h, 6, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
    elif right:
        big_round_box(cv, SPINE - 2, y0, x0 + w - SPINE + 2, h, 6, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
    # page block (stacked page edges under the top page: 2 lines bottom + outer side)
    for side, (pa, pb) in (("L", LPAGE), ("R", RPAGE)):
        if (side == "L" and not left) or (side == "R" and not right):
            continue
        for k in (2, 1):
            ex0 = pa - (k if side == "L" else 0)
            ex1 = pb + (k if side == "R" else 0)
            cv.rect(ex0, PAGE_T + 1, ex1, PAGE_B + k, INK)
            cv.rect(ex0 + (1 if side == "L" else 0), PAGE_T + 2, ex1 - (1 if side == "R" else 0),
                    PAGE_B + k - 1, PAPER_SHADE if k == 2 else PAPER)
        # top page
        cv.rect(pa, PAGE_T, pb, PAGE_B, INK)
        cv.rect(pa + (1 if side == "L" else 0), PAGE_T + 1, pb - (1 if side == "R" else 0), PAGE_B - 1, PAPER)
        # light top edge, shade bottom edge
        cv.hline(pa + 1, pb - 1, PAGE_T + 1, WHITE)
        cv.hline(pa + 1, pb - 1, PAGE_B - 1, PAPER_SHADE)
        guilloche(cv, pa + 1, pb - 1, PAGE_T + 2, PAGE_B - 2)
        # gutter shading toward the spine
        if side == "L":
            for i, c in enumerate((PAPER_DARK, PAPER_SHADE, PAPER_SHADE, PAPER_SHADE)):
                if i < 2 or (PAGE_T + 1) % 2 == 0:
                    cv.vline(pb - i, PAGE_T + 1, PAGE_B - 1, c)
            cv.vline(pb, PAGE_T, PAGE_B, INK)
        else:
            for i, c in enumerate((PAPER_DARK, PAPER_SHADE)):
                cv.vline(pa + i, PAGE_T + 1, PAGE_B - 1, c)
            cv.vline(pa, PAGE_T, PAGE_B, INK)
    if left and right:
        cv.vline(SPINE - 1, PAGE_T, PAGE_B + 2, INK)
        cv.vline(SPINE, PAGE_T, PAGE_B + 2, INK)
    # leather bookmark ribbon peeking out at the bottom of the gutter
    if left and right:
        rx = SPINE + 8
        for y in range(PAGE_B + 1, 159):
            cv.hline(rx, rx + 5, y, GOLD)
            cv.set(rx, y, INK)
            cv.set(rx + 5, y, INK)
            cv.set(rx + 1, y, GOLD_LIGHT)
            cv.set(rx + 4, y, GOLD_DARK)
        for k in range(3):               # swallow-tail notch
            cv.set(rx + 1 + k, 158 - k, INK)
            cv.set(rx + 4 - k, 158 - k, INK)
            for xx in range(rx + 2 + k, rx + 4 - k):
                cv.set(xx, 158 - k, 0)
        cv.set(rx, 159, 0)


# ------------------------------------------------------------------ crest (cover foil + inner cover)
CREST = [  # 31x31: sun over three waves inside a double ring, palm frond on the left
    "..........OOOOOOOOOOO..........",
    ".......OOOggggggggggOOOO.......",
    ".....OOgggOOOOOOOOOOgggOO......",
    "....OggOOO..........OOOggO.....",
    "...OgOO................OOgO....",
    "..OgO....................OgO...",
    "..OgO.........s.s........OgO...",
    ".OgO......s...s.s...s.....OgO..",
    ".OgO.......s.......s......OgO..",
    "OgO..ff.......SSS.........OgO..",
    "OgO.fff.f...SSSSSSS........OgO.",
    "OgO..ffff..SSSSSSSSS.......OgO.",
    "OgO.ff.fff.SSSSSSSSS..s....OgO.",
    "OgO.f...ff.SSSSSSSSS.......OgO.",
    "OgO......f..SSSSSSS........OgO.",
    "OgO......f.wwwwwwwwwww.....OgO.",
    "OgO......f.................OgO.",
    "OgO.....wwwwwwwwwwwwwwwww..OgO.",
    "OgO........................OgO.",
    ".OgO..wwwwwwwwwwwwwwwwwwww.OgO.",
    ".OgO......................OgO..",
    "..OgO...wwwwwwwwwwwwwwww.OgO...",
    "..OgO...................OgO....",
    "...OgOO...............OOgO.....",
    "....OggOOO.........OOOggO......",
    ".....OOgggOOOOOOOOOgggOO.......",
    ".......OOOggggggggggOOO........",
    "..........OOOOOOOOOOO..........",
]


def crest(cv, x, y, ring_c, ink_c, sun_c, wave_c, frond_c, ray_c):
    m = {"O": ink_c, "g": ring_c, "S": sun_c, "w": wave_c, "f": frond_c, "s": ray_c}
    stamp(cv, x, y, CREST, m)


# ------------------------------------------------------------------ cover (affine OBJ art)
def cover_front(gender="M"):
    """Closed cover, CLOSED_W x 150: leather with gold foil border, crest, title, e-passport mark."""
    w, h = CLOSED_W, COVER[3]
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in pass_palette(gender) for c in rgb] + [0] * 720)
    cv = Canvas(im)
    big_round_box(cv, 0, 0, w, h, 6, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
    # spine hinge: darker strip on the left with a groove
    cv.rect(1, 4, 5, h - 5, LEATHER_DARK)
    cv.vline(6, 3, h - 4, INK)
    cv.vline(7, 3, h - 4, LEATHER_LIGHT)
    # foil border
    for (a, b) in ((11, 5), ):
        pass
    bx0, by0, bx1, by1 = 12, 7, w - 7, h - 8
    for x in range(bx0, bx1 + 1):
        cv.set(x, by0, GOLD)
        cv.set(x, by1, GOLD_DARK)
    for y in range(by0, by1 + 1):
        cv.set(bx0, y, GOLD)
        cv.set(bx1, y, GOLD_DARK)
    for (cx, cy) in ((bx0, by0), (bx1, by0), (bx0, by1), (bx1, by1)):
        stamp(cv, cx - 1, cy - 1, [".g.", "gGg", ".g."], {"g": GOLD_DARK, "G": GOLD_LIGHT})
    # title
    t1, t2 = "POKéTOPIA", "PASS"
    cx = (bx0 + bx1) // 2 + 1
    draw_text(cv, cx - text_width(t1) // 2, 16, t1, GOLD_LIGHT, LEATHER_DARK)
    draw_text(cv, cx - text_width(t2) // 2, 30, t2, GOLD, LEATHER_DARK)
    # crest in foil
    crest(cv, cx - 15, 56, GOLD, LEATHER_DARK, GOLD_LIGHT, GOLD, GOLD, GOLD_LIGHT)
    # e-passport chip mark (rounded rect, circle inside) near the bottom
    ex, ey = cx - 7, 118
    stamp(cv, ex, ey, ["..GGGGGGGGGGG..",
                       ".G...........G.",
                       "G....GGGGG....G",
                       "G...G.....G...G",
                       "G...G..G..G...G",
                       "G...G.....G...G",
                       "G....GGGGG....G",
                       ".G...........G.",
                       "..GGGGGGGGGGG.."], {"G": GOLD})
    t3 = "TOSA"
    draw_text(cv, cx - text_width(t3, "small") // 2, 128, t3, GOLD, LEATHER_DARK, font="small")
    return im


def cover_inside(gender="M"):
    """Inside of the front cover: leather rim + end paper with a teal wave pattern (seen mid-swing)."""
    w, h = CLOSED_W, COVER[3]
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in pass_palette(gender) for c in rgb] + [0] * 720)
    cv = Canvas(im)
    big_round_box(cv, 0, 0, w, h, 6, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
    cv.rect(4, 4, w - 5, h - 5, INK)
    cv.rect(5, 5, w - 6, h - 6, LEATHER_LIGHT)
    for y in range(5, h - 5):
        for x in range(5, w - 5):
            if (x + 2 * round(2 * math.sin(y / 5.0))) % 8 == 0:
                cv.set(x, y, LEATHER)
    return im


def leaf_image(gender="M"):
    """A blank page (with its gutter shading on the spine side) for the page-turn leaf."""
    w, h = RPAGE[1] - RPAGE[0] + 1, PAGE_B - PAGE_T + 1
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in pass_palette(gender) for c in rgb] + [0] * 720)
    cv = Canvas(im)
    cv.rect(0, 0, w - 1, h - 1, INK)
    cv.rect(0, 1, w - 2, h - 2, PAPER)
    cv.hline(1, w - 2, 1, WHITE)
    cv.hline(1, w - 2, h - 2, PAPER_SHADE)
    guilloche(cv, 1, w - 2, 2, h - 3)
    cv.vline(0, 0, h - 1, INK)
    cv.vline(1, 1, h - 2, PAPER_DARK)
    cv.vline(2, 1, h - 2, PAPER_SHADE)
    return im


# ------------------------------------------------------------------ tabs (OBJ, one per spread)
def draw_tab(cv, x, y, length, key, ink, light, face, dark, fg):
    """Index tab glued between the pages: flat root at the paper edge (x), lying over the cover's leather,
    rounded on the right. The root column is in the shade of the page block."""
    big_round_box(cv, x - 6, y, length + 6, TAB_H, 4, face, ink, light, dark)
    for yy in range(y + 1, y + TAB_H - 1):
        cv.set(x, yy, dark)
    pict_centred(cv, x + 1, y + 1, length - 2, TAB_H - 2, key, fg, dark)


def tab_sprite(key, colour, selected):
    """Index tab (TAB_W x 20, +TAB_OUT when selected): colour field + white pictogram; gold when selected."""
    pal = [(0, 0, 0)] * 16
    light, face, dark = RAMPS[colour] if not selected else ((248, 240, 168), (248, 208, 88), (216, 128, 32))
    pal[1], pal[2], pal[3], pal[4], pal[5] = (40, 40, 64), light, face, dark, (248, 248, 248)
    length = TAB_W + (TAB_OUT if selected else 0)
    im = Image.new("P", (length, TAB_H), 0)
    im.putpalette([c for rgb in [snap(c) for c in pal] for c in rgb] + [0] * 720)
    draw_tab(Canvas(im), 0, 0, length, key, 1, 2, 3, 4, 5 if not selected else 1)
    return K.sheet_rgba(im)


# ------------------------------------------------------------------ symbols (OBJ 24x24 coin)
SILVER = [(248, 248, 248), (216, 216, 232), (176, 176, 200), (128, 128, 152), (88, 88, 112)]
GOLDM = [(248, 248, 176), (248, 216, 88), (232, 168, 32), (184, 112, 24), (128, 72, 24)]
SLATE = [(232, 224, 200), (216, 208, 184), (200, 192, 168), (176, 168, 144), (160, 152, 120)]   # unearned


def medal(fkey, metal="silver", size=24):
    """Coin: ink rim, 5-step metal ramp lit from the top-left, raised inner ring, embossed pictogram."""
    ramp = {"silver": SILVER, "gold": GOLDM, "none": SLATE}[metal]
    pal = [(0, 0, 0), (40, 40, 64)] + [snap(c) for c in ramp] + [(0, 0, 0)] * 9
    im = Image.new("P", (size, size), 0)
    im.putpalette([c for rgb in pal for c in rgb] + [0] * 720)
    cv = Canvas(im)
    c = size / 2
    r = size / 2 - 0.5
    for y in range(size):
        for x in range(size):
            dx, dy = x + 0.5 - c, y + 0.5 - c
            d = math.hypot(dx, dy)
            if d > r:
                continue
            lit = -(dx + dy) / (r * 1.414)
            if d > r - 1:
                v = 1
            elif d > r - 3:                     # rim bevel
                v = 2 if lit > 0.35 else (3 if lit > -0.2 else (5 if lit > -0.6 else 6))
            elif d > r - 4:                     # groove
                v = 5 if lit > 0 else 3
            else:                               # face
                v = 3 if lit > 0.2 else (4 if lit > -0.45 else 5)
            cv.set(x, y, v)
    if metal != "none":
        pw, ph = pict_size(fkey)
        px, py = int(c - pw / 2 + 0.5), int(c - ph / 2 + 0.5)
        silhouette(cv, px, py, PICT[fkey], 2, 6)
    else:
        pw, ph = pict_size(fkey)
        px, py = int(c - pw / 2 + 0.5), int(c - ph / 2 + 0.5)
        silhouette(cv, px, py, PICT[fkey], 3, 5)
    return K.sheet_rgba(im)


# ------------------------------------------------------------------ marker fields (map OBJs)
def field_sprite(key, colour, size=15, round_=False):
    light, face, dark = RAMPS[colour]
    pal = [(0, 0, 0), (40, 40, 64), light, face, dark, (248, 248, 248)] + [(0, 0, 0)] * 10
    im = Image.new("P", (size, size), 0)
    im.putpalette([c for rgb in [snap(c) for c in pal] for c in rgb] + [0] * 720)
    cv = Canvas(im)
    if round_:
        disc(cv, size / 2, size / 2, size / 2 - 0.2, 3, 1, 2, 4)
    else:
        big_round_box(cv, 0, 0, size, size, 4, 3, 1, 2, 4)
    pw, ph = pict_size(key)
    if pw > size - 3:
        return K.sheet_rgba(im)
    pict_centred(cv, 1, 1, size - 2, size - 2, key, 5, 4)
    return K.sheet_rgba(im)


def small_pict(key, colour, w, h):
    """Pictogram on a colour field, any size (header caps)."""
    light, face, dark = RAMPS[colour]
    pal = [(0, 0, 0), (40, 40, 64), light, face, dark, (248, 248, 248)] + [(0, 0, 0)] * 10
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in [snap(c) for c in pal] for c in rgb] + [0] * 720)
    cv = Canvas(im)
    big_round_box(cv, 0, 0, w, h, 4, 3, 1, 2, 4)
    pict_centred(cv, 1, 1, w - 2, h - 2, key, 5, 4)
    return K.sheet_rgba(im)


# ------------------------------------------------------------------ cursor pieces (OBJ, gold)
GOLD_PAL = [(0, 0, 0), (40, 40, 64), (216, 128, 32), (248, 208, 88), (248, 240, 168)] + [(0, 0, 0)] * 11


def gold_ring(r=9.5):
    s = int(r * 2 + 3)
    im = Image.new("P", (s, s), 0)
    im.putpalette([c for rgb in [snap(c) for c in GOLD_PAL] for c in rgb] + [0] * 720)
    cv = Canvas(im)
    c = s / 2
    ring(cv, c, c, r + 1, 1, 1.0)
    ring(cv, c, c, r, 3, 1.3)
    ring(cv, c, c, r - 1.3, 2, 0.7)
    for y in range(s):
        for x in range(s):
            d = math.hypot(x + 0.5 - c, y + 0.5 - c)
            if r - 1.2 < d <= r and (x + y) < s * 0.7 and cv.get(x, y) == 3:
                cv.set(x, y, 4)
    ring(cv, c, c, r - 2.0, 1, 0.7)
    return K.sheet_rgba(im)


BRACKET = ["IIIIII",
           "IGGGGI",
           "IGLII.",
           "IGI...",
           "IGI...",
           "II...."]


def brackets(w, h):
    """Four gold corner brackets framing a w x h cell (4 x 8x8 OBJs)."""
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in [snap(c) for c in GOLD_PAL] for c in rgb] + [0] * 720)
    cv = Canvas(im)
    cm = {"I": 1, "G": 3, "L": 4}
    rows = BRACKET
    stamp(cv, 0, 0, rows, cm)
    stamp(cv, w - 6, 0, rows, cm, hflip=True)
    stamp(cv, 0, h - 6, rows[::-1], cm)
    stamp(cv, w - 6, h - 6, rows[::-1], cm, hflip=True)
    return K.sheet_rgba(im)
