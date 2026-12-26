"""
U1a: export the approved BW2 healthboxes (look V3 Two-tier, status S1 pill; mock_battle_bw2.py) to game assets.

Writes (repo root):
  graphics/battle_interface/orchid_healthbox_{player,opponent,doubles_player,doubles_opponent,safari,park}.png
        136x32 OBJ art (2x 64x32 + an 8x32 tail), stored 64x72 in tile order (left half, right half, then the
        tail's 4 tiles on the last tile row), shared healthbox palette, no text: the C side draws the
        name, Lv, caught ball, HP numbers, EXP fill and the Safari count into the tiles.
  graphics/battle_interface/orchid_healthbar.png      64x8 OBJ strip (2x 32x8): gold HP tag + empty bar
  graphics/battle_interface/orchid_status_pills.png   32x16 frames, one S1 pill per enum OrchidStatusIcon
  src/data/battle_orchid_hb.h                          generated layout constants

Every position is the mockup's (same formulas), so the spacing checks there hold in the game.
usage: export_battle_bw2.py [--check OUT_DIR]   (--check also writes previews with sample text)
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             TROUGH, TROUGH_HI, HP, EXP1, EXP2, poly_mask, fill, caps_y, caps_rows, digits_y,
                             centre_y, twidth, BAR_H, TAG_H)
from PIL import Image  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)  # noqa: E731
BOX_W, BOX_H = 136, 32

B.MINI.setdefault("K", ["X.X", "X.X", "XX.", "X.X", "X.X"])

# ------------------------------------------------------------------ palettes
MALE, MALE_SH = B.NAME_LIGHT_BG["M"]
FEMALE, FEMALE_SH = B.NAME_LIGHT_BG["F"]
SAFARI_TOP, SAFARI_DOT = B.BALL_TOP["safari"]
PARK_TOP, PARK_DOT = B.BALL_TOP["park"]
HB_PAL = [(0, 0, 0), INK, WHITE, PANEL, SHADE, NAVY, NAVY_LIGHT, NAVY_DARK, MALE, MALE_SH, FEMALE, FEMALE_SH,
          EXP1, EXP2, SAFARI_TOP, SAFARI_DOT]
HB_PAL_PARK = HB_PAL[:14] + [PARK_TOP, PARK_DOT]
HB_IDX = {"INK": 1, "WHITE": 2, "PANEL": 3, "SHADE": 4, "NAVY": 5, "NAVY_LIGHT": 6, "NAVY_DARK": 7,
          "MALE": 8, "MALE_SHADOW": 9, "FEMALE": 10, "FEMALE_SHADOW": 11, "EXP1": 12, "EXP2": 13}
BAR_PAL = [(0, 0, 0), INK, TROUGH, TROUGH_HI, HP["g"][0], HP["g"][1], HP["y"][0], HP["y"][1], HP["r"][0], HP["r"][1],
           GOLD, GOLD_DARK] + [(0, 0, 0)] * 4
BAR_IDX = {"INK": 1, "TROUGH": 2, "TROUGH_HI": 3, "G1": 4, "G2": 5, "Y1": 6, "Y2": 7, "R1": 8, "R2": 9}
# today's status palette (graphics/interface/orchid_status_icons.png), kept so the pills share it
STATUS_PAL = [(0, 0, 0), INK, WHITE, (192, 96, 192), (128, 48, 136), (184, 176, 24), (128, 112, 8), (160, 160, 136),
              (104, 104, 88), (120, 168, 224), (64, 104, 168), (232, 112, 80), (168, 56, 40), (184, 40, 40),
              (112, 16, 32), (144, 56, 160)]
# enum OrchidStatusIcon order; TOX's dark row is PSN's dark (the palette is full), PKRS as today's icon
PILLS = [("PSN", 3, 4), ("TOX", 15, 4), ("PAR", 5, 6), ("SLP", 7, 8), ("BRN", 11, 12), ("FRZ", 9, 10),
         ("FRB", 9, 10), ("FNT", 13, 14), ("PKRS", 3, 4)]


def to_indexed(im, pal, what):
    lut = {tuple(c): i for i, c in enumerate(pal) if i}
    out = Image.new("P", im.size, 0)
    src, dst = im.load(), out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            r, g, b, a = src[x, y]
            if a:
                if (r, g, b) not in lut:
                    raise SystemExit("%s: colour %s at %d,%d not in the palette" % (what, (r, g, b), x, y))
                dst[x, y] = lut[(r, g, b)]
    flat = [v for c in pal for v in c]
    out.putpalette(flat + [0] * (768 - len(flat)))
    return out


def stacked(im):
    """136x32 -> 64x72 in OBJ tile order: left 64x32, right 64x32, then the tail's 4 tiles on row 8."""
    out = Image.new(im.mode, (64, 72), 0)
    if im.mode == "P":
        out.putpalette(im.getpalette())
    out.paste(im.crop((0, 0, 64, 32)), (0, 0))
    out.paste(im.crop((64, 0, 128, 32)), (0, 32))
    for t in range(4):
        out.paste(im.crop((128, 8 * t, 136, 8 * t + 8)), (8 * t, 64))
    return out


def save(im, path):
    im.save(path, transparency=0)
    print("wrote", os.path.relpath(path, ROOT))


# ------------------------------------------------------------------ geometry (mock_battle_bw2.v3 / compact / safari_box)
def two_tier(lay, x_lo, x_hi, top, opp):
    if opp:
        whole = poly_mask(x_lo, x_hi, top, top + 25, right=11, right_dir=">")
    else:
        whole = poly_mask(x_lo, x_hi, top, top + 25, left=11, left_dir="<")
    oe = "l" if opp else "r"
    upper = {p for p in whole if p[1] <= top + 13}
    lower = {p for p in whole if p[1] >= top + 13}
    fill(lay, upper, WHITE, INK, None, PANEL, open_edges=oe)
    fill(lay, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges=oe)
    for (x, y) in whole:
        if y == top + 13:
            lay.set(x, y, INK)
    return whole, upper, lower


LV100 = twidth("\x01100")
PILL_MAX = max(B.mini_w(s) + 6 for s, _, _ in PILLS)


def layout(kind):
    """Box screen rect + every position the C side needs, in box-local px."""
    opp = kind in ("opp", "dopp")
    if kind == "opp":
        bx, by, x_lo, x_hi, top = 0, 11, -1, 134, 11
    elif kind == "plr":
        bx, by, x_lo, x_hi, top = 106, 111 - 4 - 1 - 26 + 1, 106, W, None
        top = by
    elif kind == "dopp":
        bx, by, x_lo, x_hi, top = 0, B.DBL_OPP_TOPS[0], -1, B.DBL_OPP_X1, B.DBL_OPP_TOPS[0]
    elif kind == "dplr":
        bx, by, x_lo, x_hi, top = B.DBL_PLR_X0, B.DBL_PLR_TOPS[0], B.DBL_PLR_X0, W, B.DBL_PLR_TOPS[0]
    else:  # safari / park
        bx, by, x_lo, x_hi, top = 106, 85, 106, W, 85
    d = dict(kind=kind, bx=bx, by=by, x_lo=x_lo, x_hi=x_hi, top=top, opp=opp)
    ny = caps_y(top + 1, top + 12)
    if kind in ("safari", "park"):
        d.update(label_x=x_lo + 18, label_y=ny, ball_x=x_lo + 22, ball_y=centre_y(top + 14, top + 24, 0, 6),
                 count_right=W - 8, count_y=digits_y(top + 14, top + 24))
        return d
    nx, lv_xr = (6, x_hi - 18) if opp else (x_lo + 18, W - 6)
    xr = x_hi - 16 if opp else W - 8
    bar_x = xr - 49
    bar_y = centre_y(top + 14, top + 24, 0, BAR_H - 1)
    tag_xr = bar_x - 3
    tag_x = tag_xr - B.tag_w() + 1
    tag_y = centre_y(top + 14, top + 24, 0, TAG_H - 1)
    ct, cb = caps_rows(ny)
    d.update(name_x=nx, name_y=ny, lv_right=lv_xr, lv_y=ny, ball_dx=10, ball_y=(ct + cb + 1) // 2 - 3,
             pill_dx=3, pill_y=(ct + cb + 1) // 2 - B.PILL_H // 2, bar_x=bar_x, bar_y=bar_y, tag_x=tag_x, tag_y=tag_y)
    # room for the name: name + 3 + widest pill + 3 must end before the ball of a caught Lv100
    lvx = lv_xr - LV100
    d["name_max"] = (lvx - 10 - 3) - 3 - PILL_MAX - 3 - nx
    if not opp:
        d.update(num_right=tag_x - 4, num_y=digits_y(top + 14, top + 24))
    if kind == "plr":
        ex0 = x_lo + 26
        d.update(exp_frame=ex0, exp_y=top + 27, exp_x=ex0 + 1, exp_w=W - 2 - ex0)
    return d


def box_art(d, pal_kind="safari", sample=None):
    """The box in screen coordinates, cropped to its 136x32 sprite rect. sample = mock Mon for previews."""
    lay = L()
    whole, upper, lower = two_tier(lay, d["x_lo"], d["x_hi"], d["top"], d["opp"])
    if d["kind"] in ("safari", "park"):
        label = "SAFARI BALLS" if d["kind"] == "safari" else "PARK BALLS"
        B.text(lay, d["label_x"], d["label_y"], label, INK, SHADE)
        B.ball_icon(lay, d["ball_x"], d["ball_y"], d["kind"])
        if sample is not None:
            s = "Left: %d" % sample
            B.text(lay, d["count_right"] - twidth(s), d["count_y"], s, WHITE, INK)
    if d["kind"] == "plr":
        lay.rect(d["exp_frame"], d["exp_y"], W - 1, d["exp_y"] + 3, INK)
        lay.rect(d["exp_frame"] + 1, d["exp_y"] + 1, W - 1, d["exp_y"] + 2, NAVY_DARK)
    if sample is not None and d["kind"] not in ("safari", "park"):
        m = sample
        end = B.name_text(lay, d["name_x"], d["name_y"], m, False)
        lvx = d["lv_right"] - twidth(B.lv_str(m))
        B.text(lay, lvx, d["lv_y"], B.lv_str(m), INK, SHADE)
        if m.caught:
            B.caught(lay, lvx - d["ball_dx"], d["ball_y"])
        if m.status:
            B.status_pill(lay, end + d["pill_dx"], d["pill_y"], m.status)
        B.hp_bar(lay, d["bar_x"], d["bar_y"], m)
        B.hp_tag(lay, d["tag_x"] + B.tag_w() - 1, d["tag_y"])
        if not d["opp"]:
            s = "%d/%d" % (m.hp, m.maxhp)
            B.text(lay, d["num_right"] - twidth(s), d["num_y"], s, WHITE, INK)
        if d["kind"] == "plr":
            B.exp_bar(lay, d["exp_frame"], d["exp_y"], m)
    crop = Image.new("RGBA", (BOX_W, BOX_H), (0, 0, 0, 0))
    crop.alpha_composite(lay.im.crop((d["bx"], d["by"], min(W, d["bx"] + BOX_W), d["by"] + BOX_H)), (0, 0))
    return crop


def bar_art():
    """64x8: gold HP tag at x 0..10 (rows 0..6), empty bar outline at x 13..62 (rows 1..5)."""
    lay = L(64, 8)
    tw = B.tag_w()
    B.hp_tag(lay, tw - 1, 0)
    lay.rect(tw + 2, 1, tw + 2 + 49, 5, INK)
    lay.rect(tw + 3, 2, tw + 2 + 48, 4, TROUGH)
    lay.hline(tw + 3, tw + 2 + 48, 2, TROUGH_HI)
    return lay.im, dict(bar_x=tw + 2, bar_y=1)


def pill_sheet():
    im = Image.new("RGBA", (32, 16 * len(PILLS)), (0, 0, 0, 0))
    lay = L(32, 16 * len(PILLS))
    for k, (s, face, dark) in enumerate(PILLS):
        y = 16 * k
        w = B.mini_w(s) + 6
        f, dk = STATUS_PAL[face], STATUS_PAL[dark]
        lay.hline(1, w - 2, y, INK)
        lay.hline(1, w - 2, y + 8, INK)
        for yy in range(1, 8):
            lay.set(0, y + yy, INK)
            lay.set(w - 1, y + yy, INK)
            lay.hline(1, w - 2, y + yy, f)
        lay.hline(1, w - 2, y + 7, dk)
        B.mini(lay, 3, y + 2, s, WHITE)
    im.alpha_composite(lay.im)
    return im


# ------------------------------------------------------------------ header
def header(lays, bar):
    Lh = ["// GENERATED by dev_scripts/orchid_ui/export_battle_bw2.py - do not edit by hand.",
          "// U1a BW2 healthboxes: look V3 Two-tier, status S1 pill (dev_scripts/orchid_ui/mock_battle_bw2.py).",
          "#ifndef GUARD_DATA_BATTLE_ORCHID_HB_H", "#define GUARD_DATA_BATTLE_ORCHID_HB_H", "",
          "#define OHB_BOX_W %d   // 2x 64x32 + an 8x32 tail" % BOX_W, "#define OHB_BOX_H %d" % BOX_H,
          "#define OHB_BOX_TILES %d" % (BOX_W * BOX_H // 64), "#define OHB_BAR_TILES 8", "#define OHB_HP_PIXELS 48", ""]
    for k, v in HB_IDX.items():
        Lh.append("#define OHB_COL_%-14s %d" % (k, v))
    Lh.append("")
    for k, v in BAR_IDX.items():
        Lh.append("#define OHB_BAR_%-10s %d" % (k, v))
    Lh += ["", "// HP bar outline top-left in the 64x8 strip", "#define OHB_STRIP_BAR_X %d" % bar["bar_x"],
           "#define OHB_STRIP_BAR_Y %d" % bar["bar_y"], ""]
    Lh += ["// caught ball stamp, healthbox palette, 0 = skip",
           "UNUSED static const u8 sOrchidCaughtBall[7][7] = {"]
    rows = ["..III..", ".IRRRI.", "IRRRRRI", "IIIWIII", "IWWWWWI", ".IWWWI.", "..III.."]
    m = {".": 0, "I": HB_IDX["INK"], "R": HB_IDX["FEMALE"], "W": HB_IDX["WHITE"]}
    for r in rows:
        Lh.append("    {%s}," % ", ".join(str(m[ch]) for ch in r))
    Lh += ["};", ""]
    Lh += ["struct OrchidHbLayout",
           "{",
           "    s16 boxX, boxY;          // sprite top-left on screen (doubles: per position, below)",
           "    u8 nameX; s8 nameY;      // name glyph cell top-left (the font cell starts a row above the ink)",
           "    u8 nameMax;              // widest name that keeps the status pill clear of a Lv100 + ball",
           "    u8 lvRight; s8 lvY;      // Lv: x = lvRight - width",
           "    u8 ballDX; s8 ballY;     // caught ball: x = Lv x - ballDX",
           "    u8 pillDX; s8 pillY;     // status pill: x = name end + pillDX",
           "    u8 numRight; s8 numY;    // player HP numbers: x = numRight - width (0 = none)",
           "    u8 stripX, stripY;       // HP strip top-left (tag at its x 0)",
           "    u8 expX, expY, expW;     // EXP fill (expW 0 = none)",
           "};",
           "enum { ORCHID_LAYOUT_PLR, ORCHID_LAYOUT_OPP, ORCHID_LAYOUT_DPLR, ORCHID_LAYOUT_DOPP, ORCHID_LAYOUT_SAFARI, ORCHID_LAYOUT_COUNT };",
           "UNUSED static const struct OrchidHbLayout sOrchidHb[ORCHID_LAYOUT_COUNT] =", "{"]
    names = {"plr": "PLR", "opp": "OPP", "dplr": "DPLR", "dopp": "DOPP"}
    for k in ("plr", "opp", "dplr", "dopp"):
        d = lays[k]
        lx = lambda v: v - d["bx"]  # noqa: E731
        ly = lambda v: v - d["by"]  # noqa: E731
        vals = [d["bx"], d["by"], lx(d["name_x"]), ly(d["name_y"]), d["name_max"], lx(d["lv_right"]), ly(d["lv_y"]),
                d["ball_dx"], ly(d["ball_y"]), d["pill_dx"], ly(d["pill_y"]),
                lx(d["num_right"]) if "num_right" in d else 0, ly(d["num_y"]) if "num_y" in d else 0,
                lx(d["tag_x"]), ly(d["tag_y"]),
                lx(d["exp_x"]) if "exp_x" in d else 0, ly(d["exp_y"] + 1) if "exp_y" in d else 0, d.get("exp_w", 0)]
        assert ly(d["bar_y"]) - ly(d["tag_y"]) == bar["bar_y"] and lx(d["bar_x"]) - lx(d["tag_x"]) == bar["bar_x"], k
        Lh.append("    [ORCHID_LAYOUT_%s] = {%s}," % (names[k], ", ".join(str(v) for v in vals)))
    s = lays["safari"]
    Lh.append("    [ORCHID_LAYOUT_SAFARI] = {%d, %d, 0, 0, 0, 0, 0, 0, 0, 0, 0, %d, %d, 0, 0, 0, 0, 0},"
              % (s["bx"], s["by"], s["count_right"] - s["bx"], s["count_y"] - s["by"]))
    Lh += ["};", ""]
    for k in ("plr", "opp", "dplr", "dopp"):
        d = lays[k]
        Lh.append("#define OHB_%s_STRIP_X %d" % (names[k], d["tag_x"] - d["bx"]))
        Lh.append("#define OHB_%s_STRIP_Y %d" % (names[k], d["tag_y"] - d["by"]))
    dp, do = lays["dplr"], lays["dopp"]
    Lh += ["", "// doubles box top-left per B_POSITION (player left / opp left / player right / opp right)",
           "UNUSED static const s16 sOrchidDoublesBoxPos[4][2] = {{%d, %d}, {%d, %d}, {%d, %d}, {%d, %d}};"
           % (dp["bx"], B.DBL_PLR_TOPS[0], do["bx"], B.DBL_OPP_TOPS[0], dp["bx"], B.DBL_PLR_TOPS[1], do["bx"],
              B.DBL_OPP_TOPS[1]), "", "#endif // GUARD_DATA_BATTLE_ORCHID_HB_H", ""]
    return "\n".join(Lh)


FILES = {"plr": "orchid_healthbox_player", "opp": "orchid_healthbox_opponent", "dplr": "orchid_healthbox_doubles_player",
         "dopp": "orchid_healthbox_doubles_opponent", "safari": "orchid_healthbox_safari", "park": "orchid_healthbox_park"}


def main(argv):
    lays = {k: layout(k) for k in FILES}
    gb = P("graphics", "battle_interface")
    for k, f in FILES.items():
        art = box_art(lays[k])
        save(stacked(to_indexed(art, HB_PAL_PARK if k == "park" else HB_PAL, f)), os.path.join(gb, f + ".png"))
    bim, bar = bar_art()
    save(to_indexed(bim, BAR_PAL, "bar"), os.path.join(gb, "orchid_healthbar.png"))
    save(to_indexed(pill_sheet(), STATUS_PAL, "pills"), os.path.join(gb, "orchid_status_pills.png"))
    with open(P("src", "data", "battle_orchid_hb.h"), "w") as fh:
        fh.write(header(lays, bar))
    print("wrote src/data/battle_orchid_hb.h")
    for k, d in lays.items():
        print(k, {a: b for a, b in d.items() if a in ("bx", "by", "name_max")})
    if len(argv) > 2 and argv[1] == "--check":
        out = argv[2]
        os.makedirs(out, exist_ok=True)
        for k in ("plr", "opp", "dplr", "dopp"):
            mon = (B.PLAYER if k in ("plr", "dplr") else B.ENEMY)
            sample = mon.but(status="psn") if k == "opp" else mon
            B.up(box_art(lays[k], sample=sample)).save(os.path.join(out, "hb_%s.png" % k))
        B.up(box_art(lays["safari"], sample=30)).save(os.path.join(out, "hb_safari.png"))


if __name__ == "__main__":
    main(sys.argv)
