"""
Round 4 follow-up: the PC boxes and the Pokédex in the owner's picks (2026-12-26):
look V3 Two-tier, status S1 pill, command menu A (BW2 row). Same parts as the summary and party:
navy dais, two-tier name block, label rows (navy cap + white face), tab bar, menu A buttons,
gold for the selection only, navy weave backdrop.

PC:   box view (hovering, empty slot, holding), party panel, context menu.
Dex:  list, INFO entry (caught and seen-only), SEARCH.
Every element goes through mock_battle_bw2's spacing checks.
usage: mock_pcdex_bw2.py OUT_DIR
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, c, text, twidth, poly_mask, fill, chk, apart, hchk, centre_y, caps_y,
                             caps_rows, digits_y, grab, edge_of, CHECKS, up, stamp, centred_x, hp_bar, opaque)
import mock_start_bw2 as SB  # noqa: E402  (completes the pill font; pill())
from PIL import Image  # noqa: E402
import kit_ext as K  # noqa: E402
import pc_ext as P  # noqa: E402
import dex_ext as D  # noqa: E402

B.MINI["/"] = ["..X", "..X", ".X.", "X..", "X.."]
RECESS_DARK = c(16, 24, 40)


def gender_ink(sex):
    return B.NAME_LIGHT_BG[{"m": "M", "f": "F"}.get(sex)]


def strip(lay, x0, x1, y0, h, cap_w=0, selected=False, open_edges="", right=4, left=4):
    """A label row / list strip: chamfered (or open at a screen edge), optional navy cap of cap_w px.
    Returns (whole, cap, face)."""
    y1 = y0 + h - 1
    lft = 0 if "l" in open_edges else left
    rgt = 0 if "r" in open_edges else right
    m = poly_mask(x0, x1, y0, y1, left=lft, right=rgt, left_dir="<", right_dir=">")
    face_c, ink, light, shade = (GOLD_LIGHT, GOLD_DARK, GOLD_LIGHT, GOLD) if selected else (WHITE, INK, WHITE, PANEL)
    fill(lay, m, face_c, ink, light, shade, open_edges=open_edges)
    cap = set()
    if cap_w:
        seam = x0 + cap_w
        cap = {p for p in m if p[0] <= seam}
        fill(lay, cap, NAVY, ink, NAVY_LIGHT, NAVY_DARK, open_edges=open_edges.replace("r", ""))
        face = {p for p in m if p[0] >= seam}
    else:
        face = m
    return m, cap, face


def cap_label(lay, cap, y0, h, label, who, digits=False):
    ty = caps_y(y0 + 1, y0 + h - 2)
    with grab() as pt:
        text(lay, centred_x(label, cap, ty), ty, label, WHITE, INK)
    chk(who, cap, pt, None if digits else caps_rows(ty))
    hchk(who, cap, pt)
    return pt


def face_text(lay, face, x, y0, h, s, who, fg=INK, sh=SHADE, right=False, digits=False, font="small"):
    ty = (digits_y if digits else caps_y)(y0 + 1, y0 + h - 2) if font == "small" else caps_y(y0 + 1, y0 + h - 2, font)
    if right:
        x = x - twidth(s, font)
    with grab() as pt:
        text(lay, x, ty, s, fg, sh, font=font)
    chk(who, face, pt, None if digits else caps_rows(ty, font))
    return pt


def tabs_bar(ui, labels, page, who, rail_h=22):
    """The summary's tab bar for any number of tabs: navy rail, equal tabs centred, gold selected,
    chevrons centred in the margins (dimmed at the ends)."""
    ui.rect(0, 0, W - 1, rail_h - 3, NAVY)
    ui.hline(0, W - 1, rail_h - 2, GOLD_DARK)
    ui.hline(0, W - 1, rail_h - 1, INK)
    n = len(labels)
    gap = 6 if n <= 3 else 4
    tw = min(62, (W - 2 * 20 - (n - 1) * gap) // n)
    total = n * tw + (n - 1) * gap
    xs = (W - total) // 2
    ty0, ty1 = 3, 17
    for i, lab in enumerate(labels):
        x0 = xs + i * (tw + gap)
        m = poly_mask(x0, x0 + tw - 1, ty0, ty1, left=4, right=4, left_dir="<", right_dir=">")
        sel = i == page
        if sel:
            fill(ui, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
        else:
            fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK)
        y = caps_y(ty0 + 1, ty1 - 1, "normal")
        with grab() as pt:
            text(ui, centred_x(lab, m, y, "normal", SHADE if sel else INK), y, lab, INK if sel else PANEL,
                 SHADE if sel else INK, font="normal")
        chk(who + ": " + lab, m, pt, caps_rows(y, "normal"))
        hchk(who + ": " + lab, m, pt)
    zones = ((0, xs - 1), (xs + total, W - 1))
    cy = centre_y(ty0, ty1, 0, len(B.CHEVRON) - 1)
    for k, (a, b) in enumerate(zones):
        rows = B.CHEVRON if k == 0 else [r[::-1] for r in B.CHEVRON]
        live = (page > 0) if k == 0 else (page < n - 1)
        oe = "l" if k == 0 else "r"
        zone = poly_mask(a, b, ty0, ty1)
        lo, hi = (a, b - 1) if k == 0 else (a + 1, b)
        cx = lo + (hi - lo + 1 - 4) // 2
        with grab() as pa:
            stamp(ui, cx, cy, rows, GOLD if live else NAVY_LIGHT)
        chk(who + ": chevron", zone, pa, open_edges=oe)


def dais(ui, x0, x1, y0, y1, who):
    m = poly_mask(x0, x1, y0, y1, right=6, right_dir="/")
    fill(ui, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    for y in range(y0 + 4, y1 - 2, 4):
        for x in range(x0 + 5 + (y // 4) % 2 * 2, x1 - 6, 4):
            ui.set(x, y, NAVY_LIGHT)
    return m


def place_pic(out_icons, pic, mask, x0, x1, y0, y1, who):
    if pic is None:
        return
    bx0, by0, bx1, by1 = pic.getbbox()
    px = (x0 + x1 + 1) // 2 - (bx1 - bx0) // 2 - bx0
    py = centre_y(y0 + 1, y1 - 1, by0, by1 - 1)
    a = pic.split()[3].load()
    chk(who, mask, {(px + i, py + j) for i in range(pic.size[0]) for j in range(pic.size[1]) if a[i, j]})
    out_icons.append((pic, (px, py)))


MARK_GLYPHS = [[".XXX.", "XXXXX", "XXXXX", "XXXXX", ".XXX."], ["XXXXX", "XXXXX", "XXXXX", "XXXXX", "XXXXX"],
               ["..X..", ".XXX.", ".XXX.", "XXXXX", "XXXXX"], [".X.X.", "XXXXX", "XXXXX", ".XXX.", "..X.."]]


def ball7(lay, x, y, colour=True):
    """7x7 caught ball: colour = catalogued (caught twice), grey = captured (Habitats rule)."""
    rows = ["..III..", ".IRRRI.", "IRRRRRI", "IIIWIII", "IWWWWWI", ".IWWWI.", "..III.."]
    m = {"I": INK, "R": c(232, 72, 64) if colour else c(144, 144, 152), "W": WHITE}
    for r, row in enumerate(rows):
        for k, v in enumerate(row):
            if v in m:
                lay.set(x + k, y + r, m[v])


# ================================================================== PC
# Spots 21 x 21 on a 24 x 23 pitch: the grid clears the panel's slanted edges and bevel (it used to touch them
# at the right and the bottom).
GRID_X, GRID_Y, PITCH_X, PITCH_Y, SPOT = 89, 41, 24, 23, 21
BOX_PANEL = (82, 237, 37, 158)


def slot_xy(i):
    return GRID_X + (i % 6) * PITCH_X, GRID_Y + (i // 6) * PITCH_Y     # cell top-left (SPOT x SPOT)


# Box colours (the COLOUR menu): the box's floor between the wells. 0 = the default dark navy; the order keeps
# round 3's saved ids.
BOX_RECESS = [RECESS_DARK, c(24, 40, 96), c(88, 24, 48), c(24, 64, 32), c(16, 64, 72), c(88, 56, 16)]
WELL_CORNER = [3, 1, 1]          # columns cut at a well's corner rows: kit.rounded_box's radius 3, as HABITATS
SPOT_CORNER = [4, 2, 1, 1, 1]    # the box spots: one row rounder, so the top-left spot clears the slanted panel


def well_mask(x, y, w, h, corner=WELL_CORNER):
    """A rounded box's pixels: corner[k] columns cut at both ends of the k-th row from the top or the bottom."""
    ins = lambda j: corner[min(j, h - 1 - j)] if min(j, h - 1 - j) < len(corner) else 0
    return {(x + i, y + j) for j in range(h) for i in range(ins(j), w - ins(j))}


def well(lay, m, selected=False):
    """The HABITATS well (owner 2026-12-26: the PC's slots match the Pokédex): a recessed white well, ink rim,
    shade top-left lip and white bottom-right; the cursor's is gold (light top-left, dark bottom-right)."""
    if selected:
        fill(lay, m, GOLD, INK, GOLD_LIGHT, GOLD_DARK)
    else:
        fill(lay, m, PANEL, INK, SHADE, WHITE)


def spot(lay, x, y, cursor=False, recess=RECESS_DARK, chip=False):
    """The spot a box icon stands on: a white well, gold under the cursor. chip: a colour swatch for the box
    colour picker instead (the well's shape in the recess colour; the cursor rings it in gold)."""
    m = well_mask(x, y, SPOT, SPOT, SPOT_CORNER)
    if not chip:
        well(lay, m, cursor)
        return m
    fill(lay, m, recess, INK, NAVY_DARK, NAVY_LIGHT)          # recess: dark top lip, light bottom lip
    if cursor:
        e = edge_of(m)
        for p in e:
            lay.set(*p, GOLD_DARK)
        for p in edge_of(m - e):
            lay.set(*p, GOLD)
    return m


def icon_for(m, frame=0):
    return K.mon_icon(m["folder"], frame, m["pal"])


def title_strip(ui, x0, x1, y0, box, count, selected=False, who="pc"):
    """Navy strip: gold chevrons at both ends, BOX n centred, the n/30 pill at the right. The cursor
    turns it gold (ink label and chevrons)."""
    h = 14
    m = poly_mask(x0, x1, y0, y0 + h - 1, left=4, right=4, left_dir="<", right_dir=">")
    if selected:
        fill(ui, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
    else:
        fill(ui, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    lab = "BOX %d" % box
    ty = caps_y(y0 + 1, y0 + h - 2)
    with grab() as pt:
        text(ui, centred_x(lab, m, ty), ty, lab, INK if selected else WHITE, SHADE if selected else INK)
    chk(who + ": box name", m, pt, caps_rows(ty))
    hchk(who + ": box name", m, pt)
    cy = centre_y(y0 + 1, y0 + h - 2, 0, len(B.CHEVRON) - 1)
    chev = INK if selected else GOLD
    with grab() as pl:
        stamp(ui, x0 + 10, cy, B.CHEVRON, chev)
    with grab() as pr:
        stamp(ui, x1 - 13, cy, [r[::-1] for r in B.CHEVRON], chev)
    s = "%d/30" % count
    with grab() as pc_:
        SB.pill(ui, x1 - 19 - SB.pill_w(s), PILL_DY + y0, s, NAVY_LIGHT, NAVY_DARK)
    for nm, pts in (("left chevron", pl), ("right chevron", pr), ("count", pc_)):
        chk(who + ": " + nm, m, pts)
    apart(who + ": title", pt, pl, pr, pc_)
    return m


PILL_DY = 3          # the count pill's top row below the strip's top (rows y0+3 .. y0+11: centred, tile-aligned)


def pc_header(ui, cursor_on=None, box=1, count=18, who="pc"):
    # top buttons (menu A style): PARTY POKéMON green, CLOSE BOX blue
    B.button(ui, 82, 1, 168, 19, "green", "PARTY POKéMON", cursor_on == "party", chamfer=4, font="small", who=who + " PARTY")
    B.button(ui, 171, 1, 237, 19, "blue", "CLOSE BOX", cursor_on == "close", chamfer=4, font="small", who=who + " CLOSE")
    title_strip(ui, 82, 237, 21, box, count, cursor_on == "title", who)


def pc_left(ui, out_icons, m, who="pc left"):
    """Dais with the front pic; two-tier name block (name, Lv / markings); type plate; item strip."""
    dm = dais(ui, 3, 78, 3, 78, who)
    place_pic(out_icons, K.mon_front(m["folder"]) if m else None, dm, 3, 72, 3, 78, who + ": picture")
    top = 82
    whole = poly_mask(-1, 78, top, top + 25, right=11, right_dir=">")
    upper = {p for p in whole if p[1] <= top + 13}
    lower = {p for p in whole if p[1] >= top + 13}
    fill(ui, upper, WHITE, INK, None, PANEL, open_edges="l")
    fill(ui, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    for (x, y) in whole:
        if y == top + 13:
            ui.set(x, y, INK)
    if m:
        fg, sh = gender_ink(m["sex"])
        ty = caps_y(top + 1, top + 12)
        with grab() as pn:
            text(ui, 6, ty, m["name"], fg, sh)
        chk(who + ": name", upper, pn, caps_rows(ty), "l")
        it, ib = top + 14, top + 24
        with grab() as pv:
            text(ui, 6, caps_y(it, ib), B.lv_str(type("M", (), {"lv": m["lv"]})), B.GOLD, INK)
        sets = [pv]
        x = 6 + twidth("\x01%d" % m["lv"]) + 5
        for k, g in enumerate(MARK_GLYPHS):
            with grab() as pg:
                stamp(ui, x, centre_y(it, ib, 0, 4), g, WHITE if k in m["marks"] else NAVY_LIGHT)
            sets.append(pg)
            x += 7
        for k, s_ in enumerate(sets):
            chk(who + ": rail %d" % k, lower, s_, open_edges="l")
        apart(who + ": rail", *sets)
    # types on a navy plate
    py0 = 111
    plate = poly_mask(-1, 78, py0, py0 + 18, right=6, right_dir="/")
    fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    if m:
        for k, t in enumerate(m["types"]):
            ic = K.type_icon(t)
            bx0, by0, bx1, by1 = ic.getbbox()
            ix, iy = 5 + k * 34 - bx0, centre_y(py0 + 1, py0 + 17, by0, by1 - 1)
            a = ic.split()[3].load()
            chk(who + ": type %d" % k, plate, {(ix + i, iy + j) for i in range(32) for j in range(16) if a[i, j]}, open_edges="l")
            out_icons.append((ic, (ix, iy)))
    # held item: white strip with the party's held-item marker on a navy cap
    iy0 = 133
    whole, cap, face = strip(ui, -1, 78, iy0, 16, cap_w=15, open_edges="l")
    hold = K.sprite_rgba(K.G("party_menu", "hold_icons.png")) if hasattr(K, "sprite_rgba") else None
    if m and m.get("item"):
        hi = Image.open(K.G("party_menu", "hold_icons.png")).convert("RGBA").crop((0, 0, 8, 8))
        hx, hy = 4, centre_y(iy0 + 1, iy0 + 14, 0, 7)
        a = hi.split()[3].load()
        chk(who + ": held marker", cap, {(hx + i, hy + j) for i in range(8) for j in range(8) if a[i, j]}, open_edges="l")
        out_icons.append((hi, (hx, hy)))
        face_text(ui, face, 19, iy0, 16, m["item"], who + ": item")
    elif m:
        face_text(ui, face, 19, iy0, 16, "No item", who + ": item", fg=B.INK_SOFT, sh=None)


def pc_box(ui, out_icons, box, cursor, held=None, who="pc box", recess=RECESS_DARK):
    x0, x1, y0, y1 = BOX_PANEL
    panel = poly_mask(x0, x1, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, panel, recess, INK, NAVY_LIGHT, NAVY_DARK)        # the floor takes the box colour
    inner = panel - edge_of(panel)
    inner = inner - edge_of(inner)          # inside the bevel
    spots = []
    for i in range(30):
        sx, sy = slot_xy(i)
        with grab() as ps:
            spot(ui, sx, sy, cursor == i, recess)
        spots.append(ps)
        m = box.get(i)
        if m and not (held is not None and held[0] == i):
            out_icons.append((icon_for(m), (sx - 5, sy - 7)))
    chk(who + ": spots", inner, set().union(*spots))
    apart(who + ": spots", *spots)
    if held is not None:
        i, m = held
        sx, sy = slot_xy(cursor)
        for j in range(4):
            for k in range(14):
                if ((k - 6.5) / 7) ** 2 + ((j - 1.5) / 2) ** 2 <= 1:
                    ui.set(sx + 4 + k, sy + 15 + j, INK)
        out_icons.append((icon_for(m, 1), (sx - 5, sy - 7 - 14)))


def pc_frame(cursor=7, held_from=None, panel=False, menu=None, header=None, colour=0, dock_fn=None):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    box = P.BOX1
    shown = box.get(held_from if held_from is not None else cursor)
    if panel:
        shown = P.PARTY[panel - 1] if isinstance(panel, int) else None
    pc_left(ui, icons, shown, "pc left %s" % (shown["name"] if shown else "empty"))
    pc_header(ui, header, who="pc")
    held = (held_from, box[held_from]) if held_from is not None else None
    pc_box(ui, icons, box, None if (panel or header) else cursor, held, recess=BOX_RECESS[colour])
    top_icons = []
    if panel:
        party_panel(ui, top_icons, panel)
    if menu:
        context_menu(ui, menu, "pc menu")
    if dock_fn:
        dock_fn(ui, "pc dock")
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    if panel or menu or dock_fn:
        ov = L()
        if panel:
            party_panel(ov, top_icons, panel)
        if menu:
            context_menu(ov, menu, "pc menu")
        if dock_fn:
            dock_fn(ov, "pc dock")
        out.alpha_composite(ov.im)
        for im, xy in top_icons:
            out.alpha_composite(im, xy)
    return out.convert("RGB")


PARTY_PANEL = (85, 234, 40, 155)          # inside the box panel's bevel, 1 px clear of it
SLOT_W, SLOT_H, SLOT_GX, SLOT_GY, SLOT_CAP = 72, 27, 4, 5, 34      # rows 32 apart: their tiles repeat


def party_slot_xy(k):
    x0, x1, y0, y1 = PARTY_PANEL
    sx0 = (x0 + x1 + 1) // 2 - (2 * SLOT_W + SLOT_GX) // 2
    return sx0 + (k % 2) * (SLOT_W + SLOT_GX), y0 + 3 + (k // 2) * (SLOT_H + SLOT_GY)


def party_panel(ui, icons, cursor, who="pc party"):
    """Over the box: 2 x 3 party slots as wells like the box's (icon at the left, Lv over a 24 px HP bar),
    then CANCEL. An empty slot is an empty well; the cursor's well is gold."""
    x0, x1, y0, y1 = PARTY_PANEL
    m = poly_mask(x0, x1, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK)
    bp = poly_mask(*BOX_PANEL, left=4, right=4, left_dir="<", right_dir=">")
    bp_in = bp - edge_of(bp)
    chk(who + ": panel", bp_in, m)
    sw, sh = SLOT_W, SLOT_H
    for k in range(6):
        sx, sy = party_slot_xy(k)
        mon = P.PARTY[k]
        whole = well_mask(sx, sy, sw, sh)
        well(ui, whole, cursor == k + 1)
        if not mon:
            continue
        cap = {p for p in whole if p[0] <= sx + SLOT_CAP}        # as the strip's cap and face were
        face = {p for p in whole if p[0] >= sx + SLOT_CAP}
        ic = K.mon_icon(mon["folder"], 0, mon["pal"])
        bx0, by0, bx1, by1 = ic.getbbox()
        ix = (sx + 3 + sx + SLOT_CAP) // 2 - (bx1 - bx0) // 2 - bx0
        iy = centre_y(sy + 1, sy + sh - 2, by0, by1 - 1)
        a = ic.split()[3].load()
        chk(who + ": icon %d" % k, cap, {(ix + i, iy + j) for i in range(32) for j in range(32) if a[i, j]})
        icons.append((ic, (ix, iy)))
        t, b, d = B.FONT_BOX[("small", False)]
        gh = (d - t + 1) + 2 + B.BAR_H
        g0 = centre_y(sy + 1, sy + sh - 2, 0, gh - 1)
        with grab() as pl:
            text(ui, sx + 39, g0 - t, B.lv_str(type("M", (), {"lv": mon["lv"]})), INK, SHADE)
        with grab() as pb:
            hp_bar(ui, sx + 39, g0 + (d - t + 1) + 2, type("M", (), {"hp": mon["hp"], "maxhp": mon["maxhp"]}), w=24)
        chk(who + ": Lv + bar %d" % k, face, pl | pb, (g0, g0 + gh - 1))
        apart(who + ": Lv / bar %d" % k, pl, pb)
    with grab() as pcan:
        B.button(ui, 128, y1 - 19, 191, y1 - 3, "blue", "CANCEL", cursor == 7, chamfer=4, font="small", who=who + " CANCEL")
    sx, sy = party_slot_xy(4)
    last = poly_mask(sx, sx + 2 * sw + SLOT_GX - 1, sy, sy + sh - 1)
    apart(who + ": slots / CANCEL", last, pcan)


DOCK_Y, DOCK_IN = 99, (104, 156)          # dock top line; the rows its boxes use
BTN_W, BTN_H, BTN_DX, BTN_DY = 64, 16, 68, 18     # button x1 - x0, y1 - y0, column and row pitch
MSG_X0, MSG_X1_MENU, MSG_X1_YESNO, MSG_X1_FULL = 3, 99, 167, 236
BTN_X_MENU, BTN_X_YESNO = 104, 172


def dock(ui):
    m = poly_mask(0, W - 1, DOCK_Y, H - 1)
    fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK, open_edges="lrb")
    ui.hline(0, W - 1, DOCK_Y, GOLD_DARK)
    ui.hline(0, W - 1, DOCK_Y + 1, INK)


def dock_buttons(ui, items, cur, x0, cols, who, colours=None):
    """Menu A buttons in `cols` columns, the rows centred in the dock."""
    rows = (len(items) + cols - 1) // cols
    span = rows * (BTN_H + 1) + (rows - 1) * (BTN_DY - BTN_H - 1)
    top = DOCK_IN[0] + (DOCK_IN[1] - DOCK_IN[0] + 1 - span) // 2
    for i, lab in enumerate(items):
        col, row = i % cols, i // cols
        bx, by = x0 + col * BTN_DX, top + row * BTN_DY
        colour = colours[i] if colours else ("red" if lab == "RELEASE" else "blue")
        B.button(ui, bx, by, bx + BTN_W, by + BTN_H, colour, lab, cur == i, chamfer=4, font="small", who=who + " " + lab)


def context_menu(ui, menu, who):
    """Context menu: the message in the tray-style box, menu A buttons 2 x 3 at the right."""
    items, cur, msg = menu
    dock(ui)
    B.msg_box(ui, MSG_X0, MSG_X1_MENU, DOCK_IN[0], DOCK_IN[1], msg, who + " message")
    dock_buttons(ui, items, cur, BTN_X_MENU, 2, who)


def dock_message(lines):
    def f(ui, who):
        dock(ui)
        B.msg_box(ui, MSG_X0, MSG_X1_FULL, DOCK_IN[0], DOCK_IN[1], lines, who + " message")
    return f


def dock_yesno(lines, cur):
    def f(ui, who):
        dock(ui)
        B.msg_box(ui, MSG_X0, MSG_X1_YESNO, DOCK_IN[0], DOCK_IN[1], lines, who + " question")
        dock_buttons(ui, ["YES", "NO"], cur, BTN_X_YESNO, 1, who, ["green", "red"])
    return f


JUMP_X0, JUMP_X1 = 104, 236


def dock_jump(box, count):
    """Jump to which BOX?: the box title strip in the dock, chevrons and the count as on the screen."""
    def f(ui, who):
        dock(ui)
        B.msg_box(ui, MSG_X0, MSG_X1_MENU, DOCK_IN[0], DOCK_IN[1], ["Jump to", "which BOX?"], who + " message")
        y0 = DOCK_IN[0] + (DOCK_IN[1] - DOCK_IN[0] + 1 - 14) // 2
        title_strip(ui, JUMP_X0, JUMP_X1, y0, box, count, False, who + " jump")
    return f


SWATCH_COLS = 3


def swatch_xy(k):
    w = (SWATCH_COLS - 1) * PITCH_X + SPOT
    rows = (len(BOX_RECESS) + SWATCH_COLS - 1) // SWATCH_COLS
    h = (rows - 1) * PITCH_Y + SPOT
    x0 = BTN_X_MENU + (JUMP_X1 - BTN_X_MENU + 1 - w) // 2
    y0 = DOCK_IN[0] + (DOCK_IN[1] - DOCK_IN[0] + 1 - h) // 2
    return x0 + (k % SWATCH_COLS) * PITCH_X, y0 + (k // SWATCH_COLS) * PITCH_Y


def dock_colours(sel):
    """Pick the box colour: a spot in each colour, the gold ring on the one picked."""
    def f(ui, who):
        dock(ui)
        B.msg_box(ui, MSG_X0, MSG_X1_MENU, DOCK_IN[0], DOCK_IN[1], ["Pick the", "box colour."], who + " message")
        area = poly_mask(BTN_X_MENU, JUMP_X1, DOCK_IN[0], DOCK_IN[1])
        sets = []
        for k, rec in enumerate(BOX_RECESS):
            x, y = swatch_xy(k)
            with grab() as ps:
                spot(ui, x, y, k == sel, rec, chip=True)
            sets.append(ps)
        chk(who + ": swatches", area, set().union(*sets))
        apart(who + ": swatches", *sets)
    return f


# ================================================================== Pokédex
ENTRIES = []
_order = D.hoenn_order()
_STATUS = ("c c . s . . s . . c s c c . c s . c s c s . c . . c s c s c . "
           "s c . . c s . . c . s . . s c . . c . s . . . c . . s").split()
for _i, _st in enumerate(_STATUS):
    ENTRIES.append({"num": _i + 1, "const": _order[_i], "seen": _st in "cs", "caught": _st == "c",
                    "catalogued": _st == "c"})   # every caught Pokémon: colour ball (catalogued went in U1f)
LIST_ROWS, ROW_H2, ROW_GAP = 8, 15, 2


def dex_list(top=16, cursor=20, tabs=("TOSA", "NATIONAL"), page=0):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    tabs_bar(ui, list(tabs), page, "dex tabs")
    # left: SEEN / OWN rows, dais, types
    for k, (lab, val) in enumerate((("SEEN", "87"), ("OWN", "41"))):
        y0 = 24 + k * 17
        whole, cap, face = strip(ui, 2, 100, y0, 14, cap_w=34)
        cap_label(ui, cap, y0, 14, lab, "dex %s label" % lab)
        face_text(ui, face, 93, y0, 14, val, "dex %s value" % lab, right=True, digits=True)
    e = ENTRIES[cursor]
    sp = D.species(e["const"])
    dm = dais(ui, 4, 100, 59, 134, "dex dais")
    pic = K.mon_front(sp["folder"]) if e["seen"] else None
    if pic is not None and not e["caught"]:
        pic = D.silhouette(pic) if False else pic
    place_pic(icons, pic, dm, 4, 94, 59, 134, "dex picture")
    plate = poly_mask(-1, 100, 138, 156, right=6, right_dir="/")
    fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    if e["seen"]:
        for k, t in enumerate(dict.fromkeys(sp["types"])):
            if not os.path.exists(K.G("types", t + ".png")):
                continue
            ic = K.type_icon(t)
            bx0, by0, bx1, by1 = ic.getbbox()
            ix, iy = 8 + k * 36 - bx0, centre_y(139, 155, by0, by1 - 1)
            a = ic.split()[3].load()
            chk("dex type %d" % k, plate, {(ix + i, iy + j) for i in range(32) for j in range(16) if a[i, j]}, open_edges="l")
            icons.append((ic, (ix, iy)))
    # right: list strips
    for r in range(LIST_ROWS):
        idx = top + r
        en = ENTRIES[idx]
        y0 = 24 + r * (ROW_H2 + ROW_GAP)
        sel = idx == cursor
        whole, cap, face = strip(ui, 104, 229, y0, ROW_H2, cap_w=28, selected=sel)
        cap_label(ui, cap, y0, ROW_H2, "%03d" % en["num"], "dex row %d number" % r, digits=True)
        nm = D.species(en["const"])["name"] if en["seen"] else "-----"
        pn = face_text(ui, face, 104 + 28 + 5, y0, ROW_H2, nm, "dex row %d name" % r,
                       fg=INK if en["seen"] else B.INK_SOFT, sh=SHADE if en["seen"] else None)
        if en["caught"]:
            with grab() as pb:
                ball7(ui, 229 - 4 - 7 - 2, centre_y(y0 + 1, y0 + ROW_H2 - 2, 0, 6), en["catalogued"])
            chk("dex row %d ball" % r, face, pb)
            apart("dex row %d name / ball" % r, pn, pb)
    # scrollbar: recessed navy track, gold thumb
    track = poly_mask(232, 237, 24, 157)
    fill(ui, track, RECESS_DARK, INK, RECESS_DARK, NAVY)
    n = len(ENTRIES)
    t0 = 25 + int((157 - 25 - 18) * top / max(1, n - LIST_ROWS))
    for y in range(t0 + 1, t0 + 17):
        ui.hline(233, 236, y, GOLD)
    ui.hline(233, 236, t0, GOLD_LIGHT)
    ui.hline(233, 236, t0 + 17, GOLD_DARK)
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


def wrap(s, width, font="normal"):
    words, lines, cur = s.replace("\n", " ").split(), [], ""
    for w_ in words:
        t = (cur + " " + w_).strip()
        if twidth(t, font) <= width:
            cur = t
        else:
            lines.append(cur)
            cur = w_
    if cur:
        lines.append(cur)
    return lines


DESCS = {"TREECKO": "It makes its nest in a giant tree in the forest. It ferociously guards against anything "
                    "nearing its territory. It is said to be the protector of the forest's trees."}


E_X0, E_X1 = 104, 237
ENTRY_TABS = ["INFO", "AREA", "CRY", "SIZE"]


def entry_head(ui, icons, e, sp, page, who, tabs=True):
    """Tab bar, the dais with the picture and the number / name strip (+ ball): every entry tab."""
    if tabs:
        tabs_bar(ui, ENTRY_TABS, page, "dex entry tabs")
    dm = dais(ui, 4, 100, 24, 96, who + " dais")
    place_pic(icons, K.mon_front(sp["folder"]), dm, 4, 94, 24, 96, who + ": picture")
    whole, cap, face = strip(ui, E_X0, E_X1, 24, 14, cap_w=28)
    cap_label(ui, cap, 24, 14, "%03d" % e["num"], who + ": number", digits=True)
    pn = face_text(ui, face, E_X0 + 33, 24, 14, sp["name"], who + ": name")
    if e["caught"]:
        with grab() as pb:
            ball7(ui, E_X1 - 13, centre_y(25, 36, 0, 6), e["catalogued"])
        chk(who + ": ball", face, pb)
        apart(who + ": name / ball", pn, pb)


def dex_panel(ui, y0=99, y1=158):
    m = poly_mask(2, 237, y0, y1)
    fill(ui, m, WHITE, INK, WHITE, PANEL)
    return m


def panel_lines(ui, m, y0, y1, lines, who, fg=INK, sh=SHADE, centred=False, pitch=14):
    """Normal-font lines at the 14 px pitch, centred as a group in the panel."""
    t, b, d = B.FONT_BOX[("normal", False)]
    gh = (len(lines) - 1) * pitch + (d - t + 1)
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    with grab() as pd:
        for k, line in enumerate(lines):
            x = centred_x(line, m, gy - t + k * pitch, "normal", sh) if centred else 9
            text(ui, x, gy - t + k * pitch, line, fg, sh, font="normal")
    chk(who, m, pd, (gy, gy + gh - 1))
    return pd


def recess(ui, x0, x1, y0, y1, chamfer=4):
    """A recessed well (the PC spot's lips): ink edge, dark top lip, light bottom lip."""
    m = poly_mask(x0, x1, y0, y1, left=chamfer, right=chamfer, left_dir="<", right_dir=">")
    fill(ui, m, RECESS_DARK, INK, NAVY_DARK, NAVY_LIGHT)
    return m


def dex_entry_body(ui, icons, idx, known, tabs=True):
    e = ENTRIES[idx]
    sp = D.species(e["const"])
    who = "dex entry %s%s" % (sp["name"], "" if known else " seen") if tabs else "dex registered %s" % sp["name"]
    entry_head(ui, icons, e, sp, 0, who, tabs=tabs)
    X0, X1 = E_X0, E_X1
    # category, centred on a white strip
    cat = ("%s POKéMON" % sp["category"]) if known else "????? POKéMON"
    whole, _, face = strip(ui, X0, X1, 41, 14)
    ty = caps_y(42, 53)
    with grab() as pc_:
        text(ui, centred_x(cat, face, ty, "small", SHADE), ty, cat, INK, SHADE)
    chk(who + ": category", face, pc_, caps_rows(ty))
    hchk(who + ": category", face, pc_)
    # types + footprint on a navy plate
    plate = poly_mask(X0, X1, 58, 77, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    sets = []
    for k, t in enumerate(dict.fromkeys(sp["types"])):
        ic = K.type_icon(t)
        bx0, by0, bx1, by1 = ic.getbbox()
        ix, iy = X0 + 8 + k * 36 - bx0, centre_y(59, 76, by0, by1 - 1)
        a = ic.split()[3].load()
        pts = {(ix + i, iy + j) for i in range(32) for j in range(16) if a[i, j]}
        chk(who + ": type %d" % k, plate, pts)
        sets.append(pts)
        icons.append((ic, (ix, iy)))
    fp = D.footprint_mask(sp["folder"])
    rows_ = [yy for yy in range(16) if any(fp[yy])]
    cols_ = [xx for xx in range(16) if any(fp[yy][xx] for yy in range(16))]
    fx = X1 - 8 - 16 + (15 - cols_[-1])
    fy = centre_y(59, 76, rows_[0], rows_[-1])
    with grab() as pf:
        for yy in range(16):
            for xx in range(16):
                if fp[yy][xx]:
                    ui.set(fx + xx, fy + yy, WHITE if known else NAVY_LIGHT)
    chk(who + ": footprint", plate, pf)
    apart(who + ": types / footprint", *(sets + [pf]))
    # HT / WT halves
    half = (X1 - X0 - 3) // 2
    for k, (lab, val) in enumerate((("HT", D.fmt_height(sp["height"]) if known else "???.? m"),
                                    ("WT", D.fmt_weight(sp["weight"]) if known else "???.? kg"))):
        a0 = X0 + k * (half + 3)
        whole, cap, face = strip(ui, a0, a0 + half, 81, 14, cap_w=19)
        cap_label(ui, cap, 81, 14, lab, who + ": " + lab)
        face_text(ui, face, a0 + half - 6, 81, 14, val, who + ": " + lab + " value", right=True, digits=True)
    # description: full-width panel, normal font at the approved 14 px pitch
    py0, py1 = 99, 158
    pm_ = poly_mask(2, 237, py0, py1)
    fill(ui, pm_, WHITE, INK, WHITE, PANEL)
    if known:
        lines = wrap(DESCS.get(e["const"], sp["desc"]), 237 - 2 - 14)[:4]
        t, b, d = B.FONT_BOX[("normal", False)]
        gh = (len(lines) - 1) * 14 + (d - t + 1)
        gy = centre_y(py0 + 1, py1 - 1, 0, gh - 1)
        with grab() as pd:
            for k, line in enumerate(lines):
                text(ui, 9, gy - t + k * 14, line, INK, SHADE, font="normal")
        chk(who + ": description", pm_, pd, (gy, gy + gh - 1))
    else:
        s = "Catch it to learn more."
        ty = caps_y(py0 + 1, py1 - 1, "normal")
        with grab() as pd:
            text(ui, centred_x(s, pm_, ty, "normal", None), ty, s, B.INK_SOFT, None, font="normal")
        chk(who + ": hint", pm_, pd, caps_rows(ty, "normal"))


def dex_entry(idx=0, known=True):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    dex_entry_body(ui, icons, idx, known)
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


# AREA: the region map in a recessed well under the name strip (BG0, 8bpp, its own palette; cropped to the
# well's hole and framed on the places found), the places listed in the panel.
AREA_WELL = (E_X0, E_X1, 41, 96)
AREA_LINES = ["Taillow lives in:", "South Tosa Reserve (grass)", "Tosa Port (fishing)"]


def area_hole():
    m = recess(B.L(), *AREA_WELL, chamfer=0)
    inner = m - edge_of(m)
    return inner - edge_of(inner)


def dex_area(idx=25, lines=AREA_LINES):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    e = ENTRIES[idx]
    sp = D.species(e["const"])
    who = "dex area %s" % sp["name"]
    entry_head(ui, icons, e, sp, 1, who)
    recess(ui, *AREA_WELL, chamfer=0)
    m = dex_panel(ui)
    if lines:
        panel_lines(ui, m, 99, 158, lines, who + ": places")
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


# CRY: the VU dial on a navy plate (needle = affine OBJ, pivot DIAL_C), the hint and the scope well in the
# panel; the well's hole shows BG0's scrolling waveform window (palette 8: SCOPE_PAL).
CRY_PLATE = (E_X0, E_X1, 41, 96)
DIAL_R = 38
DIAL_C = ((E_X0 + E_X1 + 1) // 2, centre_y(42, 95, 0, DIAL_R + 1) + DIAL_R)
SCOPE = (6, 233, 118, 155)          # the well; its hole (inside the lips) shows the waveform
SCOPE_WIN_Y = 110                   # waveform window top on screen (tile row 14, BG0VOFS 2), as round 3
CRY_HINT = "Press A to play the cry."
DIAL_RED = c(232, 72, 64)           # the ball red
SCOPE_PAL = [c(0, 0, 0), RECESS_DARK, NAVY] + [c(0, 0, 0)] * 5 + \
    [c(int(80 + (248 - 80) * k / 7), int(96 + (240 - 96) * k / 7), int(144 + (168 - 144) * k / 7)) for k in range(8)]


def dial(ui, cx, cy, r, who):
    """Half-disc VU dial: ink rim, navy band, white face with a panel ring, ink ticks every 15 degrees over
    the needle's +-45 degree sweep (red from +25), navy hub at the pivot."""
    import math
    pts = set()
    for y in range(cy - r - 1, cy + 1):
        for x in range(cx - r - 1, cx + r + 2):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - cy)
            if d > r + 1:
                continue
            col = INK
            if d <= r:
                col = NAVY_LIGHT
            if d <= r - 1:
                col = NAVY
            if d <= r - 3:
                col = INK
            if d <= r - 4:
                col = PANEL if d > r - 9 else WHITE
            ui.set(x, y, col)
            pts.add((x, y))
    ui.hline(cx - r - 1, cx + r + 1, cy + 1, INK)
    pts |= {(x, cy + 1) for x in range(cx - r - 1, cx + r + 2)}
    for k in range(-3, 4):
        a = math.radians(k * 15)
        r0 = r - 12 if k % 3 == 0 else r - 9
        for t in range(int((r - 6 - r0) * 3)):
            rr = r0 + t / 3
            ui.set(int(round(cx + rr * math.sin(a) - 0.5)), int(round(cy - rr * math.cos(a) - 0.5)),
                   DIAL_RED if k * 15 >= 25 else INK)
    for deg in range(25, 46):
        a = math.radians(deg)
        for rr in (r - 6, r - 5.5):
            ui.set(int(round(cx + rr * math.sin(a) - 0.5)), int(round(cy - rr * math.cos(a) - 0.5)), DIAL_RED)
    for y in range(cy - 4, cy + 1):
        for x in range(cx - 4, cx + 4):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - (cy - 0.5))
            if d <= 3.5:
                ui.set(x, y, NAVY if d <= 2.5 else INK)
    return pts


def needle(ui, cx, cy, deg, length=30):
    import math
    a = math.radians(deg)
    for t in range(length * 2):
        rr = t / 2
        x, y = cx + rr * math.sin(a), cy - 0.5 - rr * math.cos(a)
        ui.set(int(round(x - 0.5)), int(round(y - 0.5)), INK)
        ui.set(int(round(x + 0.5)), int(round(y - 0.5)), GOLD_DARK if t > 4 else INK)


def dex_cry(idx=0, deg=20, wave=True):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    e = ENTRIES[idx]
    sp = D.species(e["const"])
    who = "dex cry %s" % sp["name"]
    entry_head(ui, icons, e, sp, 2, who)
    x0, x1, y0, y1 = CRY_PLATE
    plate = poly_mask(x0, x1, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    with grab() as pdl:
        dial(ui, DIAL_C[0], DIAL_C[1], DIAL_R, who)
    chk(who + ": dial", plate, pdl)
    hchk(who + ": dial", plate, pdl)
    needle(ui, DIAL_C[0], DIAL_C[1], deg)
    m = dex_panel(ui)
    ty = caps_y(100, SCOPE[2] - 2, "normal")
    with grab() as ph:
        text(ui, centred_x(CRY_HINT, m, ty, "normal", SHADE), ty, CRY_HINT, INK, SHADE, font="normal")
    sw = recess(ui, SCOPE[0], SCOPE[1], SCOPE[2], SCOPE[3], chamfer=0)
    chk(who + ": hint", poly_mask(2, 237, 99, SCOPE[2] - 1), ph, caps_rows(ty, "normal"), open_edges="")
    hchk(who + ": hint", m, ph)
    with grab() as ps:
        for (x, y) in sw:
            pass
    if wave:
        # a frozen trace for the picture: the vanilla window's centre line and one burst
        import math
        inner = sw - edge_of(sw)
        hole = inner - edge_of(inner)
        ys = [p[1] for p in hole]
        mid = (min(ys) + max(ys)) // 2
        for x in range(SCOPE[0] + 3, SCOPE[1] - 2):
            amp = 0 if x < 150 else int(14 * math.sin(x * 0.9) * math.exp(-(x - 150) / 40.0))
            for y in range(min(mid, mid - amp), max(mid, mid - amp) + 1):
                if (x, y) in hole:
                    ui.set(x, y, SCOPE_PAL[8 + min(7, abs(y - mid) // 2)])
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


# SIZE: round 3's stage (the vanilla affine silhouettes at x 88 / 152, centre y 56, feet on SIZE_FLOOR) on a
# white panel with a shade floor and height ticks; the caption and the HT strip in the panel below.
SIZE_STAGE = (2, 237, 24, 96)
SIZE_FLOOR = 87
SIZE_HT_W = 70


def dex_size(idx=0, player="JAXSON", trainer="brendan"):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    e = ENTRIES[idx]
    sp = D.species(e["const"])
    who = "dex size %s" % sp["name"]
    tabs_bar(ui, ENTRY_TABS, 3, "dex entry tabs")
    x0, x1, y0, y1 = SIZE_STAGE
    st = poly_mask(x0, x1, y0, y1)
    fill(ui, st, WHITE, INK, WHITE, PANEL)
    for y in range(SIZE_FLOOR + 1, y1):
        ui.hline(x0 + 1, x1 - 1, y, PANEL)
    ui.hline(x0 + 1, x1 - 1, SIZE_FLOOR, SHADE)
    y, k = SIZE_FLOOR - 8, 1
    while y > y0 + 3:
        n = 6 if k % 4 == 0 else 3
        ui.hline(x0 + 2, x0 + 1 + n, y, SHADE)
        ui.hline(x1 - 1 - n, x1 - 2, y, SHADE)
        y -= 8
        k += 1
    m = dex_panel(ui, 99, 158)
    label = "Size comparison to %s" % player
    t, b, d = B.FONT_BOX[("normal", False)]
    blk = (b - t + 1) + 6 + 14              # caption caps, gap, the HT strip
    gy = centre_y(100, 157, 0, blk - 1)
    ty = gy - t
    with grab() as pl:
        text(ui, centred_x(label, m, ty, "normal", SHADE), ty, label, INK, SHADE, font="normal")
    hy = gy + (b - t + 1) + 6
    hx = (W - SIZE_HT_W) // 2
    whole, cap, face = strip(ui, hx, hx + SIZE_HT_W - 1, hy, 14, cap_w=19)
    cap_label(ui, cap, hy, 14, "HT", who + ": HT")
    pv = face_text(ui, face, hx + SIZE_HT_W - 1 - 6, hy, 14, D.fmt_height(sp["height"]), who + ": HT value",
                   right=True, digits=True)
    chk(who + ": caption", m, pl | whole, (gy, gy + blk - 1))
    apart(who + ": caption / HT", pl, whole)
    out.alpha_composite(ui.im)
    # the vanilla affine silhouettes (texture step scale / 256 per screen pixel)
    import mock_dex as MD
    ps, po, ts, to = D.species_size(e["const"])
    tr = K.sprite_rgba(os.path.join(K.G("trainers", "front_pics"), trainer + ".png"),
                       pal=K.load_jasc(os.path.join(K.G("trainers", "front_pics"), trainer + ".pal")))
    D.affine_obj(MD.silhouette_obj(tr, NAVY_LIGHT), 152, 56 + to, ts, 0, 0, ts, out)
    D.affine_obj(MD.silhouette_obj(D.mon_pic(sp["folder"]), INK), 88, 56 + po, ps, 0, 0, ps, out)
    return out.convert("RGB")


# Post-catch page: the rail loses the tabs and carries a gold NEW tab and the title; the INFO body.
REG_TITLE = "Registered to the POKéDEX!"


def reg_rail(ui, who="dex registered"):
    ui.rect(0, 0, W - 1, 19, NAVY)
    ui.hline(0, W - 1, 20, GOLD_DARK)
    ui.hline(0, W - 1, 21, INK)
    ty0, ty1 = 3, 17
    nw = twidth("NEW", "normal") + 20
    m = poly_mask(8, 8 + nw - 1, ty0, ty1, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
    y = caps_y(ty0 + 1, ty1 - 1, "normal")
    with grab() as pn:
        text(ui, centred_x("NEW", m, y, "normal", SHADE), y, "NEW", INK, SHADE, font="normal")
    chk(who + ": NEW", m, pn, caps_rows(y, "normal"))
    hchk(who + ": NEW", m, pn)
    zone = poly_mask(8 + nw + 1, W - 1, 0, 19)
    with grab() as pt:
        text(ui, centred_x(REG_TITLE, zone, y, "normal", INK), y, REG_TITLE, PANEL, INK, font="normal")
    chk(who + ": title", zone, pt, caps_rows(y, "normal"), open_edges="r")
    return 8, nw


def dex_registered(idx=0):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    reg_rail(ui)
    body = dex_entry_body(ui, icons, idx, True, tabs=False)
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


def dex_search(cursor=0):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    B.weave(ui)
    icons = []
    ui.rect(0, 0, W - 1, 19, NAVY)
    ui.hline(0, W - 1, 20, GOLD_DARK)
    ui.hline(0, W - 1, 21, INK)
    hd = poly_mask(84, 155, 3, 17, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, hd, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
    y = caps_y(4, 16, "normal")
    with grab() as pt:
        text(ui, centred_x("SEARCH", hd, y, "normal", SHADE), y, "SEARCH", INK, SHADE, font="normal")
    chk("search title", hd, pt, caps_rows(y, "normal"))
    rows = [("ORDER", "Numerical"), ("NAME", "ABC"), ("TYPE", None), ("MODE", "TOSA")]
    for k, (lab, val) in enumerate(rows):
        y0 = 27 + k * 21
        sel = k == cursor
        whole, cap, face = strip(ui, 14, 225, y0, 18, cap_w=50, selected=sel)
        cap_label(ui, cap, y0, 18, lab, "search %s label" % lab)
        if val:
            ty = caps_y(y0 + 1, y0 + 16, "normal")
            with grab() as pv:
                text(ui, centred_x(val, face, ty, "normal", SHADE), ty, val, INK, SHADE, font="normal")
            chk("search %s value" % lab, face, pv, caps_rows(ty, "normal"))
            hchk("search %s value" % lab, face, pv)
            if sel:
                cy = centre_y(y0 + 1, y0 + 16, 0, len(B.CHEVRON) - 1)
                with grab() as pa:
                    stamp(ui, 14 + 50 + 6, cy, B.CHEVRON, GOLD_DARK)
                    stamp(ui, 225 - 6 - 4 - 4, cy, [r[::-1] for r in B.CHEVRON], GOLD_DARK)
                chk("search %s chevrons" % lab, face, pa)
                apart("search %s value / chevrons" % lab, pv, pa)
        else:
            sets = []
            for j, t in enumerate(("grass", "water")):
                ic = K.type_icon(t)
                bx0, by0, bx1, by1 = ic.getbbox()
                ix, iy = 106 + j * 40 - bx0, centre_y(y0 + 1, y0 + 16, by0, by1 - 1)
                a = ic.split()[3].load()
                pts = {(ix + i, iy + jj) for i in range(32) for jj in range(16) if a[i, jj]}
                chk("search type %d" % j, face, pts)
                sets.append(pts)
                icons.append((ic, (ix, iy)))
    B.button(ui, 40, 113, 115, 129, "green", "SEARCH", cursor == 4, chamfer=4, font="small", who="search SEARCH")
    B.button(ui, 124, 113, 199, 129, "blue", "CANCEL", cursor == 5, chamfer=4, font="small", who="search CANCEL")
    B.msg_box(ui, 2, 237, 134, 158, ["Pick the order the list is sorted in."], "search hint")
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


def main(out):
    os.makedirs(out, exist_ok=True)
    up(pc_frame(7)).save(os.path.join(out, "pc_hover.png"))
    up(pc_frame(3)).save(os.path.join(out, "pc_empty.png"))
    up(pc_frame(9, held_from=7)).save(os.path.join(out, "pc_held.png"))
    up(pc_frame(7, panel=3)).save(os.path.join(out, "pc_party.png"))
    up(pc_frame(7, menu=(["MOVE", "SUMMARY", "WITHDRAW", "MARK", "RELEASE", "CANCEL"], 0,
                          ["Mudkip is", "selected."]))).save(os.path.join(out, "pc_menu.png"))
    up(pc_frame(7, header="title")).save(os.path.join(out, "pc_title.png"))
    up(pc_frame(7, dock_fn=dock_message(["The BOX is full."]))).save(os.path.join(out, "pc_message.png"))
    up(pc_frame(7, dock_fn=dock_yesno(["Release this", "POKéMON?"], 1))).save(os.path.join(out, "pc_yesno.png"))
    up(pc_frame(7, header="title", dock_fn=dock_jump(2, 7))).save(os.path.join(out, "pc_jump.png"))
    up(pc_frame(7, header="title", colour=3, dock_fn=dock_colours(3))).save(os.path.join(out, "pc_colour.png"))
    up(dex_list(16, 20)).save(os.path.join(out, "dex_list.png"))
    up(dex_entry(0)).save(os.path.join(out, "dex_info.png"))
    up(dex_entry(20, known=False)).save(os.path.join(out, "dex_seen.png"))
    up(dex_search(0)).save(os.path.join(out, "dex_search.png"))
    up(dex_list(16, 20, page=1)).save(os.path.join(out, "dex_list_national.png"))
    up(dex_list(16, 20, tabs=("TOSA",))).save(os.path.join(out, "dex_list_tosa_only.png"))
    up(dex_list(16, 20, tabs=("RESULTS",))).save(os.path.join(out, "dex_list_results.png"))
    up(dex_area(25)).save(os.path.join(out, "dex_area.png"))
    up(dex_cry(0)).save(os.path.join(out, "dex_cry.png"))
    up(dex_size(0)).save(os.path.join(out, "dex_size.png"))
    up(dex_registered(0)).save(os.path.join(out, "dex_registered.png"))
    bad = [ck for ck in CHECKS if not ck["ok"]]
    names = {ck["name"] for ck in CHECKS}
    json.dump({"checks": len(CHECKS), "distinct": len(names), "failing": bad},
              open(os.path.join(out, "pcdex_notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(CHECKS), "distinct:", len(names), "failing:", len(bad))
    for f in bad:
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1])
