"""
U1b mockups: the battle message box in the BW2 strip language (look V3 Two-tier, menu A).

The owner (2026-12-26) wants the battle text boxes brought in line with the new healthboxes. Three looks,
each drawn as a plain message, the action prompt with menu A, the YES/NO dock and the level-up window:

  T1 Plain     the white box the approved frames already use: ink outline on the navy tray, ink text.
  T2 Two-tier  the healthbox's own build: a white tier for the text over a navy rail that holds the
               gold "more text" arrow; the right end is cut like the strips' chamfer.
  T3 Navy      BW2's dark box: navy face, white text, a gold arrow; no white at all.

Every text block is checked by mock_battle_bw2's chk / apart (ui-spacing-rule): nothing touches its
container's outline, and lines are centred vertically.

usage: mock_msgbox_bw2.py OUTDIR
"""
import json
import os
import sys

import mock_battle_bw2 as M
from mock_battle_bw2 import (INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK, H, W,
                             TRAY_IN, ACT_ROWS, FONT_BOX, L, poly_mask, fill, text, twidth, grab, chk, apart,
                             centre_y, caps_y, edge_of, up)

LOOK = "T1"
BUILD = False                    # True: T2 in the in-game geometry (T2_BUILD)
PITCH = 16                       # normal font line pitch


ARROWS = {4: ("xxxxxxx", ".xxxxx.", "..xxx..", "...x..."), 3: ("xxxxx", ".xxx.", "..x.."), 2: ("xxxxx", ".xxx.")}


def arrow(lay, x, y, col, dark, h=4):
    """Gen 3's 'more text' arrow, pointing down (light face, dark underside and right edge)."""
    rows = ARROWS[h]
    for j, r in enumerate(rows):
        last = r.rindex("x")
        for i, ch in enumerate(r):
            if ch == "x":
                lay.set(x + i, y + j, dark if j == len(rows) - 1 or i == last else col)


ARROW_W, ARROW_H = 7, 4

# T2 as built (U1b): the battle text window is 4 tiles at rows 15-18 (y 120-151) and is cleared to
# solid white, so the white tier must cover those rows and two lines start at the window top.
# Box 117..158 (2 tray rows above, 1 below), white tier to the seam, a navy rail under it.
T2_BUILD = dict(top=117, seam=152, pitch=13, arrow_h=3)


def text_block(lay, x, it, ib, lines, fg, sh, pitch=None, y=None):
    """Lines in the normal font centred as a group in rows it..ib (or from cell top y); returns
    (points, (top, bottom), y)."""
    t, b, d = FONT_BOX[("normal", False)]
    n = max(1, len(lines))
    pitch = pitch or PITCH
    if y is None:
        y = centre_y(it, ib, t, (n - 1) * pitch + d)
    with grab() as pts:
        for i, line in enumerate(lines):
            text(lay, x, y + i * pitch, line, fg, sh, font="normal")
    return pts, (y + t, y + (n - 1) * pitch + d), y


def msg_box(lay, x0, x1, y0, y1, lines, who="message", more=False):
    """Replaces mock_battle_bw2.msg_box for the look in LOOK."""
    if LOOK == "T1":
        m = poly_mask(x0, x1, y0, y1)
        fill(lay, m, WHITE, INK, WHITE, PANEL)
        pts, rows, ty = text_block(lay, x0 + 8, y0 + 1, y1 - 1, lines, INK, SHADE)
        chk("T1 %s text" % who, m, pts, rows)
        if more:
            ay = ty + (len(lines) - 1) * PITCH + 6
            with grab() as pa:
                arrow(lay, x1 - 8 - ARROW_W + 1, ay, NAVY, NAVY_DARK)
            chk("T1 %s arrow" % who, m, pa, centre=False)
            apart("T1 %s text / arrow" % who, pts, pa)
        return m
    if LOOK == "T2":
        g = T2_BUILD if BUILD else None
        if g:
            y0 = g["top"]
        rail_h = 9                                   # navy rail rows (incl. its outline)
        whole = poly_mask(x0, x1, y0, y1, right=6, right_dir="/")
        seam = g["seam"] if g else y1 - rail_h + 1
        upper = {p for p in whole if p[1] <= seam}
        lower = {p for p in whole if p[1] >= seam}
        fill(lay, upper, WHITE, INK, WHITE, PANEL)
        fill(lay, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        for (x, y) in whole:
            if y == seam:
                lay.set(x, y, INK)
        if lines:
            pts, rows, _ = text_block(lay, x0 + 8, y0 + 1, seam - 1, lines, INK, SHADE,
                                      pitch=g["pitch"] if g else None, y=120 if g else None)
            chk("T2 %s text" % who, upper, pts, rows)
        if more:
            ah = g["arrow_h"] if g else ARROW_H
            aw = len(ARROWS[ah][0])
            inner = lower - edge_of(lower)
            xs = [x for (x, y) in inner]
            ay = centre_y(seam + 1, y1 - 1, 0, ah - 1)
            with grab() as pa:
                arrow(lay, max(xs) - 6 - aw + 1, ay, GOLD, GOLD_DARK, ah)
            chk("T2 %s arrow in rail" % who, lower, pa)
        return whole
    # T3 navy
    m = poly_mask(x0, x1, y0, y1)
    fill(lay, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    pts, rows, ty = text_block(lay, x0 + 8, y0 + 1, y1 - 1, lines, WHITE, NAVY_DARK)
    chk("T3 %s text" % who, m, pts, rows)
    if more:
        ay = ty + (len(lines) - 1) * PITCH + 6
        with grab() as pa:
            arrow(lay, x1 - 8 - ARROW_W + 1, ay, GOLD, GOLD_DARK)
        chk("T3 %s arrow" % who, m, pa, centre=False)
        apart("T3 %s text / arrow" % who, pts, pa)
    return m


M.msg_box = msg_box              # action_A and yesno_frame look it up at call time


STATS = [("MAX. HP", 3), ("ATTACK", 2), ("DEFENSE", 1), ("SP. ATK", 3), ("SP. DEF", 2), ("SPEED", 3)]
LV_ROW = 12


def levelup_window(lay):
    """The stat gains, 3 rows x 2 columns, over the scene's right side and clear of both healthboxes
    (opponent's ends at row 37, player's starts at row 81)."""
    x0, x1, y0 = 100, 237, 39
    y1 = y0 + 1 + 1 + 3 * LV_ROW + 1    # rows 39..78: 1 px clear of both boxes
    if LOOK == "T2":
        m = poly_mask(x0, x1, y0, y1, left=6, left_dir="\\")
        fill(lay, m, WHITE, INK, WHITE, PANEL)
        fg, sh, lab = INK, SHADE, NAVY
    elif LOOK == "T3":
        m = poly_mask(x0, x1, y0, y1)
        fill(lay, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        fg, sh, lab = WHITE, NAVY_DARK, GOLD
    else:
        m = poly_mask(x0, x1, y0, y1)
        fill(lay, m, WHITE, INK, WHITE, PANEL)
        fg, sh, lab = INK, SHADE, NAVY
    inner = m - edge_of(m)
    ix0 = min(x for (x, y) in inner if y == y0 + 2 + LV_ROW)
    col_w = (x1 - 1 - ix0) // 2
    every = []
    for i, (name, v) in enumerate(STATS):
        c, r = i // 3, i % 3
        top = y0 + 2 + r * LV_ROW
        cx0 = ix0 + c * col_w
        yl = caps_y(top, top + LV_ROW - 1, "small")
        with grab() as pl:
            text(lay, cx0 + 6, yl, name, lab, None, font="small")
        s_ = "+%d" % v
        yv = M.digits_y(top, top + LV_ROW - 1, "small")
        with grab() as pv:
            text(lay, cx0 + col_w - 6 - twidth(s_, "small"), yv, s_, fg, sh, font="small")
        chk("%s level-up %s label" % (LOOK, name), m, pl, (top, top + LV_ROW - 1), centre=False)
        chk("%s level-up %s value" % (LOOK, name), m, pv, (top, top + LV_ROW - 1), centre=False)
        apart("%s level-up %s" % (LOOK, name), pl, pv)
        every += [pl, pv]
    apart("%s level-up cells" % LOOK, *every)
    col = [y for (x, y) in inner if x == x1 - 20]
    chk("%s level-up rows centred" % LOOK, m, set().union(*every), (y0 + 2, y0 + 1 + 3 * LV_ROW))
    assert y1 <= 79, y1
    return m


def scene(mode, msg=None, more=False, cursor=0):
    """A V3 / S1 / menu A frame with this look's boxes."""
    if mode == "yesno":
        return M.yesno_frame("V3", cursor)
    if mode == "msg_more":
        out = M.frame("V3", "S1", mode="none")
        ui = L()
        M.tray(ui)
        msg_box(ui, 2, 237, TRAY_IN + 1, H - 2, list(msg), "battle message", more=True)
        out.paste(ui.im, (0, 0), ui.im)
        return out
    if mode == "levelup":
        out = M.frame("V3", "S1", mode="none")
        ui = L()
        M.tray(ui)
        msg_box(ui, 2, 237, TRAY_IN + 1, H - 2, ["Grovyle grew to", "Lv. 19!"], "level-up message", more=True)
        levelup_window(ui)
        out.paste(ui.im, (0, 0), ui.im)
        return out
    return M.frame("V3", "S1", mode=mode, menu="A", cursor=cursor, msg=msg or ("What will", "Grovyle do?"))


def main(out):
    global LOOK
    os.makedirs(out, exist_ok=True)
    for LOOK in ("T1", "T2", "T3"):
        up(scene("msg_more", ("The wild Zigzagoon", "used Tackle!"))).save(os.path.join(out, "msg_%s.png" % LOOK))
        up(scene("action")).save(os.path.join(out, "action_%s.png" % LOOK))
        up(scene("yesno")).save(os.path.join(out, "yesno_%s.png" % LOOK))
        up(scene("levelup")).save(os.path.join(out, "levelup_%s.png" % LOOK))
    fails = {c["name"]: c for c in M.CHECKS if not c["ok"]}
    json.dump(dict(checks=len(M.CHECKS), failures=list(fails.values())), open(os.path.join(out, "notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(M.CHECKS), "failing:", len(fails))
    for f in fails.values():
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1])
