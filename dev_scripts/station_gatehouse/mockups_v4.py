#!/usr/bin/env python3
"""
Round 4 mockups: a guardhouse for the checkpoint and a wooden lookout kit.

* Guardhouse: 3 x 4 metatiles in the checkpoint's colours (General pal 5, soft Gen 3 outlines),
  an open sentry alcove in the middle column of the bottom row where a guard NPC stands (shown with
  the game's own policeman sprite), a window each side.
* Lookout: raised wooden deck the player can walk on and walk beneath (Fortree-bridge style).
  All wood is General pal 2 (the grass palette's browns), drawn in the TOP layer over whatever
  ground is in the bottom layer, so the same deck tiles sit on grass (pal 2) or rock (pal 3).
  Only the ground under the deck's front edge needs variants: a shaded strip and the post
  footings, one set for grass and one for rock. Light from the top-left; tops lit, south faces
  darker; outlines are dark brown / dark wood, never black.

usage: .venv/bin/python dev_scripts/station_gatehouse/mockups_v4.py
writes dev_scripts/station_gatehouse/mockups/{guardhouse,lookout}.png
"""
import os
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mockups_v2 as m2  # noqa: E402
import mockups_v3 as m3  # noqa: E402
from mockups import Art, PAIR, PALS, ROOT, check, label_font  # noqa: E402
from mockups_v2 import e, c, b, g, G, X, gw_building, gw_window  # noqa: E402

OUT = os.path.join(HERE, "mockups")
SC = m3.SOFT_TAN

# ---- sprites -----------------------------------------------------------------------------

def sprite(path, frame=0):
    im = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people", path))
    pal = im.getpalette()
    px = im.load()
    out = [[None] * 16 for _ in range(32)]
    for y in range(32):
        for x in range(16):
            i = px[frame * 16 + x, y]
            if i:
                out[y][x] = tuple(pal[i * 3:i * 3 + 3])
    return out


GUARD = sprite("policeman.png")
PLAYER = sprite("brendan/walking.png")


def blit(img, spr, x0, y0):
    px = img.load()
    for y, row in enumerate(spr):
        for x, v in enumerate(row):
            if v is not None and 0 <= x0 + x < img.width and 0 <= y0 + y < img.height:
                px[x0 + x, y0 + y] = v


def blit_art(img, a, x0, y0):
    px = img.load()
    for y in range(a.h):
        for x in range(a.w):
            v = a.px[y][x]
            if v is not None:
                px[x0 + x, y0 + y] = v


def ground(cols, rows, ids):
    img = Image.new("RGB", (cols * 16, rows * 16))
    for my in range(rows):
        for mx in range(cols):
            PAIR.render_meta(img, ids(mx, my), mx * 16, my * 16)
    return img


# ============================================================================================
# guardhouse
# ============================================================================================

def guardhouse():
    a = gw_building(3, 4, SC)
    Gd = a.h
    # sentry alcove, middle column: frame, shaded interior, lit floor
    x0, x1, y0 = 17, 30, 31
    for y in range(y0, Gd - 2):
        for x in range(x0, x1 + 1):
            if x in (x0, x1) or y == y0:
                v = SC.out
            elif y == y0 + 1:
                v = SC.hi                          # lintel underside catches the light
            elif x == x0 + 1:
                v = SC.light                       # lit left jamb face
            elif y <= y0 + 4 or x <= x0 + 2:
                v = G                              # shadow under the lintel / behind the jamb
            elif y >= Gd - 7:
                v = b if y < Gd - 3 else c         # floor
            else:
                v = g                              # back wall
            a.put(x, y, v)
    a.rect(x0, Gd - 2, x1, Gd - 2, SC.out)
    for x in (3, 33):
        gw_window(a, x, 35, SC)
    # name board on the eave over the alcove
    a.rect(18, 22, 29, 22, SC.out)
    a.rect(18, 23, 29, 25, e)
    a.rect(18, 26, 29, 26, SC.out)
    a.rect(20, 24, 27, 24, b)
    return a


# ============================================================================================
# lookout
# ============================================================================================

WL, WM, WD, WDD, WO = (255, 197, 148), (222, 148, 115), (164, 98, 90), (106, 90, 90), (65, 57, 49)
GRASS_DARK = {(164, 213, 197): (115, 197, 164), (115, 197, 164): (65, 180, 131),
              (65, 180, 131): (24, 164, 106), (24, 164, 106): (24, 164, 106)}
ROCK_RAMP = [(238, 213, 205), (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90),
             (98, 65, 82), (65, 49, 65)]
ROCK_DARK = {v: ROCK_RAMP[min(i + 1, len(ROCK_RAMP) - 1)] for i, v in enumerate(ROCK_RAMP)}
STONE = [(238, 213, 205), (189, 148, 139), (131, 90, 90), (98, 65, 82)]   # footing, pal 3


def tile():
    return [[None] * 16 for _ in range(16)]


def put(t, x, y, v):
    if 0 <= x < 16 and 0 <= y < 16:
        t[y][x] = v


def planks(t, y0=0, y1=15, phase=0):
    """Boards running north-south (boardwalk): 4 px wide, lit left edge, dark gap on the right,
    end joints staggered between neighbouring boards."""
    for x in range(16):
        k = x % 4
        board = x // 4
        for y in range(y0, y1 + 1):
            v = WL if k == 0 else WD if k == 3 else WM
            joint = (y + phase) % 16 == (2 if board % 2 else 10)
            if joint and k != 3:
                v = WD
            elif (y + phase) % 16 == (3 if board % 2 else 11) and k == 1:
                v = WL
            put(t, x, y, v)


def deck(n=False, s=False, w=False, e_=False, gap=False):
    """One deck metatile. Rails on the given edges; `gap` = opening in the south rail (stairs)."""
    t = tile()
    planks(t)
    if n:                                   # back rail: beam, balusters, shadow on the planks
        for x in range(16):
            put(t, x, 0, WL)
            put(t, x, 1, WM)
            put(t, x, 2, WDD)
            for y in range(3, 7):
                put(t, x, y, WM if x % 4 == 1 else WD if x % 4 == 2 else t[y][x])
            put(t, x, 7, WD)
    if w:
        for y in range(16):
            put(t, 0, y, WDD)
            put(t, 1, y, WL)
            put(t, 2, y, WM)
            put(t, 3, y, WD)
            put(t, 4, y, WD if y % 4 != 0 else t[y][4])
    if e_:
        for y in range(16):
            put(t, 12, y, WL)
            put(t, 13, y, WM)
            put(t, 14, y, WD)
            put(t, 15, y, WDD)
    if s and not gap:                       # front rail: beam at row 8, balusters, bottom rail
        for x in range(16):
            put(t, x, 8, WL)
            put(t, x, 9, WM)
            put(t, x, 10, WDD)
            for y in range(11, 15):
                if x % 4 == 1:
                    put(t, x, y, WM)
                elif x % 4 == 2:
                    put(t, x, y, WDD)
            put(t, x, 15, WD)
    if s and gap:                           # rail ends either side of the stair opening
        for x in (0, 1, 14, 15):
            for y in range(8, 16):
                put(t, x, y, WM if x in (0, 14) else WDD)
            put(t, x, 8, WL)
    # corner caps
    caps = []
    if n and w:
        caps.append((0, 0))
    if n and e_:
        caps.append((11, 0))
    if s and w:
        caps.append((0, 7))
    if s and e_:
        caps.append((11, 7))
    for cx, cy in caps:
        for y in range(cy, cy + 4):
            for x in range(cx, cx + 5):
                v = WL if y == cy else WM if x < cx + 3 else WD
                if x in (cx, cx + 4) or y == cy + 3:
                    v = WDD
                put(t, x, y, v)
    return t


def front(post_l=False, post_r=False, post_m=False, stair=False, brace=None):
    """The row under the deck's south edge: deck thickness + beam, posts down to the ground,
    optional diagonal brace, or a flight of stairs."""
    t = tile()
    for x in range(16):                     # deck edge (plank ends) and beam
        put(t, x, 0, WM)
        put(t, x, 1, WD)
        put(t, x, 2, WDD)
        put(t, x, 3, WO)
    if stair:
        for y in range(4, 16):
            k = (y - 4) % 4
            for x in range(2, 14):
                put(t, x, y, WL if k == 0 else WM if k == 1 else WD if k == 2 else WDD)
        for y in range(0, 16):
            for x, v in ((0, WDD), (1, WD), (14, WD), (15, WDD)):
                put(t, x, y, v)
        return t

    def post(px):
        for y in range(4, 15):
            put(t, px, y, WL)
            put(t, px + 1, y, WM)
            put(t, px + 2, y, WD)
            put(t, px + 3, y, WDD)
        for x in range(px, px + 4):
            put(t, x, 15, WO)                 # foot in contact with the ground
    if post_l:
        post(0)
    if post_r:
        post(12)
    if post_m:
        post(6)
    if brace == "L":                          # brace from the left post up to the beam
        for i in range(8):
            put(t, 4 + i, 11 - i, WD)
            put(t, 4 + i, 12 - i, WDD)
    if brace == "R":
        for i in range(8):
            put(t, 11 - i, 11 - i, WD)
            put(t, 11 - i, 12 - i, WDD)
    return t


def shade_strip(img, mx, my, dark, rows=range(4, 10), foot_cols=(), stone=False):
    """Bottom-layer variant: ground under the front edge darkened (rows 4..9), and footings."""
    px = img.load()
    for y in rows:
        for x in range(16):
            v = px[mx * 16 + x, my * 16 + y]
            px[mx * 16 + x, my * 16 + y] = dark.get(v, v)
    for fx in foot_cols:
        if stone:                              # stone pad under the post (rock variant)
            for x in range(fx - 1, fx + 5):
                for y in range(12, 16):
                    v = STONE[0] if y == 12 else STONE[1] if y < 14 else STONE[2] if y == 14 else STONE[3]
                    if x in (fx - 1, fx + 4) and y > 12:
                        v = STONE[3]
                    px[mx * 16 + x, my * 16 + y] = v
        else:                                  # a darker patch of grass round the foot
            for x in range(fx - 1, fx + 5):
                for y in range(14, 16):
                    v = px[mx * 16 + x, my * 16 + y]
                    px[mx * 16 + x, my * 16 + y] = dark.get(dark.get(v, v), v)


def lookout_layout(cols, rows, stair_col):
    """deck metatiles [row][col] + front row, for a cols x rows deck."""
    D = []
    for r in range(rows):
        row = []
        for cc in range(cols):
            row.append(deck(n=r == 0, s=r == rows - 1, w=cc == 0, e_=cc == cols - 1,
                            gap=(r == rows - 1 and cc == stair_col)))
        D.append(row)
    F = []
    for cc in range(cols):
        if cc == stair_col:
            F.append(("stair", front(stair=True)))
        elif cc == 0:
            F.append(("postL", front(post_l=True, brace="L")))
        elif cc == cols - 1:
            F.append(("postR", front(post_r=True, brace="R")))
        elif cc % 2 == 0:
            F.append(("postM", front(post_m=True)))
        else:
            F.append(("plain", front()))
    return D, F


FOOT = {"postL": (0,), "postR": (12,), "postM": (6,), "plain": (), "stair": ()}


def lookout_scene(ground_id, dark, stone, title):
    cols_s, rows_s = 11, 9
    gx, gy, dw, dh, stair = 2, 2, 7, 3, 4

    def gid(mx, my):
        if ground_id == 1:
            return 1
        inside = 1 <= mx <= cols_s - 2 and 1 <= my <= rows_s - 2
        return ground_id if inside else 1
    img = ground(cols_s, rows_s, gid)
    D, F = lookout_layout(dw, dh, stair)
    for cc, (kind, t) in enumerate(F):
        shade_strip(img, gx + cc, gy + dh, dark, foot_cols=FOOT[kind], stone=stone)
    # a player walking beneath: in the front row between posts, drawn BEFORE the top layer
    blit(img, PLAYER, (gx + 1) * 16, (gy + dh - 1) * 16)
    px = img.load()
    for r in range(dh):
        for cc in range(dw):
            for y in range(16):
                for x in range(16):
                    v = D[r][cc][y][x]
                    if v is not None:
                        px[(gx + cc) * 16 + x, (gy + r) * 16 + y] = v
    for cc, (kind, t) in enumerate(F):
        for y in range(16):
            for x in range(16):
                v = t[y][x]
                if v is not None:
                    px[(gx + cc) * 16 + x, (gy + dh) * 16 + y] = v
    # a player standing on the deck (elevated: drawn above the top layer)
    blit(img, PLAYER, (gx + 5) * 16, (gy + 0) * 16)
    tiles = [D[r][cc] for r in range(dh) for cc in range(dw)] + [t for _, t in F]
    return img, tiles


def count_tiles(tiles):
    uniq = set()
    for t in tiles:
        for ty in (0, 8):
            for tx in (0, 8):
                q = tuple(tuple(t[ty + y][tx:tx + 8]) for y in range(8))
                if all(v is None for row in q for v in row):
                    continue
                flips = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
                uniq.add(min(flips, key=str))
    return len(uniq)


def pal_ok(tiles, p):
    allowed = set(PALS[p][1:])
    bad = 0
    for t in tiles:
        for row in t:
            for v in row:
                if v is not None and v not in allowed:
                    bad += 1
    return bad


# ============================================================================================
# sheets
# ============================================================================================

def caption_sheet(title, cells, ncol):
    f1, f2, f3 = label_font(30), label_font(22), label_font(18)
    pad = 28
    colw = max(cc[1].width for cc in cells)
    rowh = max(cc[1].height for cc in cells) + 26 * 6 + 30
    nrow = (len(cells) + ncol - 1) // ncol
    Sh = Image.new("RGB", (pad + ncol * (colw + pad), 80 + nrow * rowh), (244, 242, 236))
    d = ImageDraw.Draw(Sh)
    d.text((pad, 22), title, font=f1, fill=(30, 30, 40))
    for i, (name, img, lines) in enumerate(cells):
        x = pad + (i % ncol) * (colw + pad)
        y = 80 + (i // ncol) * rowh
        d.text((x, y), name, font=f2, fill=(30, 30, 40))
        Sh.paste(img, (x, y + 34))
        ty = y + 40 + img.height
        for ln in lines:
            d.text((x, ty), ln, font=f3, fill=(70, 70, 80))
            ty += 26
    return Sh


def main():
    os.makedirs(OUT, exist_ok=True)
    S = 3
    # --- guardhouse: alone, and beside the checkpoint
    gh = guardhouse()
    bad, used, uniq = check(gh, [5, 3])
    print("guardhouse tiles", uniq, "pals", used, "clashes", len(bad))
    img = ground(7, 8, lambda x, y: 1)
    blit_art(img, gh, 32, 32)
    blit(img, GUARD, 32 + 16, 32 + 32)
    cell1 = ("Guardhouse 3 x 4", img.resize((img.width * S, img.height * S), Image.NEAREST),
             ["sentry alcove in the middle of the bottom row:",
              "the guard NPC stands on that tile (policeman sprite shown)",
              "General pal 5 only, soft outlines like the checkpoint",
              "unique 8x8 tiles: %d   metatiles: 12   clashes: %d" % (uniq, len(bad))])
    cp = m3.checkpoint("NS", SC)
    img2 = ground(17, 11, lambda x, y: 289 if x == 6 else 1)
    blit_art(img2, cp, 32, 16)
    blit_art(img2, gh, 32 + 144 + 32, 16 + 16 + 96 - 64)
    blit(img2, GUARD, 32 + 144 + 32 + 16, 16 + 16 + 96 - 64 + 32)
    cell2 = ("Beside the checkpoint", img2.resize((img2.width * S, img2.height * S), Image.NEAREST),
             ["same palette and outline weights as G3", "fronts line up on the same row"])
    caption_sheet("Guardhouse  -  gTileset_General", [cell1, cell2], 2).save(os.path.join(OUT, "guardhouse.png"))

    # --- lookout on grass and on rock
    gimg, tiles = lookout_scene(1, GRASS_DARK, False, "grass")
    rimg, _ = lookout_scene(113, ROCK_DARK, True, "rock")
    wood = count_tiles(tiles)
    print("lookout wood tiles", wood, "off-palette px", pal_ok(tiles, 2))
    kit = Image.new("RGB", (9 * 20 + 4, 2 * 20 + 4), (244, 242, 236))
    pieces = [deck(n=1, w=1), deck(n=1), deck(n=1, e_=1), deck(w=1), deck(), deck(e_=1),
              deck(s=1, w=1), deck(s=1), deck(s=1, e_=1),
              front(post_l=1, brace="L"), front(), front(post_m=1), front(stair=1),
              front(post_r=1, brace="R"), deck(s=1, gap=1)]
    kit = Image.new("RGB", (len(pieces) * 18 + 2, 18), (244, 242, 236))
    for i, t in enumerate(pieces):
        tmp = Image.new("RGB", (16, 16))
        PAIR.render_meta(tmp, 1, 0, 0)
        blit(tmp, t, 0, 0)
        kit.paste(tmp, (2 + i * 18, 1))
    cells = [("On grass", gimg.resize((gimg.width * S, gimg.height * S), Image.NEAREST),
              ["7 x 3 deck + front row, stairs in column 5",
               "player on the deck (elevated) and one walking beneath",
               "ground under the front edge: shaded grass variant (pal 2)"]),
             ("On rock", rimg.resize((rimg.width * S, rimg.height * S), Image.NEAREST),
              ["same deck tiles over General rock (metatile 113, pal 3)",
               "shaded rock variant + stone footings (pal 3, bottom layer)",
               "wood is top layer, pal 2, so one set serves both"]),
             ("Kit (deck 3x3 set, front row pieces, stair gap)",
              kit.resize((kit.width * S, kit.height * S), Image.NEAREST),
              ["wood: General pal 2 browns, %d unique 8x8 tiles" % wood,
               "+ ground variants: grass shade 2, rock shade 2, footings ~4",
               "lit tops, darker south faces, dark-wood outlines (no black)"])]
    caption_sheet("Wooden lookout  -  walk on it, walk beneath it", cells, 2).save(os.path.join(OUT, "lookout.png"))


if __name__ == "__main__":
    main()
