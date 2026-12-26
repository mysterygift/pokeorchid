"""
U1h mockups (owner 2026-12-26): the save window in the BW2 language, and sleeker party strips that differ from
the summary's.

Save window (the field's "save the game" card, now system_ext.save_card's purple band and pills):
  SV1 Summary rows  a weave panel docked to the left edge holding the summary's own pieces: the place on a
                    white strip, then PLAYER / BADGES / POKéDEX / TIME as navy label tags with white values.
  SV2 HUD block     the field HUD's place box grown downwards: the place on its white tier, then a navy body
                    with the four lines in white (the name in its dark-background gender colour).

Party screen (now: the lead's big slot plus five battle strips, pointed at the left like the summary's):
  P1 Cards          BW2's own party layout: 2 x 3 raised cards with round corners, the same size for every
                    Pokémon, gold under the cursor; icon at the left, name over the HP row, Lv / status /
                    numbers along the bottom. Matches the PC's party panel.
  P3 Staggered    P1's cards with pointed ends, the right column half a card lower (owner's idea, 2026-12-26).
  P2 Slim rails     six equal 21-row rails docked to the left edge with round right ends; name, status and Lv
                    on one line over a long HP bar and the numbers.

Every text block, icon and bar is checked by mock_battle_bw2's chk / apart (ui-spacing-rule).

usage: mock_save_party_bw2.py OUTDIR
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, poly_mask, fill, text, twidth, grab, chk, apart, centre_y, caps_y,
                             caps_rows, digits_y, edge_of, CHECKS, up, hp_bar, hp_tag, status_pill, name_text,
                             lv_str, place_icon, msg_box, hint_tab, rrect, FONT_BOX, DIGIT_BOX, TAG_H, PILL_H,
                             BAR_H, PARTY, Mon)
import mock_start_bw2 as SB  # noqa: E402
import system_ext as X  # noqa: E402
from PIL import Image  # noqa: E402

SAVE_ROWS = [("PLAYER", "JAXSON"), ("BADGES", "0"), ("POKéDEX", "12"), ("TIME", "0:01")]
PLAYER = Mon("brendan", "JAXSON", 1, 1, 1, "M")


def weave_in(lay, m):
    """The summary's weave, inside a mask (edge left for the caller's outline)."""
    for (x, y) in m:
        lay.set(x, y, NAVY if (y % 4 == 2 and (x - (y // 4) % 2 * 2) % 4 == 0) else NAVY_DARK)


def outline(lay, m, open_edges=""):
    for p in edge_of(m, open_edges):
        lay.set(*p, INK)


def save_field(card_fn, rows=SAVE_ROWS):
    out = X.field_scene("brendan")
    lay = L()
    card_fn(lay, rows)
    out.alpha_composite(lay.im)
    X.message(out, "JAXSON saved the game.")
    return out


# ------------------------------------------------------------------ SV1 summary rows
def sv1(lay, rows, place="Tosa Port"):
    n = len(rows)
    STRIP_H, ROW_H, GAP = 15, 14, 2
    x1 = 128
    y0 = 3
    y1 = y0 + 4 + STRIP_H + GAP + n * ROW_H + (n - 1) * GAP + 4 - 1
    panel = poly_mask(-1, x1, y0, y1, right=6, right_dir="\\")
    weave_in(lay, panel)
    outline(lay, panel, "l")
    who = "SV1"
    # the place: a white strip, chamfered at the right, the name centred
    sy = y0 + 4
    strip = poly_mask(-1, x1 - 12, sy, sy + STRIP_H - 1, right=5, right_dir=">")
    fill(lay, strip, WHITE, INK, None, PANEL, open_edges="l")
    ty = caps_y(sy + 1, sy + STRIP_H - 2, "normal")
    with grab() as pt:
        text(lay, 6, ty, place, INK, SHADE, font="normal")
    chk(who + ": place", strip, pt, caps_rows(ty, "normal"), "l")
    y = sy + STRIP_H + GAP
    for lab, val in rows:
        tag = poly_mask(4, 58, y, y + ROW_H - 1, left=4, right=4, left_dir="<", right_dir=">")
        fill(lay, tag, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        ty = caps_y(y + 1, y + ROW_H - 2)
        with grab() as pl:
            text(lay, 31 - twidth(lab) // 2, ty, lab, WHITE, INK)
        chk(who + ": " + lab, tag, pl, caps_rows(ty))
        B.hchk(who + ": " + lab, tag, pl)
        face = poly_mask(60, x1 - 12, y, y + ROW_H - 1, left=4, right=4, left_dir="<", right_dir=">")
        fill(lay, face, WHITE, INK, None, PANEL)
        with grab() as pv:
            if lab == "PLAYER":
                name_text(lay, x1 - 19 - twidth(val), ty, Mon("x", val, 1, 1, 1, PLAYER.gender), False)
            elif val[0].isdigit():
                text(lay, x1 - 19 - twidth(val), digits_y(y + 1, y + ROW_H - 2), val, INK, SHADE)
            else:
                text(lay, x1 - 19 - twidth(val), ty, val, INK, SHADE)
        chk(who + ": " + lab + " value", face, pv, None if val[0].isdigit() else caps_rows(ty))
        apart(who + ": " + lab + " tag / value", tag, face)
        y += ROW_H + GAP


# ------------------------------------------------------------------ SV2 HUD block (owner's pick, 2026-12-26)
SV2_LINE, SV2_PAD, SV2_X1, SV2_TOP, SV2_LABEL_X = 12, 3, 122, 4, 6
SV2_VALUE_R = SV2_X1 - SB.POINT - 6        # values end here


def sv2_height(n):
    return SB.TOP_ROWS + SV2_PAD + n * SV2_LINE + SV2_PAD


def sv2_shape(lay, n, top=SV2_TOP):
    """The card without text: the place's white tier over a navy body, docked left, the right end slanted."""
    whole = poly_mask(-1, SV2_X1, top, top + sv2_height(n) - 1, right=SB.POINT, right_dir="\\")
    upper = {p for p in whole if p[1] <= top + SB.TOP_ROWS - 1}
    lower = {p for p in whole if p[1] >= top + SB.TOP_ROWS - 1}
    fill(lay, upper, WHITE, INK, None, PANEL, open_edges="l")
    fill(lay, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    for (x, y) in whole:
        if y == top + SB.TOP_ROWS - 1:
            lay.set(x, y, INK)
    return whole, upper, lower


def sv2_place_y(top=SV2_TOP):
    return caps_y(top + 1, top + SB.TOP_ROWS - 2)


def sv2_row_y(i, digits, top=SV2_TOP):
    """Text y of line i: caps centred on the line, or the digits' box for numbers."""
    y = top + SB.TOP_ROWS + SV2_PAD + i * SV2_LINE
    return digits_y(y, y + SV2_LINE - 1) if digits else caps_y(y, y + SV2_LINE - 1)


def sv2(lay, rows, place="Tosa Port", gender=None, top=SV2_TOP):
    whole, upper, lower = sv2_shape(lay, len(rows), top)
    who = "SV2"
    with grab() as pp:
        text(lay, SV2_LABEL_X, sv2_place_y(top), place, INK, SHADE)
    chk(who + ": place", upper, pp, caps_rows(sv2_place_y(top)), "l")
    sets = []
    for i, (lab, val) in enumerate(rows):
        digits = val[0].isdigit()
        with grab() as pl:
            text(lay, SV2_LABEL_X, sv2_row_y(i, False, top), lab, GOLD, INK)
        with grab() as pv:
            if lab == "PLAYER":
                name_text(lay, SV2_VALUE_R - twidth(val), sv2_row_y(i, False, top),
                          Mon("x", val, 1, 1, 1, gender or PLAYER.gender), True)
            else:
                text(lay, SV2_VALUE_R - twidth(val), sv2_row_y(i, digits, top), val, WHITE, INK)
        chk(who + ": " + lab, lower, pl, open_edges="l", centre=False)
        chk(who + ": " + lab + " value", lower, pv, open_edges="l", centre=False)
        apart(who + ": " + lab + " label / value", pl, pv)
        sets.append(pl | pv)
    chk(who + ": rows centred in the body", lower, set().union(*sets), open_edges="l")
    apart(who + ": rows", *sets)
    return whole


# ------------------------------------------------------------------ P1 cards
CARD_W, CARD_H, CARD_GX, CARD_GY, CARD_X0, CARD_Y0 = 116, 42, 4, 3, 2, 2


def raised(lay, m, selected):
    if selected:
        fill(lay, m, GOLD_LIGHT, GOLD_DARK, WHITE, GOLD)
    else:
        fill(lay, m, WHITE, INK, WHITE, PANEL)


# P3 (owner's pick 2026-12-26). Built with a 2 px gap and the top row a pixel higher than first mocked, so the
# bottom-right card clears the party message box (its frame starts at y 133) by 2 px.
P3_W, P3_H, P3_GX, P3_GY, P3_DROP, P3_POINT, P3_X0, P3_Y0 = 117, 36, 2, 2, 18, 6, 2, 1


def p3_xy(k):
    """Top-left of card k: left column 0 / 2 / 4, right column 1 / 3 / 5 half a card lower."""
    return P3_X0 + (k % 2) * (P3_W + P3_GX), P3_Y0 + (k // 2) * (P3_H + P3_GY) + (k % 2) * P3_DROP


def p3_mask(x0, y0):
    return poly_mask(x0, x0 + P3_W - 1, y0, y0 + P3_H - 1, left=P3_POINT, right=P3_POINT, left_dir="<",
                     right_dir=">")


def p3_geom():
    """Positions inside a card, from its top-left: the icon, then name (+ pill) / HP tag and bar / Lv and
    numbers, centred as a group. desc: where the word goes when the HP row is hidden (in place of the numbers)."""
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    nx, xr = 38, P3_W - 1 - 9
    l1, l3 = d - t + 1, db - dt + 1
    gh = l1 + 2 + TAG_H + 2 + l3
    gy = centre_y(1, P3_H - 2, 0, gh - 1)
    ry = gy + l1 + 2
    y3 = ry + TAG_H + 2
    return dict(icon_x=7, icon_t=2, icon_b=P3_H - 3, name_x=nx, name_y=gy - t, gy=gy, gh=gh, l1=l1,
                pill_dx=3, pill_y=centre_y(gy, gy + l1 - 1, 0, PILL_H - 1) + 1,
                tag_xr=nx + 10, tag_y=ry, bar_x=nx + 13, bar_y=ry + 1, bar_w=xr - nx - 13 - 1,
                lv_x=nx, lv_y=centre_y(y3, y3 + l3 - 1, dt, db), hp_r=xr, hp_y=centre_y(y3, y3 + l3 - 1, dt, db),
                y3=y3, l3=l3, desc_r=xr, desc_y=caps_y(y3, y3 + l3 - 1))


def card(out, lay, k, mon, selected, style="P1"):
    if style == "P3":       # staggered: the right column sits half a card lower; pointed ends
        x0, y0 = p3_xy(k)
        x1, y1 = x0 + P3_W - 1, y0 + P3_H - 1
        m = p3_mask(x0, y0)
        ix, nx0, xr0 = 7, 38, 9
    else:
        x0 = CARD_X0 + (k % 2) * (CARD_W + CARD_GX)
        y0 = CARD_Y0 + (k // 2) * (CARD_H + CARD_GY)
        x1, y1 = x0 + CARD_W - 1, y0 + CARD_H - 1
        m = rrect(x0, x1, y0, y1, 4)
        ix, nx0, xr0 = 4, 35, 5
    raised(lay, m, selected)
    who = "%s card %d" % (style, k)
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    with grab() as pi:
        place_icon(out, mon, x0 + ix, y0 + 2, y1 - 2, m, who)
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    nx = x0 + nx0
    xr = x1 - xr0
    l1 = d - t + 1                              # name: caps + descender
    l3 = db - dt + 1                            # Lv / numbers
    gh = l1 + 2 + TAG_H + 2 + l3
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    with grab() as pn:
        end = name_text(lay, nx, gy - t, mon, False)
    ppill = set()
    if st:
        with grab() as ppill:
            status_pill(lay, end + 3, centre_y(gy, gy + l1 - 1, 0, PILL_H - 1) + 1, st)
    ry = gy + l1 + 2
    with grab() as pb:
        hp_bar(lay, nx + 13, ry + 1, mon, xr - nx - 13 - 1)
    with grab() as ptag:
        hp_tag(lay, nx + 10, ry, st)
    y3 = ry + TAG_H + 2
    with grab() as plv:
        text(lay, nx, centre_y(y3, y3 + l3 - 1, dt, db), lv_str(mon), INK, SHADE)
    s = "%d/%d" % (mon.hp, mon.maxhp)
    with grab() as pnum:
        text(lay, xr - twidth(s), centre_y(y3, y3 + l3 - 1, dt, db), s, INK, SHADE)
    wx = xr - twidth(B.HP_WORST)
    pworst = {(x, y) for x in range(wx, xr) for y in range(y3, y3 + l3)}
    apart(who + ": Lv / widest numbers", plv, pworst)
    apart(who + ": name + status", pn, ppill)
    grp = pn | pb | ptag | plv | ppill | pnum
    chk(who + ": text group", m, grp, (gy, gy + gh - 1))
    apart(who + ": icon / name / bar / tag / Lv / pill / numbers", pi, pn, pb, ptag, plv, ppill, pnum)
    return m


def party_p1(cursor=1):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    bg = L()
    B.weave(bg)
    out.alpha_composite(bg.im)
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    cards = [card(icons, ui, k, mon, cursor == k) for k, mon in enumerate(PARTY)]
    apart("P1 cards", *cards)
    msg_box(ui, 2, 174, 139, 158, ["Choose a POKéMON."], "P1 prompt")
    hint_tab(ui, 180, 143, "B", "CANCEL", 237, who="P1 CANCEL")
    out.alpha_composite(ui.im)
    out.alpha_composite(icons)
    return out.convert("RGB")


def party_p3(cursor=1):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    bg = L()
    B.weave(bg)
    out.alpha_composite(bg.im)
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    cards = [card(icons, ui, k, mon, cursor == k, "P3") for k, mon in enumerate(PARTY)]
    apart("P3 cards", *cards)
    msg_box(ui, 2, 174, 139, 158, ["Choose a POKéMON."], "P3 prompt")
    hint_tab(ui, 180, 143, "B", "CANCEL", 237, who="P3 CANCEL")
    out.alpha_composite(ui.im)
    out.alpha_composite(icons)
    return out.convert("RGB")


# ------------------------------------------------------------------ P2 slim rails
RAIL_H, RAIL_PITCH, RAIL_Y0, RAIL_X0, RAIL_X1 = 22, 23, 1, 34, 237


def rail(out, lay, k, mon, selected):
    """The icon stands on the backdrop at the left; the rail holds name, status, Lv and numbers on one line
    over a long HP bar."""
    y0 = RAIL_Y0 + k * RAIL_PITCH
    y1 = y0 + RAIL_H - 1
    m = rrect(RAIL_X0, RAIL_X1, y0, y1, 4)
    if selected:
        fill(lay, m, GOLD_LIGHT, GOLD_DARK, WHITE, GOLD)
    else:
        fill(lay, m, WHITE, INK, WHITE, PANEL)
    who = "P2 rail %d" % k
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    slot = {(x, y) for x in range(-1, RAIL_X0 - 1) for y in range(y0 - 4, y1 + 5)}   # the icon's column
    with grab() as pi:
        place_icon(out, mon, 2, y0 - 3, y1 + 3, slot, who)
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    top_h = max(PILL_H, d - t + 2)
    gh = top_h + 1 + TAG_H
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    ny = gy + (PILL_H - (b - t + 1)) // 2 + 1 - t
    nx = RAIL_X0 + 7
    xr = RAIL_X1 - 7
    with grab() as pn:
        end = name_text(lay, nx, ny, mon, False)
    ppill = set()
    if st:
        with grab() as ppill:
            status_pill(lay, end + 3, gy, st)
    s = "%d/%d" % (mon.hp, mon.maxhp)
    with grab() as pnum:
        text(lay, xr - twidth(s), centre_y(gy, gy + top_h - 1, dt, db), s, INK, SHADE)
    lvr = xr - twidth(B.HP_WORST) - 8
    with grab() as plv:
        text(lay, lvr - twidth(lv_str(mon)), ny, lv_str(mon), INK, SHADE)
    ry = gy + top_h + 1
    with grab() as ptag:
        hp_tag(lay, nx + 10, ry, st)
    with grab() as pb:
        hp_bar(lay, nx + 13, ry + 1, mon, xr - nx - 13 - 1)
    wx = xr - twidth(B.HP_WORST)
    pworst = {(x, y) for x in range(wx, xr) for y in range(gy, gy + top_h)}
    apart(who + ": Lv / widest numbers", plv, pworst)
    grp = pn | ppill | plv | ptag | pb | pnum
    chk(who + ": text group", m, grp, (gy, gy + gh - 1))
    apart(who + ": name / pill / Lv / numbers / tag / bar", pn, ppill, plv, pnum, ptag, pb)
    return m


def party_p2(cursor=1):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    bg = L()
    B.weave(bg)
    out.alpha_composite(bg.im)
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    rails = [rail(icons, ui, k, mon, cursor == k) for k, mon in enumerate(PARTY)]
    apart("P2 rails", *rails)
    msg_box(ui, 2, 174, 140, 158, ["Choose a POKéMON."], "P2 prompt")
    hint_tab(ui, 180, 143, "B", "CANCEL", 237, who="P2 CANCEL")
    out.alpha_composite(ui.im)
    out.alpha_composite(icons)
    return out.convert("RGB")


def main(out):
    os.makedirs(out, exist_ok=True)
    frames = {
        "save_now": None,
        "save_sv1": save_field(sv1),
        "save_sv1_nodex": save_field(sv1, [r for r in SAVE_ROWS if r[0] != "POKéDEX"]),
        "save_sv2": save_field(sv2),
        "save_sv2_nodex": save_field(sv2, [r for r in SAVE_ROWS if r[0] != "POKéDEX"]),
        "party_p1": party_p1(1),
        "party_p2": party_p2(1),
        "party_p3": party_p3(1),
        "summary_now": B.summary_page("INFO"),
    }
    for k, im in frames.items():
        if im is not None:
            up(im.convert("RGB")).save(os.path.join(out, k + ".png"))
    bad = [ck for ck in CHECKS if not ck["ok"]]
    names = {ck["name"] for ck in CHECKS}
    json.dump({"checks": len(CHECKS), "distinct": len(names), "failing": bad},
              open(os.path.join(out, "notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(CHECKS), "distinct:", len(names), "failing:", len(bad))
    for f in bad:
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "out_save_party")
