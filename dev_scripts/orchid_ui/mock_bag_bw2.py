"""
U1g: the Bag in the owner's round-4 picks (look V3 Two-tier, menu A), made from the parts the PC,
Pokédex and summary use: navy weave backdrop, navy dais, label strips (navy cap + white face),
gold for the selection only, menu A buttons, white description panel.

Two looks:
  G1 Tabs  - pocket tabs across the top (like the summary), satchel on a dais at the left, list right.
  G2 Discs - the Bag's own pocket discs on a top rail (the gold disc moves between pockets, as on
             the ring), the pocket name at the rail's right; satchel on a dais, list right.
Screens per look: ITEMS list, TMs list, KEY ITEMS (registered), context menu, toss quantity.
Every element goes through mock_battle_bw2's spacing checks.
usage: mock_bag_bw2.py OUT_DIR
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, c, text, twidth, poly_mask, fill, chk, apart, hchk, centre_y, caps_y,
                             caps_rows, digits_y, grab, edge_of, CHECKS, up, stamp, centred_x)
import mock_start_bw2 as SB  # noqa: E402  (completes the pill font; pill())
import mock_pcdex_bw2 as PD  # noqa: E402
from PIL import Image  # noqa: E402
import kit_ext as K  # noqa: E402

GB = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics")
POCKETS = ["ITEMS", "POKé BALLS", "TMs & HMs", "BERRIES", "KEY ITEMS"]
TAB_LABELS = ["ITEMS", "BALLS", "TMs", "BERRIES", "KEY"]

ITEMS = [("potion", "Potion", 12), ("super_potion", "Super Potion", 4), ("full_heal", "Full Heal", 2),
         ("revive", "Revive", 3), ("escape_rope", "Escape Rope", 1), ("repel", "Repel", 6),
         ("rare_candy", "Rare Candy", 1)]
TMS = [("fighting", "TM01", "Focus Punch"), ("dragon", "TM02", "Dragon Claw"), ("water", "TM03", "Water Pulse"),
       ("psychic", "TM04", "Calm Mind"), ("normal", "TM05", "Roar"), ("normal", "HM01", "Cut")]
KEYS = [("bicycle", "Bicycle", True), ("old_rod", "Old Rod", False), ("town_map", "Town Map", False)]
DESC = {"potion": "A spray-type medicine. It restores the HP of one Pokémon by 20 points.",
        "tm02": "Hooks and slashes the foe with long, sharp claws.",
        "bicycle": "A folding bicycle that lets you move faster than running."}


def satchel(frame, female=False):
    im = Image.open(os.path.join(GB, "bag", "satchel_female.png" if female else "satchel_male.png")).convert("RGBA")
    return im.crop((0, 64 * frame, 64, 64 * frame + 64))


def pocket_disc(k, selected):
    im = Image.open(os.path.join(GB, "bag", "pocket_icons.png")).convert("RGBA")
    k += 5 if selected else 0
    return im.crop((0, 32 * k, 32, 32 * k + 32))


def item_icon(name, tm_type=None):
    if tm_type:
        png = os.path.join(GB, "items", "icons", "hm.png" if name.startswith("hm") else "tm.png")
        pal = os.path.join(GB, "items", "icon_palettes", tm_type + "_tm_hm.pal")
        return K.sprite_rgba(png, pal=K.load_jasc(pal))
    return K.item_icon(name)


def put(icons, im, mask, cx, cy_top, cy_bot, who, open_edges=""):
    """Place an RGBA picture centred by its visible pixels on x = cx and between rows cy_top..cy_bot."""
    bx0, by0, bx1, by1 = im.getbbox()
    x = cx - (bx1 - bx0) // 2 - bx0
    y = centre_y(cy_top, cy_bot, by0, by1 - 1)
    a = im.split()[3].load()
    pts = {(x + i, y + j) for i in range(im.size[0]) for j in range(im.size[1]) if a[i, j]}
    if mask is not None:
        chk(who, mask, pts, open_edges=open_edges)
    icons.append((im, (x, y)))
    return pts


def small_tabs(ui, labels, page, who, rail_h=22):
    """The summary's tab bar with small-font labels so five pockets fit."""
    ui.rect(0, 0, W - 1, rail_h - 3, NAVY)
    ui.hline(0, W - 1, rail_h - 2, GOLD_DARK)
    ui.hline(0, W - 1, rail_h - 1, INK)
    n, gap = len(labels), 2
    tw = (W - 2 * 8 - (n - 1) * gap) // n
    total = n * tw + (n - 1) * gap
    xs = (W - total) // 2
    ty0, ty1 = 3, 17
    for i, lab in enumerate(labels):
        x0 = xs + i * (tw + gap)
        m = poly_mask(x0, x0 + tw - 1, ty0, ty1, left=3, right=3, left_dir="<", right_dir=">")
        sel = i == page
        if sel:
            fill(ui, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
        else:
            fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK)
        y = caps_y(ty0 + 1, ty1 - 1)
        with grab() as pt:
            text(ui, centred_x(lab, m, y, "small", SHADE if sel else INK), y, lab, INK if sel else PANEL,
                 SHADE if sel else INK)
        chk(who + ": " + lab, m, pt, caps_rows(y))
        hchk(who + ": " + lab, m, pt)
    zones = ((0, xs - 1), (xs + total, W - 1))
    cy = centre_y(ty0, ty1, 0, len(B.CHEVRON) - 1)
    for k, (a, b) in enumerate(zones):
        rows = B.CHEVRON if k == 0 else [r[::-1] for r in B.CHEVRON]
        zone = poly_mask(a, b, ty0, ty1)
        lo, hi = (a, b - 1) if k == 0 else (a + 1, b)
        cx = lo + (hi - lo + 1 - 4) // 2
        with grab() as pa:
            stamp(ui, cx, cy, rows, GOLD)
        chk(who + ": chevron", zone, pa, open_edges="l" if k == 0 else "r")


def count_text(n):
    return "×%d" % n if n < 100 else "×99"


def list_rows(ui, icons, x0, x1, y0, rows, cursor, kind, who, row_h=14, gap=2, top=0, total=None):
    """The pocket list: label strips, gold for the cursor; CLOSE BAG as the last row.
    kind: items (name + count), tms (TM number cap + name), keys (name + SEL pill when registered)."""
    shown = rows[top:top + 6]
    for r, row in enumerate(shown):
        y = y0 + r * (row_h + gap)
        sel = top + r == cursor
        if row is None:
            whole, _, face = PD.strip(ui, x0, x1, y, row_h, selected=sel)
            ty = caps_y(y + 1, y + row_h - 2)
            with grab() as pt:
                text(ui, centred_x("CLOSE BAG", face, ty, "small", SHADE), ty, "CLOSE BAG", INK, SHADE)
            chk(who + " close", face, pt, caps_rows(ty))
            hchk(who + " close", face, pt)
            continue
        if kind == "tms":
            whole, cap, face = PD.strip(ui, x0, x1, y, row_h, cap_w=30, selected=sel)
            PD.cap_label(ui, cap, y, row_h, row[1], who + " %d number" % r, digits=True)
            PD.face_text(ui, face, x0 + 30 + 5, y, row_h, row[2], who + " %d name" % r)
            continue
        whole, _, face = PD.strip(ui, x0, x1, y, row_h, selected=sel)
        pn = PD.face_text(ui, face, x0 + 7, y, row_h, row[1], who + " %d name" % r)
        if kind == "items":
            pc = PD.face_text(ui, face, x1 - 8, y, row_h, count_text(row[2]), who + " %d count" % r,
                              right=True, digits=True)
            apart(who + " %d name / count" % r, pn, pc)
        elif kind == "keys" and row[2]:
            with grab() as pp:
                SB.pill(ui, x1 - 8 - SB.pill_w("SEL"), centre_y(y + 1, y + row_h - 2, 0, 8), "SEL", NAVY, NAVY_DARK)
            chk(who + " %d registered" % r, face, pp)
            apart(who + " %d name / SEL" % r, pn, pp)
    # scrollbar: recessed navy track, gold thumb (PC / Pokédex)
    n = total if total is not None else len(rows)
    ty0, ty1 = y0, y0 + 6 * (row_h + gap) - gap - 1
    track = poly_mask(x1 + 3, x1 + 8, ty0, ty1)
    fill(ui, track, PD.RECESS_DARK, INK, PD.RECESS_DARK, NAVY)
    th = max(10, (ty1 - ty0 - 1) * 6 // max(6, n))
    t0 = ty0 + 1 + int((ty1 - ty0 - 1 - th) * top / max(1, n - 6))
    for y in range(t0 + 1, t0 + th - 1):
        ui.hline(x1 + 4, x1 + 7, y, GOLD)
    ui.hline(x1 + 4, x1 + 7, t0, GOLD_LIGHT)
    ui.hline(x1 + 4, x1 + 7, t0 + th - 1, GOLD_DARK)


def wrap(s, width, font="normal"):
    return PD.wrap(s, width, font)


def desc_panel(ui, icons, y0, y1, icon, lines, who, cap_w=34):
    """Description: navy cap with the item's icon (open at the screen's left), white face with
    the text in the normal font at the approved 14 px pitch, centred as a group."""
    whole = poly_mask(-1, W, y0, y1)
    cap = {p for p in whole if p[0] <= cap_w}
    face = {p for p in whole if p[0] >= cap_w}
    fill(ui, face, WHITE, INK, WHITE, PANEL, open_edges="r")
    fill(ui, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    pi = put(icons, icon, cap, cap_w // 2, y0 + 1, y1 - 1, who + ": icon", open_edges="l") if icon else None
    t, b, d = B.FONT_BOX[("normal", False)]
    if lines:
        gh = (len(lines) - 1) * 14 + (d - t + 1)
        gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
        with grab() as pd:
            for k, line in enumerate(lines):
                text(ui, cap_w + 7, gy - t + k * 14, line, INK, SHADE, font="normal")
        chk(who + ": text", face, pd, (gy, gy + gh - 1), open_edges="r")
    return pi


def item_desc(key):
    return wrap(DESC[key], W - 34 - 7 - 8)


def compose(ui, icons, overlay=None, top_icons=()):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    if overlay is not None:
        out.alpha_composite(overlay.im)
        for im, xy in top_icons:
            out.alpha_composite(im, xy)
    return out.convert("RGB")


# ================================================================== G1 Tabs
LIST1 = (82, 228, 25)        # x0, x1, first row y
DESC_Y = (122, 158)


def g1_left(ui, icons, pocket, who):
    dm = PD.dais(ui, 3, 78, 25, 117, who + " dais")
    put(icons, satchel(pocket + 1), dm, 38, 26, 116, who + ": satchel")


def g1(pocket=0, cursor=0, menu=None, toss=None):
    ui = L()
    B.weave(ui)
    icons = []
    who = "G1 " + TAB_LABELS[pocket]
    small_tabs(ui, TAB_LABELS, pocket, who + " tabs")
    g1_left(ui, icons, pocket, who)
    x0, x1, y0 = LIST1
    if pocket == 0:
        rows, kind = ITEMS + [None], "items"
        icon, key = item_icon(ITEMS[cursor][0]), ITEMS[cursor][0]
    elif pocket == 2:
        rows, kind = TMS + [None], "tms"
        icon, key = item_icon("tm02", TMS[cursor][0]), "tm02"
    else:
        rows, kind = KEYS + [None], "keys"
        icon, key = item_icon(KEYS[cursor][0]), KEYS[cursor][0]
    list_rows(ui, icons, x0, x1, y0, rows, cursor, kind, who + " row")
    if menu is None and toss is None:
        desc_panel(ui, icons, DESC_Y[0], DESC_Y[1], icon, item_desc(key), who + " description")
        return compose(ui, icons)
    ov = L()
    top = []
    if menu is not None:
        dock_menu(ov, top, icon, menu, who + " menu")
    else:
        dock_toss(ov, top, icon, toss, who + " toss")
    return compose(ui, icons, ov, top)


# ================================================================== G2 Disc rail
# The round-1 ring needs the discs to overlap the satchel (as the current Bag does), which the
# spacing rule forbids; the same discs on a top rail keep the gold disc moving between pockets.
RAIL_H = 30
LIST2 = (82, 228, 33)


def g2_rail(ui, icons, pocket, who):
    ui.rect(0, 0, W - 1, RAIL_H - 3, NAVY)
    ui.hline(0, W - 1, RAIL_H - 2, GOLD_DARK)
    ui.hline(0, W - 1, RAIL_H - 1, INK)
    rail = poly_mask(-1, W, -1, RAIL_H - 2)
    discs = []
    for k in range(5):
        discs.append(put(icons, pocket_disc(k, k == pocket), rail, 18 + 30 * k, 0, RAIL_H - 3,
                         who + " disc %d" % k, open_edges="lrt"))
    m = poly_mask(156, 236, 4, 22, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK)
    lab = POCKETS[pocket]
    ty = caps_y(5, 21, "normal")
    with grab() as pt:
        text(ui, centred_x(lab, m, ty, "normal", INK), ty, lab, WHITE, INK, font="normal")
    chk(who + ": pocket name", m, pt, caps_rows(ty, "normal"))
    hchk(who + ": pocket name", m, pt)
    apart(who + ": discs", *discs)


def g2(pocket=0, cursor=0, menu=None, toss=None):
    ui = L()
    B.weave(ui)
    icons = []
    who = "G2 " + TAB_LABELS[pocket]
    g2_rail(ui, icons, pocket, who + " rail")
    dm = PD.dais(ui, 3, 78, 33, 118, who + " dais")
    put(icons, satchel(pocket + 1), dm, 38, 34, 117, who + ": satchel")
    x0, x1, y0 = LIST2
    if pocket == 0:
        rows, kind = ITEMS + [None], "items"
        icon, key = item_icon(ITEMS[cursor][0]), ITEMS[cursor][0]
    elif pocket == 2:
        rows, kind = TMS + [None], "tms"
        icon, key = item_icon("tm02", TMS[cursor][0]), "tm02"
    else:
        rows, kind = KEYS + [None], "keys"
        icon, key = item_icon(KEYS[cursor][0]), KEYS[cursor][0]
    list_rows(ui, icons, x0, x1, y0, rows, cursor, kind, who + " row", row_h=13, gap=2)
    if menu is None and toss is None:
        desc_panel(ui, icons, DESC_Y[0], DESC_Y[1], icon, item_desc(key), who + " description")
        return compose(ui, icons)
    ov = L()
    top = []
    if menu is not None:
        dock_menu(ov, top, icon, menu, who + " menu")
    else:
        dock_toss(ov, top, icon, toss, who + " toss")
    return compose(ui, icons, ov, top)


# ================================================================== shared docks
def dock_frame(ui, y0):
    dock = poly_mask(0, W - 1, y0, H - 1)
    fill(ui, dock, NAVY_DARK, INK, NAVY, NAVY_DARK, open_edges="lrb")
    ui.hline(0, W - 1, y0, GOLD_DARK)
    ui.hline(0, W - 1, y0 + 1, INK)


def dock_menu(ui, icons, icon, menu, who):
    """Context menu: the description panel gives way to a dock like the PC's: message left,
    menu A buttons 2 x 2 at the right."""
    items, cur, msg = menu
    y0 = 121
    dock_frame(ui, y0)
    B.msg_box(ui, 3, 103, y0 + 5, 157, msg, who + " message")
    for i, lab in enumerate(items):
        col, row = i % 2, i // 2
        bx = 107 + col * 66
        by = y0 + 5 + row * 18
        B.button(ui, bx, by, bx + 62, by + 15, "blue", lab, cur == i, chamfer=4, font="small", who=who + " " + lab)


def dock_toss(ui, icons, icon, toss, who):
    """Toss / sell quantity: message left, a navy counter with gold chevrons and the item icon right."""
    name, n, have = toss
    y0 = 121
    dock_frame(ui, y0)
    B.msg_box(ui, 3, 143, y0 + 5, 157, ["Toss how many", "%ss?" % name], who + " message")
    x0, x1, cy0, cy1 = 147, 237, y0 + 5, 157
    m = poly_mask(x0, x1, cy0, cy1, left=4, right=4, left_dir="<", right_dir=">")
    fill(ui, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    pi = put(icons, icon, m, x0 + 18, cy0 + 1, cy1 - 1, who + ": icon")
    s = "×%02d" % n
    ty = digits_y(cy0 + 1, cy1 - 1, "normal")
    tx = x0 + 34
    with grab() as pt:
        text(ui, tx, ty, s, WHITE, INK, font="normal")
    chk(who + ": count", m, pt)
    up_rows = ["...X...", "..XXX..", ".XXXXX.", "XXXXXXX"]
    ax = tx + twidth(s, "normal") + 6
    cy = centre_y(cy0 + 1, cy1 - 1, 0, 10)
    with grab() as pa:
        stamp(ui, ax, cy, up_rows, GOLD)
        stamp(ui, ax, cy + 7, up_rows[::-1], GOLD)
    chk(who + ": arrows", m, pa)
    apart(who + ": icon / count / arrows", pi, pt, pa)


def sheet(frames, cols=2, k=2):
    w, h = W * k, H * k
    gap = 8
    rows = (len(frames) + cols - 1) // cols
    out = Image.new("RGB", (cols * w + (cols - 1) * gap, rows * h + (rows - 1) * gap), (20, 20, 28))
    for i, f in enumerate(frames):
        out.paste(f.resize((w, h), Image.NEAREST), ((i % cols) * (w + gap), (i // cols) * (h + gap)))
    return out


def main(out):
    os.makedirs(out, exist_ok=True)
    menu = (["USE", "GIVE", "TOSS", "CANCEL"], 0, ["Potion is", "selected."])
    for look, fn in (("G1", g1), ("G2", g2)):
        frames = [fn(0, 0), fn(2, 1), fn(4, 0), fn(0, 0, menu=menu), fn(0, 0, toss=("Potion", 3, 12))]
        for i, (f, nm) in enumerate(zip(frames, ("items", "tms", "keys", "menu", "toss"))):
            up(f).save(os.path.join(out, "bag_%s_%s.png" % (look.lower(), nm)))
        sheet(frames).save(os.path.join(out, "bag_%s_sheet.png" % look.lower()))
    bad = [ck for ck in CHECKS if not ck["ok"]]
    json.dump({"checks": len(CHECKS), "failing": bad}, open(os.path.join(out, "bag_notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(CHECKS), "failing:", len(bad))
    for f in bad:
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1])
