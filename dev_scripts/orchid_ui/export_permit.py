"""
Export the Trainer's Permit (approved 2026-12-10, mock_permit.py) to game assets.
Every piece is drawn with the mockup's own code, so ROM art == mock art. Replaces export_card.py
(the old Orchid Trainer Card); the output files and the C symbols keep their names.

BG layout (src/trainer_card.c, Orchid path = every card except FRLG-format link cards):
  BG0  card art: edge, header band + weave + stars + microprint, face weave, rosette, photo
       block, seal, empty badge discs / back: ghost portrait + signature line  charblock 0  prio 2
  BG1  one text window over the card (card palette)                        charblock 2  prio 0
  BG2  scrolling grid (grid tiles appended to the BG0 tiles)               charblock 0  prio 3
  BG3  earned badges (pre-shifted to their spots) + trainer pic            charblock 1  prio 1
The flip writes the same per-scanline VOFS to BG0, BG1 and BG3, so the whole card folds.

BG0 tilemaps composed at runtime from:
  * the front map (player) and the link / Union Room front map (no badge row), 0 stars, no badges,
  * a back map per gender (the ghost portrait is the bearer's front pic),
  * the header star patch for 0-4 stars (same cells on every map),
  * one "earned" patch per badge spot (the empty disc goes away; the badge on BG3 covers it).
All labels and values are text (BG1). Tier and gender are palette-only
(card.pal = 5 male tiers, 5 female tiers, then the grid).

Writes (under the repo root):
  graphics/trainer_card/orchid/tiles.png    BG0 tiles + 4 grid tiles
  graphics/trainer_card/orchid/badges.png   BG3 tiles: badge k already shifted to spot k
  graphics/trainer_card/orchid/badges_sevii.png  the same for Sevii's, numbered after Tosa's
  graphics/trainer_card/orchid/socket.png   OBJ 16x16: the empty disc, while a row slides
  graphics/trainer_card/orchid/stamps.png   BG3 tiles of the stamp page's five stamps, earned and not (G2)
  graphics/trainer_card/orchid/stamp_ink.png OBJ 64x64 x 10: each stamp's wet ink, spread then not
  graphics/trainer_card/orchid/stamper.png  OBJ 64x64 x 2: the wooden stamper (stamp_tool.py), at rest and pressed
  graphics/trainer_card/orchid/card.pal     11 BG palettes
  src/data/trainer_card_orchid.h            layout constants, tilemaps and patches

usage: export_permit.py
"""
import os
from PIL import Image
from kit import *
import card_ext as C
import mock_card as M
import mock_permit as P
from backdrop import GRID_PAL, grid_tile_image
import mock_permit_stamps as PS
import stamp_tool as ST

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "trainer_card", "orchid")
HEADER = os.path.join(ROOT, "src", "data", "trainer_card_orchid.h")
COLS, ROWS = 30, 20

# BG3: trainer pic window (tiles) over the photo block - covers the pic of either gender (asserted)
PIC_WIN = (2, 4, 9, 10)           # left, top, w, h
PIC_BASE_BLOCK = 0x60             # after the badge tiles (asserted)
TEXT_WIN = (1, 1)                 # BG1 card text window origin (tiles), 28x18 as vanilla
STAMP_BASE = PIC_BASE_BLOCK + PIC_WIN[2] * PIC_WIN[3]   # BG3: the stamp page's tiles follow the trainer pic window
STAMP_W, STAMP_H = 52, 38
STAMP_SPOTS = [(18, 33), (94, 33), (170, 33), (56, 89), (132, 89)]   # mock_permit_stamps.draw_A, look A (the owner's pick)


def pad16(p):
    return list(p) + [(0, 0, 0)] * (16 - len(p))


class Tiler:
    """Single-palette tile set with GBA flip dedupe."""

    def __init__(self):
        self.tiles = [tuple([0] * 64)]
        self.lookup = {self.tiles[0]: 0}

    def add(self, t):
        if t in self.lookup:
            return self.lookup[t]
        for hf, vf in ((1, 0), (0, 1), (1, 1)):
            f = tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))
            if f in self.lookup:
                return self.lookup[f] | (hf << 10) | (vf << 11)
        i = len(self.tiles)
        self.tiles.append(t)
        self.lookup[t] = i
        return i

    def tilemap(self, im):
        px = im.load()
        tm = []
        for cy in range(ROWS):
            for cx in range(COLS):
                vals = tuple(px[cx * 8 + x, cy * 8 + y] for y in range(8) for x in range(8))
                assert max(vals) < 16, "cell (%d,%d) uses a colour outside the card palette" % (cx, cy)
                tm.append(self.add(vals))
        return tm


def save_indexed(tiles, path, pal):
    per_row = 16
    rows = (len(tiles) + per_row - 1) // per_row
    im = Image.new("P", (per_row * 8, rows * 8), 0)
    flat = [c for rgb in pal for c in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    px = im.load()
    for i, t in enumerate(tiles):
        ox, oy = (i % per_row) * 8, (i // per_row) * 8
        for j, c in enumerate(t):
            px[ox + j % 8, oy + j // 8] = c
    im.save(path, transparency=0)


# ---------------------------------------------------------------- art renders (mock code)
BASE = dict(M.HERO, stars=0, badges=0)


def front(link=False, **kw):
    im = C.card_sheet(M.W, M.H)
    P.draw_front_art(Canvas(im), dict(BASE, **kw), link)
    return im


def back(**kw):
    im = C.card_sheet(M.W, M.H)
    P.draw_back_art(Canvas(im), dict(BASE, **kw))
    return im


def face(**kw):
    im = C.card_sheet(M.W, M.H)
    P.card_face(Canvas(im), dict(BASE, **kw)["stars"])
    return im


def diff_cells(a, b):
    return {i for i, (x, y) in enumerate(zip(a, b)) if x != y}


def rect_of(cells):
    xs = [i % COLS for i in cells]
    ys = [i // COLS for i in cells]
    return min(xs), min(ys), max(xs) - min(xs) + 1, max(ys) - min(ys) + 1


def rect_entries(tm, r):
    x, y, w, h = r
    return [[tm[(y + j) * COLS + x + i] for i in range(w)] for j in range(h)]


def in_rect(i, r):
    x, y, w, h = r
    return x <= i % COLS < x + w and y <= i // COLS < y + h


def overlaps(a, b):
    return a[0] < b[0] + b[2] and b[0] < a[0] + a[2] and a[1] < b[1] + b[3] and b[1] < a[1] + a[3]


def export_bg0():
    T = Tiler()
    f_base = T.tilemap(front())
    l_base = T.tilemap(front(link=True))
    backs = {g: T.tilemap(back(gender=g)) for g in ("male", "female")}
    stamps_face = T.tilemap(face())                      # the stamp page: the card's face and nothing else (BG3 has the stamps)
    # the front art does not depend on the POKeDEX row (fields are text)
    assert T.tilemap(front(has_dex=False)) == f_base

    # header stars: one rect, an entry set per star count, identical on every map
    star_maps = [T.tilemap(front(stars=s)) for s in range(5)]
    cells = set()
    for s in range(5):
        cells |= diff_cells(f_base, star_maps[s])
    pip_rect = rect_of(cells)
    pips = []
    for s in range(5):
        others = [(T.tilemap(front(link=True, stars=s)), l_base)]
        others += [(T.tilemap(back(gender=g, stars=s)), backs[g]) for g in backs]
        others += [(T.tilemap(face(stars=s)), stamps_face)]
        for other, base in others:
            for i in diff_cells(other, base):
                assert in_rect(i, pip_rect), "star change outside the star rect"
            assert rect_entries(other, pip_rect) == rect_entries(star_maps[s], pip_rect)
        pips.append(rect_entries(star_maps[s], pip_rect))

    # badge spots: badge k earned (others empty) -> rect + entries per spot
    sockets = []
    prev = f_base
    for k in range(8):
        cur = T.tilemap(front(badges=k + 1))
        r = rect_of(diff_cells(prev, cur))
        for (r2, _) in sockets:
            assert not overlaps(r, r2), "badge spot patches overlap"
        assert r[2] <= 3 and r[3] <= 3
        sockets.append((r, rect_entries(cur, r)))
        prev = cur

    n_art = len(T.tiles)
    grid_base = n_art
    g = grid_tile_image().load()
    for ty in range(2):
        for tx in range(2):
            T.tiles.append(tuple(g[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8)))
    assert len(T.tiles) <= 512, "BG0 + grid must fit charblock 0"
    save_indexed(T.tiles, os.path.join(OUT, "tiles.png"), C.card_palette("male", 0))
    return dict(front=f_base, link=l_base, back_m=backs["male"], back_f=backs["female"], stamps=stamps_face, pip_rect=pip_rect,
                pips=pips, sockets=sockets, n_art=n_art, grid_base=grid_base, n_tiles=len(T.tiles))


# ---------------------------------------------------------------- BG3 badges
def export_badges(name="badges.png", base=1):
    """One region's eight badges. Their tiles are numbered from `base` (tile 0 is the blank one both share)."""
    src = Image.open(G_("trainer_card", name))
    pal = [snap(tuple(src.getpalette()[k * 3:k * 3 + 3])) for k in range(16)]
    T = Tiler()
    out = []
    for k in range(8):
        sheet = Image.new("P", (M.W, M.H), 0)
        x0, y0 = P.BADGE_X0 + k * P.BADGE_P, P.BADGE_Y
        sheet.paste(src.crop((k * 16, 0, k * 16 + 16, 16)), (x0, y0))
        px = sheet.load()
        r = (x0 // 8, y0 // 8, (x0 + 15) // 8 - x0 // 8 + 1, (y0 + 15) // 8 - y0 // 8 + 1)
        for (r2, _) in out:
            assert not overlaps(r, r2), "badge %d shares tile cells with another badge" % k
        ent = []
        for j in range(r[3]):
            row = []
            for i in range(r[2]):
                ccx, ccy = r[0] + i, r[1] + j
                vals = tuple(px[ccx * 8 + x, ccy * 8 + y] for y in range(8) for x in range(8))
                e = T.add(vals) if any(vals) else 0
                row.append(e + base - 1 if e else 0)
            ent.append(row)
        out.append((r, ent))
    assert base - 1 + len(T.tiles) <= PIC_BASE_BLOCK, "badge tiles run into the trainer pic window"
    save_indexed(T.tiles, os.path.join(OUT, name), pal)
    return out, len(T.tiles)


def export_socket():
    """The empty disc as a sprite, for the sliding row: the same shape and palette index as on the card."""
    im = Image.new("P", (16, 16), 0)
    im.putpalette([c for rgb in pad16(C.card_palette("male", 0)) for c in rgb] + [0] * (768 - 48))
    disc(Canvas(im), 8, 8, 7, PANEL_SHADE, None)
    im.save(os.path.join(OUT, "socket.png"), transparency=0)


# ---------------------------------------------------------------- the stamp page (G2)
def stamp_spots():
    """(key, Leader, x, y) of each stamp's top left, in screen pixels"""
    out = []
    for (key, move, who, town, shape), (x, y) in zip(PS.MOVES, STAMP_SPOTS):
        nx, ny = PS.NUDGE[key]
        out.append((key, move, who, shape, x + nx, y + ny))
    return out


def export_stamps():
    """BG3 patches, transparent round each stamp so the card's face shows: [k] = (rect, [faint, earned])"""
    T = Tiler(); out = []
    for key, move, who, shape, x, y in stamp_spots():
        r = (x // 8, y // 8, (x + STAMP_W - 1) // 8 - x // 8 + 1, (y + STAMP_H - 1) // 8 - y // 8 + 1)
        assert r[2] <= 8 and r[3] <= 6
        for (r2, _) in out:
            assert not overlaps(r, r2), "stamp %s shares tile cells with another" % key
        ents = []
        for earned in (False, True):
            sheet = Image.new("P", (M.W, M.H), 0)
            PS.put_stamp(Canvas(sheet), x, y, key, shape, move, earned, w=STAMP_W, h=STAMP_H)
            px = sheet.load(); ent = []
            for j in range(r[3]):
                row = []
                for i in range(r[2]):
                    vals = tuple(px[(r[0] + i) * 8 + xx, (r[1] + j) * 8 + yy] for yy in range(8) for xx in range(8))
                    e = T.add(vals) if any(vals) else 0
                    row.append(((e & 0x3FF) + STAMP_BASE - 1) | (e & 0xC00) if e else 0)
                ent.append(row)
            ents.append(ent)
        out.append((r, ents))
    assert STAMP_BASE - 1 + len(T.tiles) <= 512, "the stamp page's tiles run out of charblock 1"
    save_indexed(T.tiles[1:], os.path.join(OUT, "stamps.png"), C.card_palette("male", 0))
    return out, len(T.tiles) - 1


def export_stamp_ink():
    """each stamp's ink, all dark, as a 64x64 sprite whose top left is one pixel up and left of the stamp:
    frame 2k spread a little (the moment it lands), 2k + 1 not"""
    frames = []
    for key, move, who, shape, x, y in stamp_spots():
        tones = PS.stamp_tones(key, shape, move, True, STAMP_W, STAMP_H)
        for spread in (True, False):
            im = Image.new("P", (64, 64), 0); px = im.load()
            for (sx, sy) in tones:
                px[sx + 1, sy + 1] = INK
                if spread and (sx * 7 + sy * 13) % 5 == 0:
                    dx, dy = [(1, 0), (0, 1), (-1, 0), (0, -1)][(sx + sy) % 4]
                    px[sx + 1 + dx, sy + 1 + dy] = INK
            frames.append(im)
    sheet = Image.new("P", (64, 64 * len(frames)), 0)
    sheet.putpalette([c for rgb in pad16(C.card_palette("male", 0)) for c in rgb] + [0] * (768 - 48))
    for i, f in enumerate(frames):
        sheet.paste(f, (0, 64 * i))
    sheet.save(os.path.join(OUT, "stamp_ink.png"), transparency=0)


def export_stamper():
    """two 64x64 frames, at rest and pressed 2 px, bottom-aligned; 16 colours of its own"""
    pal = [(0, 0, 0)] + ST.COLOURS
    sheet = Image.new("P", (64, 128), 0)
    sheet.putpalette([c for rgb in pad16(pal) for c in rgb] + [0] * (768 - 48))
    hmax = 0
    for i, sq in enumerate((0, 2)):
        im = ST.stamper(sq, True); hmax = max(hmax, im.height); assert im.width <= 64 and im.height <= 64
        a = im.load(); px = sheet.load()
        for yy in range(im.height):
            for xx in range(im.width):
                if a[xx, yy][3]:
                    px[xx, 64 * i + 64 - im.height + yy] = pal.index(a[xx, yy][:3])
    sheet.save(os.path.join(OUT, "stamper.png"), transparency=0)


def G_(*p):
    return os.path.join(ROOT, "graphics", *p)


# ---------------------------------------------------------------- trainer pic placement
def pic_positions():
    px, py, pw, ph = P.PHOTO
    wx, wy, ww, wh = PIC_WIN
    res = {}
    for g in ("male", "female"):
        pic, _ = C.trainer_pic(g)
        bb = pic.getbbox()
        x, y = px, py + ph - 64           # bottom-aligned on the photo block (mock_permit.layers)
        assert wx * 8 <= x + bb[0] and x + bb[2] <= (wx + ww) * 8, (g, x, bb)
        assert wy * 8 <= y + bb[1] and y + bb[3] <= (wy + wh) * 8, (g, y, bb)
        res[g] = (x - wx * 8, y - wy * 8)
    # no overlap with the badges (BG3)
    assert wy + wh <= P.BADGE_Y // 8
    return res


# ---------------------------------------------------------------- palettes
def export_pal():
    pals = []
    for theme in ("male", "female"):
        for t in range(5):
            pals += pad16(C.card_palette(theme, t))
    pals += pad16(GRID_PAL)
    write_jasc(os.path.join(OUT, "card.pal"), pals)


# ---------------------------------------------------------------- header
def arr2(rows):
    return "{" + ", ".join("{" + ", ".join("0x%04X" % e for e in r) + "}" for r in rows) + "}"


def write_header(bg, badges, n_badge_tiles, sevii, n_sevii_tiles, pics, stamps=None, n_stamp_tiles=0):
    L = []
    A = L.append
    tx, ty = TEXT_WIN
    ox, oy = tx * 8, ty * 8
    A("// GENERATED by dev_scripts/orchid_ui/export_permit.py - do not edit by hand.")
    A("// Trainer's Permit (mock_permit.py).")
    A("#ifndef GUARD_DATA_TRAINER_CARD_ORCHID_H")
    A("#define GUARD_DATA_TRAINER_CARD_ORCHID_H")
    A("")
    A("// BG palettes (graphics/trainer_card/orchid/card.pal): [gender * 5 + stars], then the grid")
    A("#define OCARD_PAL_CARD        0")
    A("#define OCARD_PAL_BADGES      1")
    A("#define OCARD_PAL_GRID        2")
    A("#define OCARD_PAL_SEVII       3   // Sevii's badges")
    A("#define OCARD_PAL_PIC         8")
    A("#define OCARD_NUM_TIERS       5")
    A("#define OCARD_GRID_PAL_INDEX  10   // palette index of the grid inside card.pal")
    A("")
    A("// BG0 tiles (tiles.png): %d art tiles, then the grid TL, TR, BL, BR" % bg["n_art"])
    A("#define OCARD_NUM_TILES       %d" % bg["n_tiles"])
    A("#define OCARD_GRID_TILE       %d" % bg["grid_base"])
    A("// BG3 tiles (badges.png): %d; the trainer pic window follows" % n_badge_tiles)
    A("#define OCARD_NUM_BADGE_TILES %d" % n_badge_tiles)
    A("// then Sevii's (badges_sevii.png), %d of them. Both files start with a blank tile, and this one's is left out" % n_sevii_tiles)
    A("#define OCARD_NUM_SEVII_TILES %d" % n_sevii_tiles)
    wx, wy, ww, wh = PIC_WIN
    A("#define OCARD_PIC_WIN_X       %d" % wx)
    A("#define OCARD_PIC_WIN_Y       %d" % wy)
    A("#define OCARD_PIC_WIN_W       %d" % ww)
    A("#define OCARD_PIC_WIN_H       %d" % wh)
    A("#define OCARD_PIC_BASE_BLOCK  0x%X" % PIC_BASE_BLOCK)
    A("#define OCARD_PIC_X_MALE      %d   // 64x64 pic top-left inside the window" % pics["male"][0])
    A("#define OCARD_PIC_Y_MALE      %d" % pics["male"][1])
    A("#define OCARD_PIC_X_FEMALE    %d" % pics["female"][0])
    A("#define OCARD_PIC_Y_FEMALE    %d" % pics["female"][1])
    A("")
    A("// Text (BG1 window at tile %d,%d; coordinates are window pixels). Labels: FONT_SMALL." % TEXT_WIN)
    A("#define OCARD_TEXT_WIN_X      %d" % tx)
    A("#define OCARD_TEXT_WIN_Y      %d" % ty)
    A("#define OCARD_TITLE_X         %d" % (P.TITLE[0] - ox))
    A("#define OCARD_TITLE_Y         %d" % (P.TITLE[1] - oy))
    A("#define OCARD_LABEL_X         %d   // front field labels" % (P.FX0 - ox))
    A("#define OCARD_LABEL_DY        %d   // label y = value row y + this" % P.LABEL_DY)
    A("#define OCARD_VALUE_RIGHT     %d   // front values end here" % (P.FX1 - ox))
    A("#define OCARD_FRONT_MAX_ROWS  5")
    A("static const u8 sOrchidCardRowY[OCARD_FRONT_MAX_ROWS] = {%s};"
      % ", ".join(str(P.ROW_Y0 + k * P.ROW_P - oy) for k in range(5)))
    A("#define OCARD_BACK_LABEL_X    %d" % (P.BACK_X0 - ox))
    A("#define OCARD_BACK_VALUE_RIGHT %d" % (P.BACK_X1 - ox))
    A("#define OCARD_BACK_ROW_Y0     %d   // + k * OCARD_BACK_PITCH" % (P.BACK_Y0 - oy))
    A("#define OCARD_BACK_PITCH      %d" % P.BACK_P)
    A("#define OCARD_BACK_MAX_ROWS   %d" % P.BACK_MAX_ROWS)
    A("#define OCARD_SIG_NAME_X      %d" % (P.SIG_NAME[0] - ox))
    A("#define OCARD_SIG_NAME_Y      %d" % (P.SIG_NAME[1] - oy))
    A("#define OCARD_SIG_CAPTION_X   %d   // 'SIGNATURE', FONT_SMALL" % (P.SIG_CAPTION[0] - ox))
    A("#define OCARD_SIG_CAPTION_Y   %d" % (P.SIG_CAPTION[1] - oy))
    A("#define OCARD_SERIAL_RIGHT    %d   // 'TP<TOSA<nnnnn', FONT_SMALL, right-aligned" % (P.SERIAL_RIGHT - ox))
    A("#define OCARD_SERIAL_Y        %d" % (P.SERIAL_Y - oy))
    A("// link / Union Room front: 'BADGES' label + count under it, profile phrase (2 lines of 2 words)")
    A("#define OCARD_LINK_LABEL_X    %d" % (P.LINK_LABEL[0] - ox))
    A("#define OCARD_LINK_LABEL_Y    %d" % (P.LINK_LABEL[1] - oy))
    A("#define OCARD_LINK_COUNT_Y    %d   // count centred under the label" % (P.LINK_COUNT_Y - oy))
    A("#define OCARD_PHRASE_X        %d" % (P.PHRASE_X - ox))
    A("#define OCARD_PHRASE_GAP      %d   // second word starts at x + width(first) + gap" % P.PHRASE_GAP)
    A("static const u8 sOrchidCardPhraseY[2] = {%s};" % ", ".join(str(v - oy) for v in P.PHRASE_Y))
    A("")
    A("// The row of badges. Once there's a Sevii Badge, Left and Right swap it for the other region's")
    A("#define OCARD_BADGE_X         %d   // the first one, in screen pixels" % P.BADGE_X0)
    A("#define OCARD_BADGE_Y         %d" % P.BADGE_Y)
    A("#define OCARD_BADGE_PITCH     %d" % P.BADGE_P)
    A("#define OCARD_CAPTION_X       %d   // centre of the caption under it, in window pixels" % (120 - ox))
    A("#define OCARD_CAPTION_Y       %d" % (P.BADGE_Y + 16 - oy))
    A("")
    A("// BG0 full maps (30x20), 0 stars, no badges")
    for name, tm in (("sOrchidCardFront", bg["front"]), ("sOrchidCardLinkFront", bg["link"]),
                     ("sOrchidCardBackMale", bg["back_m"]), ("sOrchidCardBackFemale", bg["back_f"]),
                     ("sOrchidCardStampsFace", bg["stamps"])):
        A("static const u16 %s[20 * 30] = {" % name)
        for r in range(ROWS):
            A("    " + ", ".join("0x%04X" % e for e in tm[r * COLS:(r + 1) * COLS]) + ",")
        A("};")
    A("")
    px, py, pw, ph = bg["pip_rect"]
    A("// header stars: cells (%d,%d) %dx%d, per star count (every map)" % bg["pip_rect"])
    A("#define OCARD_PIP_X %d" % px)
    A("#define OCARD_PIP_Y %d" % py)
    A("#define OCARD_PIP_W %d" % pw)
    A("#define OCARD_PIP_H %d" % ph)
    A("static const u16 sOrchidCardPips[OCARD_NUM_TIERS][OCARD_PIP_H][OCARD_PIP_W] = {")
    for p in bg["pips"]:
        A("    " + arr2(p) + ",")
    A("};")
    A("")
    A("// badge spots: earned patch (cells left, top, w, h + entries, up to 3x3)")
    A("struct OrchidCardPatch { u8 x, y, w, h; u16 map[3][3]; };")
    A("static const struct OrchidCardPatch sOrchidCardSockets[NUM_BADGES] = {")
    for r, ent in bg["sockets"]:
        full = [row + [0] * (3 - len(row)) for row in ent] + [[0, 0, 0]] * (3 - len(ent))
        A("    {%d, %d, %d, %d, %s}," % (r[0], r[1], r[2], r[3], arr2(full)))
    A("};")
    A("// BG3 badge k drawn over spot k (tile numbers in badges.png, palette OCARD_PAL_BADGES)")
    A("static const struct OrchidCardPatch sOrchidCardBadges[NUM_BADGES] = {")
    for r, ent in badges:
        assert r[2] <= 3 and r[3] <= 3
        full = [row + [0] * (3 - len(row)) for row in ent] + [[0, 0, 0]] * (3 - len(ent))
        A("    {%d, %d, %d, %d, %s}," % (r[0], r[1], r[2], r[3], arr2(full)))
    A("};")
    A("// the same for Sevii's, palette OCARD_PAL_SEVII")
    A("static const struct OrchidCardPatch sOrchidCardSeviiBadges[NUM_SEVII_BADGES] = {")
    for r, ent in sevii:
        assert r[2] <= 3 and r[3] <= 3
        full = [row + [0] * (3 - len(row)) for row in ent] + [[0, 0, 0]] * (3 - len(ent))
        A("    {%d, %d, %d, %d, %s}," % (r[0], r[1], r[2], r[3], arr2(full)))
    A("};")
    A("")
    A("// The stamp page (G2, look A): a third face after the back. BG0 is sOrchidCardStampsFace; each stamp is a BG3 patch")
    A("// (palette OCARD_PAL_CARD, transparent round it), faint until its Leader certifies you. Names under them are text.")
    A("#define OCARD_STAMP_BASE      0x%X   // BG3 tile of stamps.png's first" % STAMP_BASE)
    A("#define OCARD_NUM_STAMP_TILES %d" % n_stamp_tiles)
    A("#define OCARD_NUM_STAMPS      %d" % len(stamps))
    A("struct OrchidCardStamp { u8 x, y, w, h; s16 px, py; u16 map[2][6][8]; };   // cells; the stamp's top left in screen px; [faint, earned]")
    A("static const struct OrchidCardStamp sOrchidCardStamps[OCARD_NUM_STAMPS] = {")
    for (r, ents), (key, move, who, shape, x, y) in zip(stamps, stamp_spots()):
        full = []
        for ent in ents:
            rows = [row + [0] * (8 - len(row)) for row in ent] + [[0] * 8] * (6 - len(ent))
            full.append(rows)
        A("    {%d, %d, %d, %d, %d, %d, {%s}},   // %s" % (r[0], r[1], r[2], r[3], x, y, ", ".join(arr2(f) for f in full), key))
    A("};")
    A("// the Leader's name (FONT_SMALL), or ??? until then: centre x and top y, in window pixels")
    A("static const u8 sOrchidCardStampNameX[OCARD_NUM_STAMPS] = {%s};" % ", ".join(str(x + STAMP_W // 2 - ox) for x, y in STAMP_SPOTS))
    A("static const u8 sOrchidCardStampNameY[OCARD_NUM_STAMPS] = {%s};" % ", ".join(str(y + STAMP_H + 1 - oy) for x, y in STAMP_SPOTS))
    A("")
    A("#endif // GUARD_DATA_TRAINER_CARD_ORCHID_H")
    with open(HEADER, "w") as f:
        f.write("\n".join(L) + "\n")


def main():
    os.makedirs(OUT, exist_ok=True)
    bg = export_bg0()
    badges, nb = export_badges()
    sevii, ns = export_badges("badges_sevii.png", nb)
    export_socket()
    pics = pic_positions()
    stamps, nst = export_stamps()
    export_stamp_ink()
    export_stamper()
    export_pal()
    write_header(bg, badges, nb, sevii, ns, pics, stamps, nst)
    print("BG0: %d art tiles (+4 grid = %d); stars rect %s; badges %d + %d tiles; pic offsets %s; stamps %d tiles from 0x%X"
          % (bg["n_art"], bg["n_tiles"], bg["pip_rect"], nb, ns, pics, nst, STAMP_BASE))


if __name__ == "__main__":
    main()
