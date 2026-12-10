"""
Pokétopia Pass: SYMBOLS -> STAMPS mockups (design review). usage: mock_stamps.py OUT_DIR

Builds on mock_pass.py (same book, map and PASS spreads); only the stamp art and the STAMPS spread change.
Look A: facility ink stamp, gold = + gold foil seal.  Look B: slate ink stamp, gold = gold ink + star rule.
"""
import os
import sys

UI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, UI)
from PIL import Image  # noqa: E402
import mock_pass as M  # noqa: E402
import stamp_art as SA  # noqa: E402
from mock_pass import (P, K, Canvas, rounded_box, draw_text, text_width, header_pill, cap_pill, field_label,  # noqa: E402
                       page_no, CELLS, CELL_W, CELL_H, LPAGE, RPAGE, INK, WHITE, PAPER, PAPER_SHADE, PAPER_DARK,
                       LEATHER, PRINT)

NAMES = {"spire": "Summit Stamp", "club": "Groove Stamp", "garden": "Bloom Stamp", "market": "Spice Stamp",
         "factory": "Knowledge Stamp", "dungeon": "Brave Stamp"}
LOOK = "B"   # approved 2026-12-09


def stamp_pos(i, key):
    x, y = CELLS[i]
    nx, ny = SA.NUDGE[key]
    return x + 1 + nx, y + 1 + ny


def spread_stamps(cv, objs, d, cursor, pop=1.0):
    lx0, lx1 = LPAGE
    header_pill(cv, lx0 + 3, 12, lx1 - lx0 - 7, "stamp", LEATHER, "STAMPS")
    for i, f in enumerate(P.FACILITIES):
        k = f["key"]
        st = d["symbols"][k]
        sx, sy = stamp_pos(i, k)
        # no hover pop: scaling breaks the 1 px ink rules; the brackets mark the cursor
        objs.append(("stamp", SA.render(k, st or "none", LOOK), sx, sy))
        if st == "gold" and LOOK == "A":
            objs.append(("seal", SA.seal(15), sx + 44 - 12, sy - 4))
    cx, cy = CELLS[cursor]
    objs.append(("brackets", P.brackets(CELL_W + 4, CELL_H + 4), cx - 2, cy - 2))

    # right page: the hovered stamp
    rx0, rx1 = RPAGE
    f = P.FACILITIES[cursor]
    k = f["key"]
    st = d["symbols"][k]
    font = "normal" if text_width(f["name"]) <= rx1 - rx0 - 31 else "narrow"
    header_pill(cv, rx0 + 4, 12, rx1 - rx0 - 8, k, LEATHER, f["name"], font)
    mx = (rx0 + rx1) // 2 + 1 - 22
    objs.append(("big", SA.render(k, st or "none", LOOK), mx, 29))
    if st == "gold" and LOOK == "A":
        objs.append(("seal", SA.seal(15), mx + 44 - 12, 29 - 4))
    nm = NAMES[k] if st else "???"
    draw_text(cv, (rx0 + rx1) // 2 + 1 - text_width(nm, "narrow") // 2, 64, nm, INK if st else PAPER_DARK,
              PAPER_SHADE if st else None, font="narrow")
    rows = (("silver", "Beat the Brain"), ("gold", "Win a rematch"))
    for j, (grade, how) in enumerate(rows):
        y = 84 + j * 20
        have = st == "gold" or (st == "silver" and grade == "silver")
        rounded_box(cv, rx0 + 6, y, rx1 - rx0 - 11, 17, 4, PAPER, INK, WHITE, PAPER_SHADE)
        if grade == "gold" and LOOK == "A":
            objs.append(("mini", SA.seal(11) if have else faint_seal(11), rx0 + 12, y + 3))
        else:
            objs.append(("mini", SA.rubber_stamp(k, grade if have else "none", LOOK), rx0 + 11, y + 3))
        draw_text(cv, rx0 + 30, y, how, LEATHER if have else INK, PRINT if have else PAPER_SHADE, font="narrow")
    cap_pill(cv, rx0 + 6, 124, rx1 - rx0 - 11, 17, "brain")
    draw_text(cv, rx0 + 30, 124, f["brain"], INK, PAPER_SHADE, font="narrow")
    page_no(cv, "L", 5)
    page_no(cv, "R", 6)


def faint_seal(size):
    s = SA.seal(size)
    px = s.load()
    for y in range(size):
        for x in range(size):
            if px[x, y][3]:
                px[x, y] = M.snap(SA.FAINT) + (255,) if (x + y) % 2 == 0 or x in (0, size - 1) else (0, 0, 0, 0)
    return s


def map_details(cv, objs, d, key):
    """Replace the coin pair in the MAP details with stamp + seal."""
    rx0, rx1 = RPAGE
    y = 72
    st = d["symbols"][key]
    # wipe the medals the base spread queued
    objs[:] = [o for o in objs if o[0] != "coin"]
    objs.append(("mini", SA.render(key, st or "none", LOOK, w=26, h=20, label=False), rx0 + 31, y + 5))
    if LOOK == "A":
        objs.append(("mini", SA.seal(15) if st == "gold" else faint_seal(15), rx0 + 63, y + 8))
    else:
        objs.append(("mini", SA.render(key, "gold" if st == "gold" else "none", "B", w=26, h=20, label=False),
                     rx0 + 61, y + 5))


_base_map = M.spread_map


def spread_map(cv, mcv, objs, d, cursor):
    _base_map(cv, mcv, objs, d, cursor)
    key = M.ORDER[cursor]
    if key in P.FAC:
        map_details(cv, objs, d, key)


def install():
    M.SPREADS["stamp"] = spread_stamps
    M.SPREADS["map"] = spread_map
    P.TABS[2] = ("stamp", "STAMPS", "red")


def stamp_pop(spr, s):
    w, h = spr.size
    n, m = max(1, round(w * s)), max(1, round(h * s))
    return spr.resize((n, m), Image.NEAREST), (w - n) // 2, (h - m) // 2


def thud_frames(d, i=0):
    """New stamp: the first time you open STAMPS after earning one, it is stamped onto the page."""
    k = P.FACILITIES[i]["key"]
    before = dict(d, symbols=dict(d["symbols"], **{k: None}))
    frames = []
    seq = [None] * 6 + [1.7, 1.45, 1.2, 0.94, 1.0, 1.0, 1.0] + [1.0] * 20
    shake = [0] * 9 + [1, -1, 0] + [0] * 30
    for f, s in enumerate(seq):
        if s is None:
            frames.append(M.render("stamp", i, before, pop=False))
            continue
        base = M.render("stamp", i, before, pop=False)
        spr = SA.render(k, d["symbols"][k], LOOK)
        sx, sy = stamp_pos(i, k)
        im, ox, oy = stamp_pop(spr, s)
        if s > 1.0:
            im = M.fade_rgba(im, min(0.7, (s - 1.0) * 1.2))
        base.alpha_composite(im, (sx + ox, sy + oy + shake[f]))
        if f >= 12 and d["symbols"][k] == "gold" and LOOK == "A":
            base.alpha_composite(SA.seal(15), (sx + 44 - 12, sy - 4))
        frames.append(base)
    return frames


def main(out):
    global LOOK
    os.makedirs(out, exist_ok=True)
    install()
    LOOK = "A"
    shots = [
        ("A_stamps_spire.png", M.render("stamp", 0)),
        ("A_stamps_club.png", M.render("stamp", 1)),
        ("A_stamps_garden.png", M.render("stamp", 2)),
        ("A_stamps_fresh.png", M.render("stamp", 0, M.FRESH)),
        ("A_map_spire.png", M.render("map", 1)),
        ("A_map_club.png", M.render("map", 2)),
    ]
    LOOK = "B"
    shots += [
        ("B_stamps_spire.png", M.render("stamp", 0)),
        ("B_stamps_club.png", M.render("stamp", 1)),
        ("B_map_spire.png", M.render("map", 1)),
    ]
    LOOK = "A"
    for name, im in shots:
        M.save3(im, os.path.join(out, name))
    # stamp sheet (x3): looks A / B x silver / gold, unearned
    keys = [f["key"] for f in P.FACILITIES]
    paper = P.pass_palette()[P.PAPER]
    rows = []
    for look in "AB":
        for grade in ("silver", "gold"):
            rows.append((look, grade))
    rows.append(("A", "none"))
    sh = Image.new("RGBA", (6 * 52 + 4, len(rows) * 44 + 4), paper + (255,))
    for r, (look, grade) in enumerate(rows):
        for c, k in enumerate(keys):
            x, y = 4 + c * 52, 6 + r * 44
            sh.alpha_composite(SA.render(k, grade, look), (x, y))
            if look == "A" and grade == "gold":
                sh.alpha_composite(SA.seal(15), (x + 44 - 12, y - 4))
    sh.resize((sh.width * 3, sh.height * 3), Image.NEAREST).save(os.path.join(out, "stamp_sheet.png"))
    # new-stamp thud
    data = dict(M.SAVE, symbols=dict(M.SAVE["symbols"], club="gold"))
    fr = thud_frames(data, 1)
    M.gif(fr, os.path.join(out, "A_new_stamp_x3.gif"), [33] * (len(fr) - 1) + [900], scale=3)
    print("ok", len(fr))


if __name__ == "__main__":
    main(sys.argv[1])
