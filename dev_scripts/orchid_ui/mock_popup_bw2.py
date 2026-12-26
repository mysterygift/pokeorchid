"""Mockups: the battle ability / held-item pop-up in the BW2 look (U1k), two versions.

P1 Navy tab: one navy plate with a pointed inner end, the Pokémon's name on top in white, the
           ability / item on the second line in gold.
P2 Two-tier: as the V3 healthboxes, a white upper tier with the name in its gender colours and a
           navy lower tier with the ability / item in white, one pointed end over both.

Both slide in from their own screen edge as now (the player's from the left, the foe's from the
right), sit where the pop-up sits now, and fit the pop-up's 2 x 64x32 sprites.
usage: mock_popup_bw2.py OUTDIR [screenshot with today's pop-up] [clean screenshot for the mockups]
"""
import os
import sys
from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B

LINE = 13                     # one text tier (the 2 x 64x32 sprites leave room for 2 x 13 + 3 = 29 rows)
POINT = 6                     # the pointed end
PAD = 5                       # text from the plate's straight end / point
H = 2 * LINE + 3              # outline, two tiers, divider


def rows_of(s, fg, sh):
    """Top and bottom rows a string draws (shadow included), from origin y 0."""
    tmp = B.L()
    with B.grab() as pts:
        B.text(tmp, 0, 0, s, fg, sh)
    ys = [q[1] for q in pts]
    return min(ys), max(ys)


def line_y(top, bot, s, fg, sh):
    """Origin y that centres the string's drawn rows (an apostrophe sits above the caps) in top..bot."""
    return B.centre_y(top, bot, *rows_of(s, fg, sh))


TEXT_BOX = (2, 12)            # rows both lines draw from their origin: an apostrophe (Blaziken's, King's Rock)
                              # to the descenders' shadow; one box for every string, so the y never moves
TIER1 = (1, LINE)             # name tier rows inside the plate
TIER2 = (LINE + 2, H - 2)     # ability / item tier rows (row LINE + 1 is face between them)
NAME_Y = B.centre_y(TIER1[0], TIER1[1], *TEXT_BOX)
WHAT_Y = B.centre_y(TIER2[0], TIER2[1], *TEXT_BOX)
STR_W = 80                    # as the game's ABILITY_POP_UP_STR_WIDTH: wider strings take the narrow font
SPRITE_X = {"player": 24 - 32, "foe": 176 - 32}   # screen x of the first 64x32 sprite's left edge (doubles alike)


def inset(y):
    """How far the pointed end's row y sits in from the tip (poly_mask's '>' / '<')."""
    h = H - 1
    return int(round(POINT * abs(2 * y - h) / h))


def plate_span(side, w):
    """Screen columns of the plate: the player's runs from the left screen edge to its point, the foe's from
    its point to the right screen edge (the art carries on off-screen, so the open end has no outline)."""
    return (0, w - 1) if side == "player" else (B.W - w, B.W - 1)


def plate(lay, side, y0, lines, style, who):
    """side 'player': open left edge at x 0, point to the right; 'foe': open right edge, point left."""
    name, what, gender = lines
    tw = max(B.twidth(name), B.twidth(what))
    w = PAD + tw + PAD + POINT
    x0, x1 = plate_span(side, w)
    if side == "player":
        m = B.poly_mask(x0, x1, y0, y0 + H - 1, right=POINT, right_dir=">")
        open_edges, tx = "l", x0 + PAD
    else:
        m = B.poly_mask(x0, x1, y0, y0 + H - 1, left=POINT, left_dir="<")
        open_edges, tx = "r", x0 + POINT + PAD
    t1 = (y0 + TIER1[0], y0 + TIER1[1])
    t2 = (y0 + TIER2[0], y0 + TIER2[1])
    if style == "P1":
        B.fill(lay, m, B.NAVY, B.INK, B.NAVY_LIGHT, B.NAVY_DARK, open_edges=open_edges)
        c1, s1 = B.WHITE, B.INK
        c2, s2 = B.GOLD, B.INK
    else:
        top = {p for p in m if p[1] <= y0 + LINE}
        B.fill(lay, m, B.NAVY, B.INK, B.NAVY_LIGHT, B.NAVY_DARK, open_edges=open_edges)
        edge = B.edge_of(m, open_edges)
        for (x, y) in top - edge:
            lay.set(x, y, B.SHADE if y == y0 + LINE else B.WHITE)
        for (x, y) in m - edge:
            if y == y0 + LINE + 1:
                lay.set(x, y, B.INK)          # divider
        c1, s1 = B.NAME_LIGHT_BG[gender]
        c2, s2 = B.WHITE, B.INK
    with B.grab() as p1:
        B.text(lay, tx, y0 + NAME_Y, name, c1, s1)
    with B.grab() as p2:
        B.text(lay, tx, y0 + WHAT_Y, what, c2, s2)
    B.chk(who + ": name", {p for p in m if p[1] <= t1[1] + 1}, p1, open_edges=open_edges, box=(t1[0] + 1, t1[1] - 1))
    B.chk(who + ": ability / item", {p for p in m if p[1] >= t2[0] - 1}, p2, open_edges=open_edges,
          box=(t2[0] + 1, t2[1] - 1))
    B.apart(who, p1, p2)
    return m


def scene(shot, style, side, lines):
    base = Image.open(shot).convert("RGBA").resize((240, 160), Image.NEAREST)
    lay = B.L()
    y0 = 81 if side == "player" else 41      # where the pop-up sits now (sprite centre y - 16)
    plate(lay, side, y0, lines, style, "%s %s" % (style, side))
    base.alpha_composite(lay.im)
    return base.convert("RGB")


def main():
    out = sys.argv[1]
    shot = sys.argv[2] if len(sys.argv) > 2 else None
    clean = sys.argv[3] if len(sys.argv) > 3 else shot
    os.makedirs(out, exist_ok=True)
    item = ("Blaziken's", "Pecha Berry", "M")
    ability = ("Blaziken", "Speed Boost", "F")
    tiles, labels = [], []
    if shot and os.path.exists(shot):
        tiles.append(Image.open(shot).convert("RGB").resize((240, 160), Image.NEAREST)); labels.append("Now")
    for st in ("P1", "P2"):
        tiles.append(scene(clean, st, "player", item)); labels.append(st + ": your Berry")
        tiles.append(scene(clean, st, "foe", ability)); labels.append(st + ": foe's Ability")
    sheet = Image.new("RGB", (3 * 488, 2 * 344), (20, 20, 28))
    d = ImageDraw.Draw(sheet)
    order = [0, 1, 3, 0, 2, 4] if len(tiles) == 5 else list(range(len(tiles)))
    for k, i in enumerate(order):
        if k == 3:
            continue
        x, y = (k % 3) * 488, (k // 3) * 344
        sheet.paste(tiles[i].resize((480, 320), Image.NEAREST), (x, y + 20))
        d.text((x + 4, y + 4), labels[i], fill=(255, 255, 255))
    sheet.save(os.path.join(out, "popup_mock.png"))
    bad = [c for c in B.CHECKS if not c["ok"]]
    print("spacing checks:", len(B.CHECKS), "failing:", len(bad))
    for c in bad:
        print("  ", c)


if __name__ == "__main__":
    main()
