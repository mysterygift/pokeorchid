"""U1j: the last-used-Ball (R) box in the BW2 battle look, V2 gold tab (picked 2026-12-26).

Writes graphics/battle_interface/last_used_ball_r_cycle.png (32x64, the sprite the game places at
LAST_BALL_WIN_X / LAST_USED_WIN_Y) and the box's colours into ability_pop_up.pal, indices 8-15
(the ability / item pop-up uses only 0-7; 7 is the shared white).

Index roles are the ones battle_interface.c's ArrowsChangeColorLastBallCycle expects:
  8 arrow outline, 9 arrow fill  (set at run time: from 10 / 11 while R is held, from 13 when not)
                                 9 is also the pop-ups' ability / item name colour, so it is stored as ink
  10 gold dark, 11 gold          (the R tab; also the arrows' shown colours)
  12 navy dark, 13 navy (fill)   14 navy light (top rim)   15 ink (outline, R letter)

usage: export_lastball_bw2.py [--check OUTDIR]   (without --check it writes the game files)
"""
import os
import sys
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PNG = os.path.join(ROOT, "graphics/battle_interface/last_used_ball_r_cycle.png")
PAL = os.path.join(ROOT, "graphics/battle_interface/ability_pop_up.pal")

INK = (40, 40, 64)
NAVY, NAVY_DARK, NAVY_LIGHT = (40, 48, 88), (24, 32, 56), (80, 96, 144)
GOLD_DARK, GOLD = (216, 128, 32), (248, 208, 88)
BOX_ROLES = {8: NAVY, 9: INK, 10: GOLD_DARK, 11: GOLD, 12: NAVY_DARK, 13: NAVY, 14: NAVY_LIGHT, 15: INK}

X0, X1, Y0, Y1 = 1, 22, 16, 51      # the box, as the old art: the code centres the Ball on it
CUT = 2                              # 45-degree corner cuts, as the hint tabs
TAB_ROWS = 12                        # gold tab: rows Y0+1 .. Y0+11, last row gold dark
KEY_W, KEY_H = 10, 7                 # white key disc, notched corners, as the hint tabs' key
R_GLYPH = ("###.", "#..#", "###.", "#.#.", "#..#")


def inside(x, y):
    if not (X0 <= x <= X1 and Y0 <= y <= Y1):
        return False
    return min(x - X0, X1 - x) + min(y - Y0, Y1 - y) >= CUT


def draw():
    g = [[0] * 32 for _ in range(64)]
    for y in range(64):
        for x in range(32):
            if not inside(x, y):
                continue
            if not all(inside(x + a, y + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                g[y][x] = 15
            elif not inside(x, y + 2):
                g[y][x] = 12
            elif y < Y0 + TAB_ROWS:
                g[y][x] = 11 if y < Y0 + TAB_ROWS - 1 else 10
            else:
                g[y][x] = 13
    kx = X0 + (X1 - X0 + 1 - KEY_W) // 2
    ky = Y0 + 1 + (TAB_ROWS - 2 - KEY_H) // 2 + 1
    for y in range(ky, ky + KEY_H):
        for x in range(kx, kx + KEY_W):
            if x in (kx, kx + KEY_W - 1) and y in (ky, ky + KEY_H - 1):
                continue
            g[y][x] = 7
    for r, row in enumerate(R_GLYPH):
        for c, ch in enumerate(row):
            if ch == "#":
                g[ky + 1 + r][kx + 3 + c] = 15
    for ax, left in ((5, True), (17, False)):          # cycle arrows, by the Ball's foot
        pts = ((0, 1), (1, 0), (1, 1), (1, 2)) if left else ((1, 1), (0, 0), (0, 1), (0, 2))
        for px, py in pts:
            g[Y1 - 5 + py][ax + px] = 9
        tx = ax - 1 if left else ax + 2
        g[Y1 - 4][tx] = 8
    return g, (kx, ky)


def check(g, key):
    """Spacing: the key disc and the arrows never touch the outline or each other; the key is centred."""
    kx, ky = key
    ok = True
    def rim_near(x, y):
        return any(0 <= x + a < 32 and 0 <= y + b < 64 and g[y + b][x + a] == 15
                   and not (kx <= x + a < kx + KEY_W and ky <= y + b < ky + KEY_H)
                   for a in (-1, 0, 1) for b in (-1, 0, 1))
    for y in range(64):
        for x in range(32):
            if g[y][x] in (7, 8, 9) and rim_near(x, y):
                print("  touches the outline at", (x, y)); ok = False
    lgap, rgap = kx - (X0 + 1), (X1 - 1) - (kx + KEY_W - 1)
    tgap, bgap = ky - (Y0 + 1), (Y0 + TAB_ROWS - 2) - (ky + KEY_H - 1)
    print("  key gaps left/right %d/%d, top/bottom in the tab %d/%d" % (lgap, rgap, tgap, bgap))
    ok &= lgap == rgap and abs(tgap - bgap) <= 1 and min(lgap, tgap, bgap) >= 1
    print("check:", "PASS" if ok else "FAIL")
    return ok


def palette():
    lines = open(PAL, newline="").read().split("\r\n")    # the .pal is CRLF
    cols = [tuple(map(int, l.split())) for l in lines[3:19]]
    for i, c in BOX_ROLES.items():
        cols[i] = c
    return cols, lines


def write_png(g, cols, path):
    im = Image.new("P", (32, 64), 0)
    flat = []
    for c in cols:
        flat += list(c)
    im.putpalette(flat)
    im.putdata([v for row in g for v in row])
    im.save(path, transparency=0)


def main():
    g, key = draw()
    ok = check(g, key)
    cols, lines = palette()
    if "--check" in sys.argv:
        out = sys.argv[sys.argv.index("--check") + 1]
        os.makedirs(out, exist_ok=True)
        write_png(g, cols, os.path.join(out, "last_used_ball_r_cycle.png"))
        print("wrote the preview to", out)
        return 0 if ok else 1
    if not ok:
        return 1
    write_png(g, cols, PNG)
    lines[3:19] = ["%d %d %d" % c for c in cols]
    open(PAL, "w", newline="").write("\r\n".join(lines))
    print("wrote", os.path.relpath(PNG, ROOT), "and", os.path.relpath(PAL, ROOT))
    return 0


if __name__ == "__main__":
    sys.exit(main())
