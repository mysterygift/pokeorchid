"""
U1h: export the save card SV2 (mock_save_party_bw2.sv2, the owner's pick 2026-12-26) to game assets.

The card is the field HUD's place box grown downwards: the place on its white tier over a navy body holding
PLAYER / BADGES / POKéDEX / TIME (gold labels, white values, the player's name in its dark-background gender
colour). Like the place box it is OBJ art in start_obj.pal (export_start_bw2.PAL): the ROM draws the card
(4 lines, or 3 before the Pokédex) into a canvas, prints the text, and copies the canvas to 64x32 sprites.
The card is stored as rows, not pixels: each row is one colour from the left edge up to two end pixels (the
slanted right end), which rebuilds both cards exactly in under 500 bytes.

Writes:
  src/data/save_card_bw2.h   the two cards' rows, layout numbers and the name colours

--check DIR rebuilds the card the way start_menu.c does (art, then text at the exported positions) and compares
it with the mockup pixel for pixel; every map name must fit the white tier.

usage: export_save_bw2.py [--check DIR]
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import L, INK, WHITE, SHADE, GOLD, twidth, text, NAME_DARK_BG, edge_of  # noqa: E402
import mock_start_bw2 as SB  # noqa: E402
import mock_save_party_bw2 as M  # noqa: E402
import export_start_bw2 as ES  # noqa: E402
from PIL import Image, ImageChops  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
HEADER = os.path.join(ROOT, "src", "data", "save_card_bw2.h")
SECTIONS = os.path.join(ROOT, "src", "data", "region_map", "region_map_sections.json")

W_CARD = 128                       # two 64x32 sprites across
SLOT_H = 72                        # rows per card in the working sheet
END = 2                            # end pixels stored per row
LINES = (4, 3)
NAME_ROW = 0
ROWS = [("PLAYER", "JAXSON"), ("BADGES", "8"), ("POKéDEX", "386"), ("TIME", "999:59")]


def rgb555(c):
    return (c[0] >> 3) | ((c[1] >> 3) << 5) | ((c[2] >> 3) << 10)


def card_art():
    sheet = Image.new("P", (W_CARD, SLOT_H * len(LINES)), 0)
    for k, n in enumerate(LINES):
        lay = L()
        M.sv2_shape(lay, n, top=0)
        px = lay.im.load()
        for y in range(M.sv2_height(n)):
            for x in range(W_CARD):
                r, g, b, a = px[x, y]
                if a:
                    sheet.putpixel((x, k * SLOT_H + y), ES.PAL.index((r, g, b)))
    return sheet


def card_rows(sheet):
    """Per card, per row: (fill colour, x of the first end pixel, end pixel 1, end pixel 2)."""
    out = []
    for k, n in enumerate(LINES):
        rows = []
        for y in range(M.sv2_height(n)):
            px = [sheet.getpixel((x, k * SLOT_H + y)) for x in range(W_CARD)]
            b = max(x for x in range(W_CARD) if px[x])
            rows.append((px[0], b + 1 - END) + tuple(px[b + 1 - END:b + 1]))
        out.append(rows)
    return out


def from_rows(cards):
    """The sheet the ROM draws from the rows (start_menu.c OrchidSaveCard_Draw)."""
    sheet = Image.new("P", (W_CARD, SLOT_H * len(LINES)), 0)
    for k, rows in enumerate(cards):
        for y, (col, xe, e1, e2) in enumerate(rows):
            for x in range(xe):
                sheet.putpixel((x, k * SLOT_H + y), col)
            sheet.putpixel((xe, k * SLOT_H + y), e1)
            sheet.putpixel((xe + 1, k * SLOT_H + y), e2)
    return sheet


def check(sheet, out_dir):
    ok = True
    for k, n in enumerate(LINES):
        rows = ROWS[:2] + ROWS[3:] if n == 3 else ROWS
        for gender in ("M", "F"):
            mock = L()
            M.sv2(mock, rows, place="South Tosa Reserve", gender=gender, top=0)
            game = L()
            art = sheet.crop((0, k * SLOT_H, W_CARD, k * SLOT_H + SLOT_H)).convert("RGBA")
            ap = art.load()
            rgba = art.copy()
            for y in range(SLOT_H):
                for x in range(W_CARD):
                    i = sheet.getpixel((x, k * SLOT_H + y))
                    rgba.putpixel((x, y), ES.PAL[i] + (255,) if i else (0, 0, 0, 0))
            game.im.alpha_composite(rgba, (0, 0))
            text(game, M.SV2_LABEL_X, M.sv2_place_y(0), "South Tosa Reserve", INK, SHADE)
            for i, (lab, val) in enumerate(rows):
                text(game, M.SV2_LABEL_X, M.sv2_row_y(i, False, 0), lab, GOLD, INK)
                if lab == "PLAYER":
                    text(game, M.SV2_VALUE_R - twidth(val), M.sv2_row_y(i, False, 0), val, NAME_DARK_BG[gender], INK)
                else:
                    text(game, M.SV2_VALUE_R - twidth(val), M.sv2_row_y(i, val[0].isdigit(), 0), val, WHITE, INK)
            a = mock.im.crop((0, 0, W_CARD, SLOT_H))
            b = game.im.crop((0, 0, W_CARD, SLOT_H))
            same = ImageChops.difference(a, b).getbbox() is None
            print("  card %d lines %s  %s" % (n, gender, "PASS" if same else "FAIL"))
            ok &= same
            if out_dir:
                b.save(os.path.join(out_dir, "card%d_%s.png" % (n, gender)))
    # every place name fits the white tier with the spacing rule's clearance
    lay = L()
    _, upper, _ = M.sv2_shape(lay, 4, top=0)
    inner = upper - edge_of(upper, "l")
    room = min(max(x for (x, y) in inner if y == yy) for yy in range(2, SB.TOP_ROWS - 2)) - 1
    names = sorted({s["name"] for s in json.load(open(SECTIONS))["map_sections"] if s.get("name")},
                   key=lambda s: -twidth(s))
    widest = names[0]
    fits = M.SV2_LABEL_X + twidth(widest) <= room
    print("  widest place %r: %d px, room %d  %s" % (widest, twidth(widest), room - M.SV2_LABEL_X,
                                                     "PASS" if fits else "FAIL"))
    return ok and fits


def write_header(cards):
    a = []
    a.append("// GENERATED by dev_scripts/orchid_ui/export_save_bw2.py - do not edit by hand.")
    a.append("// Save card SV2 (mock_save_party_bw2.sv2): drawn in start_obj.pal colours, text printed by start_menu.c.")
    a.append("#ifndef GUARD_DATA_SAVE_CARD_BW2_H")
    a.append("#define GUARD_DATA_SAVE_CARD_BW2_H")
    a.append("")
    a.append("#define OSV_W            %d   // canvas width: two 64x32 sprites" % W_CARD)
    a.append("#define OSV_H_4          %d" % M.sv2_height(4))
    a.append("#define OSV_H_3          %d" % M.sv2_height(3))
    a.append("#define OSV_TOP          %d   // screen y of the card, as the HUD's place box" % M.SV2_TOP)
    a.append("#define OSV_TEXT_X       %d   // the place and the labels" % M.SV2_LABEL_X)
    a.append("#define OSV_VALUE_R      %d   // values end here" % M.SV2_VALUE_R)
    a.append("#define OSV_PLACE_Y      %d" % M.sv2_place_y(0))
    a.append("static const u8 sOsvRowY[4] = {%s};        // caps" % ", ".join(str(M.sv2_row_y(i, False, 0)) for i in range(4)))
    a.append("static const u8 sOsvRowDigitsY[4] = {%s};  // numbers" % ", ".join(str(M.sv2_row_y(i, True, 0)) for i in range(4)))
    a.append("#define OSV_NAME_MALE    0x%04X  // name colours on navy (mock_battle_bw2.NAME_DARK_BG)" % rgb555(NAME_DARK_BG["M"]))
    a.append("#define OSV_NAME_FEMALE  0x%04X" % rgb555(NAME_DARK_BG["F"]))
    for n, rows in zip(LINES, cards):
        a.append("// %d-line card, per row: fill colour, x of the two end pixels, end pixel 1, end pixel 2" % n)
        a.append("static const u8 sOsvRows%d[OSV_H_%d][4] =" % (n, n))
        a.append("{")
        for i in range(0, len(rows), 6):
            a.append("    " + " ".join("{%d, %d, %d, %d}," % r for r in rows[i:i + 6]))
        a.append("};")
    a.append("")
    a.append("#endif // GUARD_DATA_SAVE_CARD_BW2_H")
    open(HEADER, "w").write("\n".join(a) + "\n")


def main(check_dir=None):
    cards = card_rows(card_art())
    sheet = from_rows(cards)               # what the ROM draws
    if check_dir:
        os.makedirs(check_dir, exist_ok=True)
    print("check: the card rebuilt from the exported art and positions vs the mock")
    if not check(sheet, check_dir):
        print("NOT WRITTEN")
        sys.exit(1)
    if check_dir:
        return
    write_header(cards)
    print("wrote %s (%d rows, %d bytes of card)" % (os.path.relpath(HEADER, ROOT), sum(len(r) for r in cards),
                                                  4 * sum(len(r) for r in cards)))


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "--check":
        main(sys.argv[2])
    else:
        main()
