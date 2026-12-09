"""
Pokétopia Pass mockups (design review). usage: mock_pass.py OUT_DIR

Spreads (L / R to turn the page, one index tab each):
    PASS     inner cover (crest) | data page: photo, name, ID, BP, symbols, Ⓐ Trainer Card
    MAP      Pokétopia island map with markers | details of the hovered place / facility
    SYMBOLS  six stamp spaces (silver / gold symbol) | the hovered symbol, how to earn each
    RECORDS  best streaks per facility (Lv 50 / Lv 100) | BP + saved Battle Video (Ⓐ Watch)
"""
import math
import os
import sys

UI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, UI)
os.chdir(UI)
from PIL import Image  # noqa: E402
from kit import *  # noqa: E402,F401
import kit_ext as K  # noqa: E402
import system_ext as X  # noqa: E402
import pass_art as P  # noqa: E402
from pass_art import (PAPER, PAPER_SHADE, PAPER_DARK, LEATHER_DARK, LEATHER, LEATHER_LIGHT, PRINT,  # noqa: E402
                      GOLD_DARK, GOLD, GOLD_LIGHT, NAME_FG, NAME_SH, LPAGE, RPAGE, SPINE, PAGE_T, PAGE_B)
from battle_ext import big_round_box, silhouette  # noqa: E402
from gamefont import draw_text, text_width  # noqa: E402

W, H = 240, 160
PAPER_RGB = P.pass_palette()[PAPER]

SAVE = dict(gender="M", name="KAITO", id=48213, bp=1250, here="gate",
            symbols={"spire": "gold", "club": "silver", "garden": None, "market": "silver",
                     "factory": None, "dungeon": None},
            best={"spire": (34, 12), "club": (29, 0), "garden": (4, 1), "market": (11, 3),
                  "factory": (14, 0), "dungeon": (9, 0)},
            video=("KAITO", "TYCOON", "BATTLE SPIRE", "Lv 50"))
FRESH = dict(SAVE, bp=0, symbols={k: None for k in SAVE["symbols"]}, best={k: (0, 0) for k in SAVE["best"]},
             video=None)


# ------------------------------------------------------------------ helpers
def pal_fade(pal, t, to=PAPER_RGB):
    """Palette fade toward `to` (t 0 = none, 1 = all paper), like BeginNormalPaletteFade with a colour."""
    return [snap(tuple(int(a + (b - a) * t) for a, b in zip(c, to))) for c in pal]


def sheet(pal):
    im = Image.new("P", (W, H), 0)
    im.putpalette([c for rgb in pal for c in rgb] + [0] * (768 - 48))
    return im


def comp(out, im, pal=None, at=(0, 0)):
    out.alpha_composite(K.sheet_rgba(im, pal), at)


def fade_rgba(spr, t):
    if t <= 0:
        return spr
    px = spr.load()
    out = spr.copy()
    po = out.load()
    for y in range(spr.size[1]):
        for x in range(spr.size[0]):
            r, g, b, a = px[x, y]
            if a:
                po[x, y] = snap((int(r + (PAPER_RGB[0] - r) * t), int(g + (PAPER_RGB[1] - g) * t),
                                 int(b + (PAPER_RGB[2] - b) * t))) + (255,)
    return out


def header_pill(cv, x, y, w, key, colour_idx, title, font="normal"):
    """Page header: teal pill with a pictogram cap (dex label-pill language)."""
    rounded_box(cv, x, y, w, 15, 4, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
    cv.vline(x + 17, y + 1, y + 13, INK)
    for yy in range(y + 1, y + 14):
        for xx in range(x + 1, x + 17):
            if cv.get(xx, yy) in (LEATHER, LEATHER_LIGHT, LEATHER_DARK):
                cv.set(xx, yy, LEATHER_DARK if yy == y + 13 or xx == x + 16 else (LEATHER if yy > y + 1 else LEATHER_LIGHT))
    P.pict_centred(cv, x + 1, y + 1, 16, 13, key, WHITE, INK)
    draw_text(cv, x + 21, y - 1, title, WHITE, LEATHER_DARK, font=font)


def field_label(cv, x, y, s):
    draw_text(cv, x, y, s, LEATHER, PRINT, font="small")


def page_no(cv, side, n):
    """(page numbers dropped: they collided with content)"""


def cap_pill(cv, x, y, w, h, key, face=PAPER):
    """Pill with a teal pictogram cap on the left (trainer-card icon-pill language)."""
    rounded_box(cv, x, y, w, h, 4, face, INK, WHITE, PAPER_SHADE)
    for py in range(y + 1, y + h - 1):
        for px in range(x + 1, x + 19):
            if cv.get(px, py) in (face, WHITE, PAPER_SHADE):
                cv.set(px, py, LEATHER_DARK if py == y + h - 2 else (LEATHER if py > y + 1 else LEATHER_LIGHT))
    cv.vline(x + 19, y + 1, y + h - 2, INK)
    P.pict_centred(cv, x + 1, y + 1, 18, h - 2, key, WHITE, INK)


def pill_button(cv, x, y, w, label, selected, enabled=True, key="A"):
    face, light, dark = (GOLD, GOLD_LIGHT, GOLD_DARK) if selected else (PAPER, WHITE, PAPER_SHADE)
    rounded_box(cv, x, y, w, 15, 4, face, INK, light, dark)
    kx = x + 5
    X.keypad(cv, kx, y + 4, key, WHITE if enabled else PAPER_SHADE, INK if enabled else PAPER_DARK)
    draw_text(cv, kx + 11, y - 1, label, INK if enabled else PAPER_DARK, dark if enabled else None)


# ------------------------------------------------------------------ PASS spread
def spread_pass(cv, objs, d, cursor):
    # left: inner cover. Crest in teal ink, title, admits line
    lx0, lx1 = LPAGE
    cx = (lx0 + lx1) // 2
    # perforated serial number along the top (punched holes = the paper shade + ink rim)
    serial = "%06d" % (d["id"] * 7 % 1000000)
    DIG = {"0": ["XXX", "X.X", "X.X", "X.X", "XXX"], "1": [".X.", "XX.", ".X.", ".X.", "XXX"],
           "2": ["XXX", "..X", "XXX", "X..", "XXX"], "3": ["XXX", "..X", ".XX", "..X", "XXX"],
           "4": ["X.X", "X.X", "XXX", "..X", "..X"], "5": ["XXX", "X..", "XXX", "..X", "XXX"],
           "6": ["XXX", "X..", "XXX", "X.X", "XXX"], "7": ["XXX", "..X", ".X.", ".X.", ".X."],
           "8": ["XXX", "X.X", "XXX", "X.X", "XXX"], "9": ["XXX", "X.X", "XXX", "..X", "XXX"]}
    sx = cx - (len(serial) * 8 - 2) // 2
    for i, ch in enumerate(serial):
        for r, row in enumerate(DIG[ch]):
            for q, c in enumerate(row):
                if c == "X":
                    cv.set(sx + i * 8 + q * 2, 15 + r * 2, PAPER_DARK)
    # double-ruled wave border
    for (x0, y0, x1, y1, c) in ((lx0 + 4, 28, lx1 - 6, 143, LEATHER_LIGHT), (lx0 + 6, 30, lx1 - 8, 141, PRINT)):
        for x in range(x0, x1 + 1):
            cv.set(x, y0, c)
            cv.set(x, y1, c)
        for y in range(y0, y1 + 1):
            cv.set(x0, y, c)
            cv.set(x1, y, c)
    P.crest(cv, cx - 15, 40, LEATHER, LEATHER_DARK, GOLD, LEATHER_LIGHT, LEATHER, GOLD_DARK)
    for i, (s, f, c) in enumerate((("POKéTOPIA", "normal", LEATHER_DARK), ("PASS", "normal", LEATHER))):
        draw_text(cv, cx - text_width(s, f) // 2, 72 + i * 14, s, c, PRINT, font=f)
    lines = ["This pass admits", "the bearer to the", "Tosa Battle Park."]
    for i, s in enumerate(lines):
        draw_text(cv, cx - text_width(s, "small") // 2, 104 + i * 11, s, INK_SOFT, None, font="small")

    # right: data page
    rx0, rx1 = RPAGE
    draw_text(cv, rx0 + 7, 9, "POKéTOPIA PASS", LEATHER, PRINT, font="small")
    draw_text(cv, rx1 - 6 - text_width("TOSA", "small"), 9, "TOSA", LEATHER, PRINT, font="small")
    # photo frame (the trainer pic OBJ shows through the hole, cropped to head + chest)
    fx, fy, fw, fh = rx0 + 7, 24, 42, 50
    cv.rect(fx - 1, fy - 1, fx + fw, fy + fh, INK)
    cv.rect(fx, fy, fx + fw - 1, fy + fh - 1, 0)      # hole: OBJ behind BG1
    # fields
    tx = fx + fw + 6
    field_label(cv, tx, fy - 4, "NAME")
    draw_text(cv, tx, fy + 4, d["name"], NAME_FG, NAME_SH)
    field_label(cv, tx, fy + 20, "ID No.")
    draw_text(cv, tx, fy + 28, "%05d" % d["id"], INK, PAPER_SHADE)
    # BP + symbols rows (icon pills, card language)
    y = 78
    cap_pill(cv, rx0 + 6, y, rx1 - rx0 - 11, 15, "bp")
    cap_pill(cv, rx0 + 6, y + 17, rx1 - rx0 - 11, 15, "stamp")
    bp = "%d BP" % d["bp"]
    draw_text(cv, rx1 - 9 - text_width(bp), y - 1, bp, INK, PAPER_SHADE)
    n = sum(1 for v in d["symbols"].values() if v) + sum(1 for v in d["symbols"].values() if v == "gold")
    s = "%d/12" % n
    draw_text(cv, rx1 - 9 - text_width(s), y + 16, s, INK, PAPER_SHADE)
    # Trainer Card button (the page's only hotspot)
    pill_button(cv, rx0 + 6, 112, rx1 - rx0 - 11, "Trainer Card", cursor == 0)
    # machine-readable zone (small font, 13 characters fit)
    mrz1 = ("P<TOSA" + d["name"] + "<" * 20)[:13]
    mrz2 = ("%05d<<%04d<<<<<<<<<<" % (d["id"], d["bp"]))[:13]
    for i, s in enumerate((mrz1, mrz2)):
        draw_text(cv, rx0 + 8, 124 + i * 8, s, INK_SOFT, None, font="small")
    # trainer photo: front pic OBJ (behind BG1), top 50 rows show
    spr, _ = __import__("card_ext").trainer_pic("male" if d["gender"] == "M" else "female")
    objs.append(("photo", spr, fx + fw // 2 - 32, fy - 4))


# ------------------------------------------------------------------ MAP spread
MAP_FRAME = (12, 28, 99, 117)     # x, y, w, h of the printed map on the left page
NODES = {   # key: (x, y, kind)  kind: fac / place / edge
    "gate": (37, 45, "place"), "spire": (61, 61, "fac"), "club": (39, 78, "fac"), "garden": (83, 78, "fac"),
    "factory": (45, 101, "fac"), "dungeon": (77, 101, "fac"), "safari": (32, 125, "place"),
    "corral": (78, 129, "place"), "marina": (99, 112, "place"), "market": (25, 58, "edge"),
}
ORDER = ["gate", "spire", "club", "garden", "factory", "dungeon", "safari", "corral", "marina", "market"]


def island_mask():
    m = set()
    for y in range(MAP_FRAME[1], MAP_FRAME[1] + MAP_FRAME[3]):
        for x in range(MAP_FRAME[0], MAP_FRAME[0] + MAP_FRAME[2]):
            def e(cx, cy, rx, ry):
                return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1
            wob = 1.6 * math.sin(y / 5.0) + 1.2 * math.sin(x / 4.0 + 1)
            land = (e(60 + wob * 0.6, 92, 37, 44) or e(44, 50, 22 + wob, 15) or e(30, 120, 18, 16))
            bay = e(101, 112, 13, 11) or e(66, 141, 10, 5)
            if land and not bay:
                m.add((x, y))
    return m


def draw_map(cv):
    fx, fy, fw, fh = MAP_FRAME
    big_round_box(cv, fx - 1, fy - 1, fw + 2, fh + 2, 4, P.M_SEA, P.M_INK, P.M_SEA_LT, P.M_SEA_DK)
    m = island_mask()
    # sea ripples
    for y in range(fy + 3, fy + fh - 2, 7):
        for x in range(fx + 3, fx + fw - 3):
            if (x + y * 3) % 23 < 3 and (x, y) not in m and all((x + dx, y + dy) not in m
                                                               for dx in (-3, 0, 3) for dy in (-2, 0, 2)):
                cv.set(x, y, P.M_SEA_LT)
    edge = {p for p in m if any((p[0] + dx, p[1] + dy) not in m for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))}
    near = {p for p in m if any((p[0] + dx, p[1] + dy) in edge for dx in (-2, -1, 0, 1, 2) for dy in (-2, -1, 0, 1, 2))}
    for (x, y) in m:
        cv.set(x, y, P.M_GRASS)
    for (x, y) in near:
        cv.set(x, y, P.M_SAND)
    for (x, y) in edge:
        cv.set(x, y, P.M_SAND_DK)
    # shallow-water ring outside the coast
    for (x, y) in list(edge):
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            q = (x + dx, y + dy)
            if q not in m and fx <= q[0] < fx + fw and fy <= q[1] < fy + fh:
                cv.set(q[0], q[1], P.M_SEA_LT)
    # forest (night safari, south-west) + a few tree clumps
    for (cx, cy, r) in ((26, 118, 9), (36, 130, 7), (20, 129, 5), (86, 64, 4), (32, 92, 4), (92, 92, 3)):
        for y in range(cy - r, cy + r + 1):
            for x in range(cx - r, cx + r + 1):
                if (x - cx) ** 2 + (y - cy) ** 2 <= r * r and (x, y) in m and (x, y) not in near:
                    cv.set(x, y, P.M_GRASS_DK if (x + y) % 3 else P.M_GRASS_LT)
    # light grass texture
    for (x, y) in m:
        if cv.get(x, y) == P.M_GRASS and (x * 7 + y * 13) % 29 == 0:
            cv.set(x, y, P.M_GRASS_LT)
    # rail line from the mainland (off the top-left edge) to the Gate
    rail = [(fx, 38), (26, 41), (37, 45)]
    def seg(a, b, c):
        (x0, y0), (x1, y1) = a, b
        n = max(abs(x1 - x0), abs(y1 - y0))
        for i in range(n + 1):
            x = round(x0 + (x1 - x0) * i / n)
            y = round(y0 + (y1 - y0) * i / n)
            yield x, y
    for a, b in zip(rail, rail[1:]):
        for x, y in seg(a, b, None):
            cv.set(x, y - 1, P.M_INK)
            cv.set(x, y, P.M_RAIL)
            cv.set(x, y + 1, P.M_INK)
            if x % 3 == 0:
                cv.set(x, y, P.M_WHITE)
    # roads: Gate -> park plaza -> Corral City / Safari / Marina
    roads = [((37, 45), (61, 61)), ((61, 61), (61, 89)), ((61, 89), (78, 129)), ((61, 89), (32, 125)),
             ((78, 129), (99, 112)), ((39, 78), (83, 78)), ((45, 101), (77, 101))]
    for a, b in roads:
        pts = list(seg(a, b, None))
        for x, y in pts:
            for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1)):
                if cv.get(x + dx, y + dy) not in (P.M_ROAD,):
                    cv.set(x + dx, y + dy, P.M_SHADE)
        for x, y in pts:
            cv.set(x, y, P.M_ROAD)
            cv.set(x + 1, y, P.M_ROAD)
    # Tosa Battle Park plaza (paved oval in the middle of the five facilities)
    for y in range(80, 100):
        for x in range(47, 76):
            if ((x - 61) / 14.5) ** 2 + ((y - 89.5) / 9.5) ** 2 <= 1:
                cv.set(x, y, P.M_ROAD)
    for y in range(80, 100):
        for x in range(47, 76):
            v = ((x - 61) / 14.5) ** 2 + ((y - 89.5) / 9.5) ** 2
            if 0.82 < v <= 1:
                cv.set(x, y, P.M_SHADE)
    disc(cv, 61, 89.5, 3.5, P.M_SEA, P.M_INK, P.M_SEA_LT, P.M_SEA_DK)   # fountain
    # Corral City blocks (red roofs by the bay)
    for (bx, by) in ((70, 122), (84, 121), (86, 134), (71, 135)):
        cv.rect(bx, by, bx + 5, by + 3, P.M_ROOF)
        cv.hline(bx, bx + 5, by + 4, P.M_INK)
        cv.rect(bx, by + 5, bx + 5, by + 5, P.M_SHADE)
    # pier in the marina
    for x in range(93, 104):
        cv.set(x, 117, P.M_SAND_DK)
    for y in range(110, 118):
        cv.set(103, y, P.M_SAND_DK)
    # compass rose, top right of the frame
    cxr, cyr = fx + fw - 9, fy + 8
    stamp(cv, cxr - 3, cyr - 5, ["...I...", "..IWI..", ".IWWWI.", "IIIIIII", "...I...", "...I...", "...I...",
                                 "...I...", "...I..."], {"I": P.M_INK, "W": P.M_WHITE})


def node_sprite(key, kind, d):
    if kind == "fac":
        f = P.FAC[key]
        return P.field_sprite(key, f["col"], 15)
    if kind == "edge":
        return P.field_sprite("market", "red", 15)
    pl = {p["key"]: p for p in P.PLACES}[key]
    return P.field_sprite(pl["pict"], "slate", 15, round_=True)


def place_info(key):
    if key in P.FAC:
        return P.FAC[key]
    return {p["key"]: p for p in P.PLACES}[key]


def symbol_row(cv, x, y, w, d, key):
    """Pill: SYMBOL cap + silver / gold coin minis (dim when not earned)."""
    rounded_box(cv, x, y, w, 15, 4, PAPER, INK, WHITE, PAPER_SHADE)


def spread_map(cv, mcv, objs, d, cursor):
    lx0, lx1 = LPAGE
    header_pill(cv, lx0 + 3, 12, lx1 - lx0 - 7, "map", LEATHER, "POKéTOPIA")
    draw_map(mcv)
    for key in ORDER:
        x, y, kind = NODES[key]
        spr = node_sprite(key, kind, d)
        objs.append(("node", spr, x - spr.size[0] // 2, y - spr.size[1] // 2))
    # Battle Market sits off the island: an edge chevron points along the rail line
    objs.append(("chev", None, 0, 0))
    # player head where you are
    hx, hy, _ = NODES[d["here"]]
    objs.append(("head", None, hx + 13, hy - 6))
    key = ORDER[cursor]
    x, y, kind = NODES[key]
    objs.append(("ring", P.gold_ring(9.5 if kind != "place" else 8.5), x, y))

    # right page: details
    rx0, rx1 = RPAGE
    info = place_info(key)
    title = info["name"]
    font = "normal" if text_width(title) <= rx1 - rx0 - 31 else "narrow"
    pk = key if key in P.FAC else info["pict"]
    header_pill(cv, rx0 + 4, 12, rx1 - rx0 - 8, pk, LEATHER, title, font)
    desc = info["desc"] if key != "market" else "Held off the island,\nat the food market\nin Bura City."
    for i, s in enumerate(desc.split("\n")):
        draw_text(cv, rx0 + 7, 30 + i * 13, s, INK, PAPER_SHADE, font="narrow")
    if key in P.FAC:
        f = P.FAC[key]
        y = 72
        # symbols pill: silver + gold coins; earned ones shine, the others are blank
        cap_pill(cv, rx0 + 6, y, rx1 - rx0 - 11, 30, "stamp")
        st = d["symbols"][key]
        for k, metal in enumerate(("silver", "gold")):
            have = st == "gold" or (st == "silver" and metal == "silver")
            objs.append(("coin", P.medal(key, metal if have else "none", 24), rx0 + 31 + k * 30, y + 3))
        # who runs it
        cap_pill(cv, rx0 + 6, 106, rx1 - rx0 - 11, 30, "brain")
        field_label(cv, rx0 + 30, 104, "BRAIN")
        draw_text(cv, rx0 + 30, 115, f["brain"], INK, PAPER_SHADE, font="narrow")
    else:
        if key == d["here"]:
            rounded_box(cv, rx0 + 6, 72, rx1 - rx0 - 11, 15, 4, GOLD, INK, GOLD_LIGHT, GOLD_DARK)
            draw_text(cv, rx0 + 12, 71, "You are here", INK, GOLD_DARK, font="narrow")
        if key in ("gate", "corral"):
            y = 72 if key != d["here"] else 90
            cap_pill(cv, rx0 + 6, y, rx1 - rx0 - 11, 15, "rail")
            stn = "Tosa Rail" if key == "gate" else "Tosa Rail"
            draw_text(cv, rx0 + 30, y - 1, stn, INK, PAPER_SHADE, font="narrow")
    page_no(cv, "L", 3)
    page_no(cv, "R", 4)


# ------------------------------------------------------------------ SYMBOLS spread
CELL_W, CELL_H = 46, 37
CELLS = [(LPAGE[0] + 4 + (i % 2) * (CELL_W + 4), 29 + (i // 2) * (CELL_H + 2)) for i in range(6)]


def dashed_box(cv, x, y, w, h, c):
    for xx in range(x + 2, x + w - 2):
        if xx % 3 != 0:
            cv.set(xx, y, c)
            cv.set(xx, y + h - 1, c)
    for yy in range(y + 2, y + h - 2):
        if yy % 3 != 0:
            cv.set(x, yy, c)
            cv.set(x + w - 1, yy, c)
    for (a, b) in ((x + 1, y + 1), (x + w - 2, y + 1), (x + 1, y + h - 2), (x + w - 2, y + h - 2)):
        cv.set(a, b, c)


def stamped_box(cv, x, y, w, h):
    """Earned: the space is 'stamped' - a solid teal double rule with rounded corners."""
    rounded_box(cv, x, y, w, h, 3, PAPER, LEATHER_LIGHT, PAPER, PAPER, bevel=False)
    rounded_box(cv, x + 2, y + 2, w - 4, h - 4, 2, PAPER, LEATHER_LIGHT, PAPER, PAPER, bevel=False)
    cv.rect(x + 3, y + 3, x + w - 4, y + h - 4, 0)


def empty_slot(cv, cx, cy, key):
    """Not earned: dashed circle with the facility pictogram printed faintly (no coin)."""
    for a in range(0, 360, 9):
        if (a // 9) % 2 == 0:
            x = cx + 10.5 * math.cos(math.radians(a))
            y = cy + 10.5 * math.sin(math.radians(a))
            cv.set(int(round(x - 0.5)), int(round(y - 0.5)), PAPER_SHADE)
    pw, ph = P.pict_size(key)
    silhouette(cv, cx - pw // 2, cy - ph // 2, P.PICT[key], PAPER_SHADE, None)


def spread_symbols(cv, objs, d, cursor, pop=1.0):
    lx0, lx1 = LPAGE
    header_pill(cv, lx0 + 3, 12, lx1 - lx0 - 7, "stamp", LEATHER, "SYMBOLS")
    for i, f in enumerate(P.FACILITIES):
        x, y = CELLS[i]
        st = d["symbols"][f["key"]]
        if st:
            stamped_box(cv, x, y, CELL_W, CELL_H)
        else:
            dashed_box(cv, x, y, CELL_W, CELL_H, PAPER_SHADE)
        nm = f["short"]
        draw_text(cv, x + (CELL_W - text_width(nm, "small")) // 2, y + CELL_H - 15, nm,
                  LEATHER if st else PAPER_DARK, None, font="small")
        mx, my = x + CELL_W // 2, y + 13
        if st:
            objs.append(("medal", P.medal(f["key"], st, 24), mx - 12, my - 12, i == cursor and pop))
        else:
            empty_slot(cv, mx, my, f["key"])
    cx, cy = CELLS[cursor]
    objs.append(("brackets", P.brackets(CELL_W + 4, CELL_H + 4), cx - 2, cy - 2))

    # right page: the hovered symbol
    rx0, rx1 = RPAGE
    f = P.FACILITIES[cursor]
    st = d["symbols"][f["key"]]
    font = "normal" if text_width(f["name"]) <= rx1 - rx0 - 31 else "narrow"
    header_pill(cv, rx0 + 4, 12, rx1 - rx0 - 8, f["key"], LEATHER, f["name"], font)
    # medal on a ribbon rosette
    mcx, mcy = (rx0 + rx1) // 2 + 1, 46
    for side in (-1, 1):
        for k in range(14):
            yy = mcy + 4 + k
            xx = mcx + side * (4 + k // 3)
            cv.hline(min(xx, xx + side * 5), max(xx, xx + side * 5), yy, LEATHER if k < 12 else LEATHER_DARK)
            cv.set(xx, yy, INK)
            cv.set(xx + side * 6, yy, INK)
        cv.hline(min(mcx + side * 8, mcx + side * 14), max(mcx + side * 8, mcx + side * 14), mcy + 18, INK)
    disc(cv, mcx, mcy, 15, GOLD if st == "gold" else (PAPER_SHADE if not st else WHITE), INK)
    if st:
        objs.append(("bigmedal", P.medal(f["key"], st, 24), mcx - 12, mcy - 12))
    else:
        disc(cv, mcx, mcy, 12, PAPER, None)
        empty_slot(cv, mcx, mcy, f["key"])
    nm = f["symbol"] if st else "???"
    draw_text(cv, (rx0 + rx1) // 2 + 1 - text_width(nm, "narrow") // 2, 64, nm, INK if st else PAPER_DARK,
              PAPER_SHADE if st else None, font="narrow")
    # how to earn each: first Brain win = silver, a later win = gold
    for k, (metal, how) in enumerate((("silver", "Beat the Brain"), ("gold", "Win a rematch"))):
        y = 84 + k * 20
        have = st == "gold" or (st == "silver" and metal == "silver")
        rounded_box(cv, rx0 + 6, y, rx1 - rx0 - 11, 17, 4, PAPER, INK, WHITE, PAPER_SHADE)
        objs.append(("mini", small_coin(metal if have else "none"), rx0 + 10, y + 2))
        draw_text(cv, rx0 + 26, y, how, LEATHER if have else INK, PRINT if have else PAPER_SHADE, font="narrow")
    cap_pill(cv, rx0 + 6, 124, rx1 - rx0 - 11, 17, "brain")
    draw_text(cv, rx0 + 30, 124, f["brain"], INK, PAPER_SHADE, font="narrow")


def small_coin(metal):
    """13x13 plain coin (no pictogram) for status rows."""
    ramp = {"silver": P.SILVER, "gold": P.GOLDM, "none": P.SLATE}[metal]
    pal = [(0, 0, 0), (40, 40, 64)] + [snap(c) for c in ramp] + [(0, 0, 0)] * 9
    im = Image.new("P", (13, 13), 0)
    im.putpalette([c for rgb in pal for c in rgb] + [0] * 720)
    cv = Canvas(im)
    for y in range(13):
        for x in range(13):
            dx, dy = x + 0.5 - 6.5, y + 0.5 - 6.5
            dd = math.hypot(dx, dy)
            if dd > 6.2:
                continue
            lit = -(dx + dy) / 8.5
            v = 1 if dd > 5.3 else (2 if lit > 0.4 else (3 if lit > -0.1 else (4 if lit > -0.5 else 5)))
            cv.set(x, y, v)
    cv.set(4, 4, 2)
    return K.sheet_rgba(im)


# ------------------------------------------------------------------ RECORDS spread
def spread_records(cv, objs, d, cursor):
    lx0, lx1 = LPAGE
    header_pill(cv, lx0 + 3, 12, lx1 - lx0 - 7, "records", LEATHER, "RECORDS")
    draw_text(cv, lx0 + 66 - text_width("Lv50", "small"), 26, "Lv50", LEATHER, PRINT, font="small")
    draw_text(cv, lx0 + 96 - text_width("Lv100", "small"), 26, "Lv100", LEATHER, PRINT, font="small")
    for i, f in enumerate(P.FACILITIES):
        y = 38 + i * 18
        rounded_box(cv, lx0 + 4, y, lx1 - lx0 - 9, 16, 4, PAPER, INK, WHITE, PAPER_SHADE)
        objs.append(("cap", P.small_pict(f["key"], f["col"], 19, 16), lx0 + 4, y))
        b50, b100 = d["best"][f["key"]]
        for k, v in enumerate((b50, b100)):
            vs = str(v) if v else "-"
            right = lx0 + 66 + k * 30
            draw_text(cv, right - text_width(vs), y, vs, INK if v else PAPER_DARK, PAPER_SHADE if v else None)
        if i:
            pass

    rx0, rx1 = RPAGE
    header_pill(cv, rx0 + 4, 12, rx1 - rx0 - 8, "bp", LEATHER, "BATTLE POINTS")
    # big BP readout on a gold plate
    big_round_box(cv, rx0 + 8, 31, rx1 - rx0 - 15, 26, 6, GOLD, INK, GOLD_LIGHT, GOLD_DARK)
    bp = str(d["bp"])
    draw_text(cv, rx1 - 24 - text_width(bp), 35, bp, INK, GOLD_DARK)
    draw_text(cv, rx1 - 22, 38, "BP", GOLD_DARK, None, font="small")
    P.pict(cv, rx0 + 14, 39, "bp", WHITE, GOLD_DARK)
    # battle video card
    y = 64
    field_label(cv, rx0 + 9, y - 2, "BATTLE VIDEO")
    big_round_box(cv, rx0 + 6, y + 10, rx1 - rx0 - 11, 36, 5, PAPER, INK, WHITE, PAPER_SHADE)
    P.pict(cv, rx0 + 11, y + 15, "video", LEATHER, PRINT)
    if d["video"]:
        a, b, where, lv = d["video"]
        draw_text(cv, rx0 + 26, y + 10, a, NAME_FG, NAME_SH, font="narrow")
        draw_text(cv, rx0 + 26 + text_width(a, "narrow") + 3, y + 10, "vs. " + b, INK, PAPER_SHADE, font="narrow")
        draw_text(cv, rx0 + 11, y + 26, where + "  " + lv, INK_SOFT, None, font="small")
        pill_button(cv, rx0 + 6, 118, rx1 - rx0 - 11, "Watch", cursor == 0)
    else:
        draw_text(cv, rx0 + 26, y + 10, "No battle saved", PAPER_DARK, None, font="narrow")
        pill_button(cv, rx0 + 6, 118, rx1 - rx0 - 11, "Watch", False, enabled=False)


SPREADS = {"id": spread_pass, "map": spread_map, "stamp": spread_symbols}


# ------------------------------------------------------------------ frame composer
def map_head(gender):
    import struct
    d = K.G("pokenav", "region_map")
    raw = open(os.path.join(d, ("brendan" if gender == "M" else "may") + "_icon.gbapal"), "rb").read()
    pal = []
    for i in range(16):
        v = struct.unpack_from("<H", raw, i * 2)[0]
        pal.append(((v & 31) << 3, ((v >> 5) & 31) << 3, ((v >> 10) & 31) << 3))
    return K.sheet_rgba(Image.open(os.path.join(d, ("brendan" if gender == "M" else "may") + "_icon.png")), pal)


def draw_tabs(out, sel_tab, tab_slide=None):
    for i, (key, name, col) in enumerate(P.TABS):
        sel = i == sel_tab
        y = P.TAB_Y0 + i * P.TAB_PITCH
        x = P.TAB_X - 4 + (P.TAB_OUT if sel else 0)
        out.alpha_composite(P.tab_sprite(key, col, sel), (x, y))


def render(tab="map", cursor=1, d=SAVE, fade=0.0, scroll=0, content=True, pop=1.0, book=True, tabs=True,
           cur_xy=None, bob=0):
    pal = P.pass_palette(d["gender"])
    out = K.grid_frame(scroll)
    if tabs:
        draw_tabs(out, [t[0] for t in P.TABS].index(tab))
    if book:
        b = sheet(pal)
        P.book_base(Canvas(b))
        comp(out, b)
    if not content:
        return out
    c = sheet(pal)
    m = sheet(P.MAP_PAL)
    objs = []
    cv = Canvas(c)
    if tab == "map":
        SPREADS[tab](cv, Canvas(m), objs, d, cursor)
    elif tab == "stamp":
        SPREADS[tab](cv, objs, d, cursor, pop)
    else:
        SPREADS[tab](cv, objs, d, cursor)
    # photo goes BEHIND the content art (shows through the hole only)
    for o in objs:
        if o[0] == "photo":
            spr = fade_rgba(o[1].crop((0, 0, 64, 54)), fade)
            hole = Image.new("RGBA", (W, H), (0, 0, 0, 0))
            hole.alpha_composite(spr, (o[2], o[3]))
            # clip to the frame window
            fx, fy = RPAGE[0] + 7, 24
            mask = Image.new("L", (W, H), 0)
            mask.paste(255, (fx, fy, fx + 42, fy + 50))
            bgfill = Image.new("RGBA", (W, H), (0, 0, 0, 0))
            bgfill.paste(Image.new("RGBA", (42, 50), pal_fade([(168, 208, 224)], fade)[0] + (255,)), (fx, fy))
            out.alpha_composite(bgfill)
            clipped = Image.composite(hole, Image.new("RGBA", (W, H), (0, 0, 0, 0)), mask)
            out.alpha_composite(clipped)
    comp(out, m, pal_fade(P.MAP_PAL, fade))
    comp(out, c, pal_fade(pal, fade))
    for o in objs:
        kind, spr = o[0], o[1]
        if kind == "photo" or spr is None and kind not in ("chev", "head"):
            continue
        if kind == "chev":
            ch = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
            X.chevron(ch, 4, 3, left=True)
            out.alpha_composite(fade_rgba(ch, fade), (MAP_FRAME[0] + 1, NODES["market"][1] - 5))
            continue
        if kind == "head":
            out.alpha_composite(fade_rgba(map_head(d["gender"]), fade), (o[2] - 8, o[3] - 8))
            continue
        if kind == "ring":
            cx, cy = cur_xy or (o[2], o[3])
            out.alpha_composite(fade_rgba(spr, fade), (round(cx) - spr.size[0] // 2, round(cy) - spr.size[1] // 2 - bob))
            continue
        if kind == "brackets" and cur_xy:
            out.alpha_composite(fade_rgba(spr, fade), (round(cur_xy[0]), round(cur_xy[1])))
            continue
        if kind == "medal" and len(o) > 4 and o[4]:
            s = o[4]
            if s != 1.0:
                n = max(1, round(24 * s))
                spr = spr.resize((n, n), Image.NEAREST)
                out.alpha_composite(fade_rgba(spr, fade), (o[2] + 12 - n // 2, o[3] + 12 - n // 2))
                continue
        out.alpha_composite(fade_rgba(spr, fade), (o[2], o[3]))
    return out


# ------------------------------------------------------------------ motion: open / turn / close
def ease_out(t):
    return 1 - (1 - t) ** 3


def ease_io(t):
    return 3 * t * t - 2 * t * t * t


def affine_leaf(img, s, pivot_x, y0, sy=1.0, darken=0.0, side="R"):
    """Scale img horizontally by s (anchored at pivot_x; s<0 mirrors onto the left), vertically by sy about its
    centre, like a 2x3 OBJ group sharing one affine matrix."""
    w, h = img.size
    nw = max(1, round(abs(s) * w))
    nh = max(1, round(h * sy))
    im = img.resize((nw, nh), Image.NEAREST)
    if s < 0:
        im = im.transpose(Image.FLIP_LEFT_RIGHT)
    if darken:
        im = fade_to(im, (16, 24, 40), darken)
    x = pivot_x if s >= 0 else pivot_x - nw
    y = y0 - (nh - h) // 2
    return im, x, y


def fade_to(im, col, t):
    px = im.load()
    out = im.copy()
    po = out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            r, g, b, a = px[x, y]
            if a:
                po[x, y] = snap((int(r + (col[0] - r) * t), int(g + (col[1] - g) * t), int(b + (col[2] - b) * t))) + (a,)
    return out


def open_frames(d=SAVE, tab="id", cursor=0):
    """Closed pass zooms in at the centre (affine), slides right onto its spine, the cover swings open to the
    left (front -> inside at the fold), then the spread's content fades in from paper."""
    frames = []
    front = K.sheet_rgba(P.cover_front(d["gender"]))
    inside = K.sheet_rgba(P.cover_inside(d["gender"]))
    cw, ch = front.size
    cy0 = P.COVER[1]
    # 1) zoom 0.25 -> 1.0 with overshoot (12 frames)
    for f in range(13):
        t = f / 12
        s = 0.25 + 0.75 * (1 + 0.18 * math.sin(math.pi * t) * (1 - t)) * ease_out(t) / 1.0
        s = min(s, 1.06)
        out = K.grid_frame(f // 4)
        im = front.resize((max(1, round(cw * s)), max(1, round(ch * s))), Image.NEAREST)
        out.alpha_composite(im, (120 - im.size[0] // 2, cy0 + ch // 2 - im.size[1] // 2))
        frames.append(out)
    # 2) slide right so the spine sits at SPINE - 2 (8 frames); tabs slide out from under it
    x_start, x_end = 120 - cw // 2, SPINE - 4
    for f in range(1, 9):
        t = ease_io(f / 8)
        x = round(x_start + (x_end - x_start) * t)
        out = K.grid_frame((13 + f) // 4)
        b = sheet(P.pass_palette(d["gender"]))
        out.alpha_composite(front, (x, cy0))
        frames.append(out)
    # 3) swing open: front 1 -> 0 (darkening), inside 0 -> 1 on the left (14 frames)
    for f in range(1, 15):
        t = ease_io(f / 14)
        out = K.grid_frame((21 + f) // 4)
        b = sheet(P.pass_palette(d["gender"]))
        P.book_base(Canvas(b), left=t >= 1.0, right=True)
        comp(out, b)
        s = 1 - 2 * t
        sy = 1 + 0.06 * math.sin(math.pi * t)
        if s >= 0:
            im, x, y = affine_leaf(front, s, x_end, cy0, sy, darken=0.45 * (1 - s))
        else:
            im, x, y = affine_leaf(inside, s, x_end + 4, cy0, sy, darken=0.45 * (1 + s), side="L")
        if t < 1.0:
            out.alpha_composite(im, (x, y))
        frames.append(out)
    # 4) tabs slide out + content fades in (6 frames)
    for f in range(1, 7):
        t = f / 6
        out = render(tab, cursor, d, fade=1 - t, scroll=(35 + f) // 4)
        frames.append(out)
    return frames


def turn_frames(d, tab_a, tab_b, cur_a, cur_b, forward=True, scroll0=0):
    """Page turn: content fades to paper (4f), a blank leaf flips over the spine (14f, affine, darkening at
    the vertical), the new spread fades in (4f). The gold tab jumps when the turn starts."""
    frames = []
    leaf = K.sheet_rgba(P.leaf_image(d["gender"]))
    lw = leaf.size[0]
    for f in range(1, 5):
        frames.append(render(tab_a, cur_a, d, fade=f / 4, scroll=(scroll0 + f) // 4))
    for f in range(1, 15):
        t = ease_io(f / 14)
        out = render(tab_b, cur_b, d, content=False, scroll=(scroll0 + 4 + f) // 4)
        s = (1 - 2 * t) if forward else (-1 + 2 * t)
        sy = 1 + 0.07 * math.sin(math.pi * t)
        dk = 0.5 * (1 - abs(s))
        im, x, y = affine_leaf(leaf, s if s != 0 else 0.01, SPINE, PAGE_T, sy, darken=dk)
        # shadow cast on the page the leaf is lifting off
        out.alpha_composite(im, (x, y))
        frames.append(out)
    for f in range(1, 5):
        frames.append(render(tab_b, cur_b, d, fade=1 - f / 4, scroll=(scroll0 + 18 + f) // 4))
    return frames


def close_frames(d, tab, cursor, scroll0=0):
    frames = []
    front = K.sheet_rgba(P.cover_front(d["gender"]))
    inside = K.sheet_rgba(P.cover_inside(d["gender"]))
    cy0 = P.COVER[1]
    x_end = SPINE - 4
    for f in range(1, 4):
        frames.append(render(tab, cursor, d, fade=f / 3, scroll=(scroll0 + f) // 4))
    for f in range(1, 13):
        t = ease_io(f / 12)
        out = K.grid_frame((scroll0 + 3 + f) // 4)
        b = sheet(P.pass_palette(d["gender"]))
        P.book_base(Canvas(b), left=False, right=True)
        comp(out, b)
        s = -1 + 2 * t
        sy = 1 + 0.06 * math.sin(math.pi * t)
        if s < 0:
            im, x, y = affine_leaf(inside, s, x_end + 4, cy0, sy, darken=0.45 * (1 + s))
        else:
            im, x, y = affine_leaf(front, max(s, 0.01), x_end, cy0, sy, darken=0.45 * (1 - s))
        out.alpha_composite(im, (x, y))
        frames.append(out)
    # shrink away
    cw, ch = front.size
    for f in range(1, 9):
        t = f / 8
        s = 1 - 0.75 * t * t
        out = K.grid_frame((scroll0 + 15 + f) // 4)
        im = front.resize((max(1, round(cw * s)), max(1, round(ch * s))), Image.NEAREST)
        im = fade_to(im, (24, 24, 32), t * 0.8)
        cx = x_end + cw // 2 + round((120 - x_end - cw // 2) * ease_io(t))
        out.alpha_composite(im, (cx - im.size[0] // 2, cy0 + ch // 2 - im.size[1] // 2))
        frames.append(out)
    return frames


def cursor_xy(tab, c):
    if tab == "map":
        x, y, _ = NODES[ORDER[c]]
        return x, y
    x, y = CELLS[c]
    return x - 2, y - 2


def cursor_frames(d, tab, path, scroll0=0, hold=16):
    """Gold cursor glides between targets (6 frames, ease-out); the map ring bobs 1 px while resting; on the
    SYMBOLS page the hovered symbol pops (affine 1.0 -> 1.25 -> 1.1) when the brackets arrive."""
    frames = []
    pops = [1.0, 1.12, 1.22, 1.25, 1.2, 1.15, 1.12, 1.1]
    for a, b in zip(path, path[1:]):
        (x0, y0), (x1, y1) = cursor_xy(tab, a), cursor_xy(tab, b)
        for f in range(1, 7):
            t = ease_out(f / 6)
            frames.append(render(tab, b, d, scroll=(scroll0 + len(frames)) // 4,
                                 cur_xy=(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t), pop=1.0))
        for f in range(hold):
            bob = 1 if (f // 8) % 2 == 1 else 0
            pop = pops[f] if f < len(pops) else 1.1
            frames.append(render(tab, b, d, scroll=(scroll0 + len(frames)) // 4, bob=bob if tab == "map" else 0,
                                 pop=pop))
    return frames


# ------------------------------------------------------------------ output
def save3(im, path):
    K.upscale(im.convert("RGB"), 3).save(path)


def gif(frames, path, durs=None, scale=2):
    fr = [K.upscale(f.convert("RGB"), scale) for f in frames]
    durs = durs or [33] * len(fr)
    fr[0].save(path, save_all=True, append_images=fr[1:], duration=durs, loop=0)


PASS_ICON = [
    "................",
    "..kkkkkkkkkkk...",
    ".kBbbbbbbbbbck..",
    ".kBbbbyyybbbbkk.",
    ".kBbbybbbybbbkwk",
    ".kBbybbybbybbkwk",
    ".kBbyyyyyyybbkwk",
    ".kBbybbbbbybbkwk",
    ".kBbbybbbybbbkwk",
    ".kBbbbyyybbbbkwk",
    ".kBbbbbbbbbbbkwk",
    ".kBbbyyyyybbbkwk",
    ".kBbbbbbbbbbbkwk",
    ".kBBBBBBBBBBBkmk",
    "..kkkkkkkkkkkkk.",
    "................",
]


def pass_icon(muted=0.0):
    import menu_icons as MI
    im = Image.new("P", (16, 16), 0)
    pal = list(MI.PALETTE)
    if muted:
        pal = [snap(tuple(int(v + (g - v) * muted) for v, g in zip(c, (184, 184, 200)))) for c in pal]
        pal[1] = MI.PALETTE[1]
    im.putpalette([c for rgb in pal for c in rgb] + [0] * 720)
    stamp(Canvas(im), 0, 0, PASS_ICON, MI.CMAP)
    return K.sheet_rgba(im)


def start_menu_frame(cursor=5, slide=0, chip_slide=0, pitch=17):
    """Start menu v2 with the new PASS entry (9 rows -> 17 px pitch so the banner fits 160 px)."""
    import mock_start_v2 as S
    old_icon, old_pitch = X.menu_icon, S.PITCH
    X.menu_icon = lambda name, muted=0.0: pass_icon(muted) if name == "PASS" else old_icon(name, muted)
    S.PITCH = pitch
    S.LABEL["PASS"] = "PASS"
    try:
        entries = ["POKéDEX", "POKéMON", "BAG", "PHONE", "PLAYER", "PASS", "SAVE", "OPTION", "EXIT"]
        out = X.field_scene("brendan")
        S.chip_bare(out, slide=chip_slide)
        S.start_v2(out, entries, cursor, "M", "KAITO", "B", slide)
    finally:
        X.menu_icon, S.PITCH = old_icon, old_pitch
    return out


def main(out, quick=False):
    os.makedirs(out, exist_ok=True)
    shots = [
        ("01_start_menu.png", start_menu_frame()),
        ("02_pass.png", render("id", 0)),
        ("03_map_spire.png", render("map", 1)),
        ("04_map_gate.png", render("map", 0)),
        ("05_map_market.png", render("map", 9)),
        ("06_symbols_spire.png", render("stamp", 0)),
        ("07_symbols_garden.png", render("stamp", 2)),
        ("08_symbols_fresh.png", render("stamp", 0, FRESH)),
        ("09_pass_female.png", render("id", 0, dict(SAVE, gender="F", name="HANA", id=30571, bp=0))),
        ("10_cover.png", None),
    ]
    for name, im in shots:
        if im is None:
            im = K.grid_frame(0)
            fr = K.sheet_rgba(P.cover_front("M"))
            im.alpha_composite(fr, (120 - fr.size[0] // 2, P.COVER[1]))
        save3(im, os.path.join(out, name))
    if quick:
        return
    n = 0
    fr = open_frames()
    n += len(fr)
    hold = [render("id", 0, scroll=(n + i) // 4) for i in range(20)]
    n += 20
    fr2 = turn_frames(SAVE, "id", "map", 0, 0, True, n)
    n += len(fr2)
    fr3 = cursor_frames(SAVE, "map", [0, 1, 3, 2, 9], n)
    n += len(fr3)
    fr4 = turn_frames(SAVE, "map", "stamp", 9, 0, True, n)
    n += len(fr4)
    fr5 = cursor_frames(SAVE, "stamp", [0, 1, 3, 2], n)
    n += len(fr5)
    fr6 = turn_frames(SAVE, "stamp", "map", 2, 1, False, n)
    n += len(fr6)
    fr7 = close_frames(SAVE, "map", 1, n)
    allf = fr + hold + fr2 + fr3 + fr4 + fr5 + fr6 + fr7
    durs = [33] * len(allf)
    durs[-1] = 900
    gif(allf, os.path.join(out, "pass_motion.gif"), durs)
    gif(fr + hold[:10], os.path.join(out, "open_x3.gif"), [33] * (len(fr) + 9) + [900], scale=3)
    gif(fr4 + fr5[:30], os.path.join(out, "turn_x3.gif"), [33] * (len(fr4) + 29) + [700], scale=3)
    keys = [("zoom in", fr[6]), ("slide onto the spine", fr[16]), ("cover swings open", fr[25]),
            ("inside of the cover", fr[30]), ("page turn: leaf lifts", fr2[8]), ("page turn: leaf lands", fr2[14])]
    X.sheet_grid(keys, 3).convert("RGB").save(os.path.join(out, "motion_stills.png"))
    print(len(allf), "frames")


if __name__ == "__main__":
    main(sys.argv[1], len(sys.argv) > 2)
