"""G13 mockup sheets for the owner. Nothing is installed.

    .venv/bin/python -B dev_scripts/g13_unown/mockups.py

  mockups/g13_1_pieces.png    every new piece, V1 beside V2, with the tile it replaces
  mockups/g13_2_chambers.png  Liptoo Chamber asleep, half lit and awake (V1 row, V2 row)
  mockups/g13_3_heart.png     Viapois's way down and the Heart: the ring, then the Key (V1 row, V2 row)
  mockups/g13_4_delta.png     Tanoby Delta sealed and open (existing tiles only)
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art as A        # noqa: E402
import heart as H      # noqa: E402
import maprender as M  # noqa: E402

OUT = os.path.join(HERE, "mockups")
BG = (32, 32, 40)
FG = (236, 236, 236)
DIM = (160, 160, 170)


def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


F, FB, FS = font(22), font(30), font(17)


def scale(im, k):
    return im.resize((im.width * k, im.height * k), Image.NEAREST)


def sprite(path, frame=0, w=16, h=32, pal_path=None):
    im = Image.open(os.path.join(M.ROOT, path))
    pal = im.getpalette()
    if pal_path:
        vals = list(map(int, open(os.path.join(M.ROOT, pal_path)).read().split()[3:51]))
        pal = vals
    src = im.crop((frame * w, 0, frame * w + w, h))
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    sp, op = src.load(), out.load()
    for y in range(h):
        for x in range(w):
            i = sp[x, y]
            if i:
                op[x, y] = tuple(pal[i * 3:i * 3 + 3]) + (255,)
    return out


def unown(letter, frame=0):
    d = {"A": "", "!": "exclamation/", "?": "question/"}.get(letter, letter.lower() + "/")
    return sprite(f"graphics/pokemon/unown/{d}overworld.png", frame, 32, 32, "graphics/pokemon/unown/overworld_normal.pal")


CYNTHIA = lambda f=0: sprite("graphics/object_events/pics/people/cynthia.png", f)
PLAYER = lambda f=0: sprite("graphics/object_events/pics/people/brendan/walking.png", f)
BALL = lambda: sprite("graphics/object_events/pics/misc/ball_poke.png", 0, 16, 32)


def stand(im, spr, cx, cy):
    """feet on cell (cx, cy)"""
    w, h = spr.size
    im.paste(spr, (cx * 16 + 8 - w // 2, cy * 16 + 16 - h), spr)


def label(d, x, y, text, f=None, fill=FG):
    d.text((x, y), text, font=f or F, fill=fill)


def stats(pieces):
    """unique 8x8 tiles (flips merged) across the pieces"""
    seen = set()
    for im in pieces:
        for ty in range(0, im.height, 8):
            for tx in range(0, im.width, 8):
                t = im.crop((tx, ty, tx + 8, ty + 8))
                keys = [t.tobytes(), t.transpose(Image.FLIP_LEFT_RIGHT).tobytes(), t.transpose(Image.FLIP_TOP_BOTTOM).tobytes(),
                        t.transpose(Image.ROTATE_180).tobytes()]
                if not any(k in seen for k in keys):
                    seen.add(keys[0])
    return len(seen)


# ------------------------------------------------------------------ sheet 1: the pieces
def sheet_pieces():
    k = 6
    W = 2300
    im = Image.new("RGB", (W, 2140), BG)
    d = ImageDraw.Draw(im)
    label(d, 30, 20, "G13 · new pieces for Seven Island's Tanoby chambers (mockup, nothing installed)", FB)
    label(d, 30, 62, "Left of each group: the installed tile it replaces. Then V1 (first pass) and V2 (perspective, colour and shading pass). Shown 6x.", FS, DIM)
    y = 110
    # niches
    label(d, 30, y, "1. A niche lights up for each of that chamber's letters you've caught (palette 9 or 11, colours already in it)")
    y += 40
    x = 30
    for ch in ("MONEAN", "WEEPTH", "RIXY"):
        for v, name in ((0, "now"), (1, "V1"), (2, "V2")):
            col = Image.new("RGB", (16, 32))
            col.paste(A.niche_top(v) if v else A._copy(A.NICHE_TOP), (0, 0))
            col.paste(A.niche(ch, v) if v else A._copy(A.NICHE[ch]), (0, 16))
            im.paste(scale(col, k), (x, y + 26))
            label(d, x, y, f"{ch.title()} {name}", FS, DIM)
            x += 16 * k + 22
        x += 30
    y += 32 * k + 60
    # tablets
    label(d, 30, y, "2. When a chamber wakes, a tablet with each of its letters appears in the maze wall (palette 12, like the eye slab)")
    y += 40
    label(d, 30, y, "now: the eye slab and a plain wall face", FS, DIM)
    im.paste(scale(A._copy(A.EYE_SLAB), k), (30, y + 26))
    im.paste(scale(A._copy(0x3D3), k), (30 + 16 * k + 12, y + 26))
    y += 16 * k + 50
    letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!?"
    kk = 4
    for v in (1, 2):
        label(d, 30, y, f"V{v}", F)
        x = 90
        for i, L in enumerate(letters):
            if i == 14:
                x = 90
                y += 16 * kk + 34
            im.paste(scale(A.tablet(L, v), kk), (x, y))
            label(d, x + 24, y + 16 * kk + 2, L, FS, DIM)
            x += 16 * kk + 12
        y += 16 * kk + 50
    # light, doorway, key
    label(d, 30, y, "3. The light in the Heart (3 x 3 cells)          4. Viapois's eye slab, sunk: the way down          5. The Alph Key's Bag icon")
    y += 40
    x = 30
    for v in (1, 2):
        im.paste(scale(A.light(v), 5), (x, y + 26))
        label(d, x, y, f"V{v}", FS, DIM)
        x += 48 * 5 + 24
    x += 30
    for v, name in ((0, "now (eye slab)"), (1, "V1 (the Delta's door)"), (2, "V2 (steps down)")):
        im.paste(scale(A._copy(A.EYE_SLAB) if v == 0 else A.doorway(v), k), (x, y + 26))
        label(d, x, y, name, FS, DIM)
        x += 16 * k + 70
    x += 10
    for v, name in ((0, "A: Key to Room 1's icon"), (1, "B V1: stone key"), (2, "B V2")):
        ic = A.key_icon(v)
        bgc = Image.new("RGB", (24, 24), (248, 248, 248))
        bgc.paste(ic, (0, 0), ic)
        im.paste(scale(bgc, k), (x, y + 26))
        label(d, x, y, name, FS, DIM)
        x += 24 * k + 50
    y += 48 * 5 + 60
    v1 = [A.niche(c, 1) for c in A.ORDER] + [A.niche_top(1)] + [A.tablet(L, 1) for L in letters] + [A.light(1), A.doorway(1)]
    v2 = [A.niche(c, 2) for c in A.ORDER] + [A.niche_top(2)] + [A.tablet(L, 2) for L in letters] + [A.light(2), A.doorway(2)]
    label(d, 30, y, f"Budget, gTileset_TanobyChamber: 263 tiles and 365 metatile ids free. New unique 8x8 tiles: V1 {stats(v1)}, V2 {stats(v2)} "
          f"(before merging tiles shared with the installed art). Palette clashes per 8x8 tile: 0 (each piece keeps its tile's palette).", FS, DIM)
    y += 30
    label(d, 30, y, "New metatiles: 7 niches + 1 cap, 28 tablets, 9 for the light, 1 doorway = 46. The Key icon is a new 24x24 picture and palette (B), or none (A).", FS, DIM)
    im = im.crop((0, 0, W, y + 50))
    im.save(os.path.join(OUT, "g13_1_pieces.png"))


# ------------------------------------------------------------------ sheet 2: a chamber waking
def chamber_state(name, v, lit, tablets):
    """render a chamber: `lit` niches lit (of 6), tablets placed or not"""
    lay, w, h, b = M.layout(f"LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_{name}_CHAMBER")
    im, *_ = M.render(lay["id"])
    niches = [3, 6, 9, 13, 16, 19]
    order = [9, 13, 6, 16, 3, 19]          # from the middle outwards
    for x in order[:lit]:
        im.paste(A.niche_top(v), (x * 16, 0))
        im.paste(A.niche(name, v), (x * 16, 16))
    if tablets:
        for (x, y), L in zip(H.tablet_cells(name), A.LETTERS[name]):
            im.paste(A.tablet(L, v), (x * 16, y * 16))
    return im


def sheet_chambers():
    k = 3
    name = "LIPTOO"
    cw, chh = 23 * 16 * k, 17 * 16 * k
    W = 30 + 3 * (cw + 30)
    im = Image.new("RGB", (W, 120 + 2 * (chh + 80)), BG)
    d = ImageDraw.Draw(im)
    label(d, 30, 20, "G13 · Liptoo Chamber waking (letters C, D, H, O, U). Mockup; the maze is unchanged.", FB)
    label(d, 30, 62, "Asleep: as on dev today.   Three letters caught: four niches lit, from the middle out.   All five: every niche lit, the five tablets appear, Cynthia talks.", FS, DIM)
    for row, v in enumerate((1, 2)):
        y = 110 + row * (chh + 80)
        label(d, 30, y, f"V{v}", F)
        for col, (lit, tab, cap) in enumerate(((0, False, "asleep"), (4, False, "3 of 5 caught"), (6, True, "awake"))):
            c = chamber_state(name, v, lit, tab)
            if col == 2:
                stand(c, CYNTHIA(0), 12, 14)
            stand(c, PLAYER(1), 11, 14)
            im.paste(scale(c, k), (30 + col * (cw + 30), y + 34))
            label(d, 30 + col * (cw + 30) + 60, y, cap, FS, DIM)
    im.save(os.path.join(OUT, "g13_2_chambers.png"))


# ------------------------------------------------------------------ sheet 3: the Heart
def sheet_heart():
    k = 3
    lay, w, h, b = M.layout("LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER")
    vw, vh = 23 * 16 * k, 17 * 16 * k
    hw, hh = H.W * 16 * k, H.H * 16 * k
    W = 30 + vw + 30 + 2 * (hw + 30)
    im = Image.new("RGB", (W, 120 + 2 * (max(vh, hh) + 80)), BG)
    d = ImageDraw.Draw(im)
    label(d, 30, 20, "G13 · Viapois Chamber's way down, and the Heart under it (a new room made from the chambers' own tiles)", FB)
    label(d, 30, 62, "Once all seven chambers are awake, the middle eye slab sinks.   In the Heart a ring of Unown circles the light, then vanishes and leaves the Alph Key.", FS, DIM)
    for row, v in enumerate((1, 2)):
        y = 110 + row * (max(vh, hh) + 80)
        label(d, 30, y, f"V{v}", F)
        c = chamber_state("VIAPOIS", v, 6, True)
        c.paste(A.doorway(v), (11 * 16, 7 * 16))
        stand(c, CYNTHIA(0), 13, 9)
        stand(c, PLAYER(1), 11, 8)
        im.paste(scale(c, k), (30, y + 34))
        label(d, 90, y, "Viapois, all seven awake: the slab has sunk", FS, DIM)
        for col, phase in enumerate(("ring", "key")):
            hm = H.render(v, lit=True)
            if phase == "ring":
                for (x, yy), L in zip(H.RING, "ALPHKEY!"):
                    stand(hm, unown(L), x, yy)
                stand(hm, CYNTHIA(1), H.DOOR[0] + 1, H.DOOR[1] - 1)
                stand(hm, PLAYER(1), H.DOOR[0], H.DOOR[1] - 1)
            else:
                hm = H.render(v, lit=False)
                stand(hm, BALL(), H.LIGHT[0], H.LIGHT[1])
                stand(hm, CYNTHIA(1), H.LIGHT[0] + 1, H.LIGHT[1] + 2)
                stand(hm, PLAYER(1), H.LIGHT[0], H.LIGHT[1] + 2)
            x0 = 30 + vw + 30 + col * (hw + 30)
            im.paste(scale(hm, k), (x0, y + 34))
            label(d, x0 + 40, y, "the ring round the light" if phase == "ring" else "they're gone: the light has dimmed, the Key's on the floor", FS, DIM)
    im.save(os.path.join(OUT, "g13_3_heart.png"))


# ------------------------------------------------------------------ sheet 4: the Delta
def sheet_delta():
    k = 2
    lay, w, h, b = M.layout("LAYOUT_TANOBY_DELTA")
    doors = [(9, 17), (35, 16), (10, 29), (34, 29), (23, 22)]
    W = 30 + 2 * (w * 16 * k + 30)
    im = Image.new("RGB", (W, 120 + h * 16 * k + 40), BG)
    d = ImageDraw.Draw(im)
    label(d, 30, 20, "G13 · Tanoby Delta sealed until the Alph Key (existing tiles only: Seven Island's slab, 0x20C)", FB)
    label(d, 30, 62, "Left: before the Key, a carved slab stands in each of the five doorways. Right: with the Key, as on dev today.", FS, DIM)
    sealed = list(b)
    for x, y in doors:
        sealed[y * w + x] = 0x20C | (1 << 10)
    for col, blocks in enumerate((sealed, b)):
        m, *_ = M.render("LAYOUT_TANOBY_DELTA", blocks=blocks)
        if col == 0:
            stand(m, PLAYER(1), 23, 23)
        im.paste(scale(m, k), (30 + col * (w * 16 * k + 30), 110))
    im.save(os.path.join(OUT, "g13_4_delta.png"))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    sheet_pieces()
    sheet_chambers()
    sheet_heart()
    sheet_delta()
    print("wrote", OUT)
