"""Phase 8's mockup sheets: the ranch's layouts, its new art, the herd screens and the goods' icons.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase8.py [layouts] [art] [screens] [icons]   -> mockups/phase8_*.png, touches nothing else"""
import sys
from mock_phase7 import *                                                   # noqa: F401,F403
import ranch_map as RM
import ranch_icons as RI

ICON.update(RI.icons()); NAMES.update(RI.NAMES)
F_ = lambda z: ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", z)  # noqa: E731
BG, HEAD, CAP, SUB = (32, 32, 42), (240, 240, 240), (250, 210, 110), (170, 170, 180)
TABS = ("Herd", "Party")


# ---------------------------------------------------------------- the herd screens
def small(mon, frame=0):
    """an animal's overworld sprite, cut to fit a row"""
    d = os.path.join(ROOT, "graphics/pokemon", mon)
    a = strip(os.path.join(d, "overworld.png"), frame, 32, 32, False, K.load_jasc(os.path.join(d, "overworld_normal.pal")))
    b = a.getbbox(); return a.crop(b)


def stars(s, x, y, n):
    for k in range(5):
        if k < n:
            Q.star(s.s, x + 9 * k, y)
        else:
            s.cv.set(x + 9 * k + 4, y + 5, PANEL_DARK), s.cv.set(x + 9 * k + 5, y + 5, PANEL_DARK)


def row_mon(s, mon, cx, foot):
    a = small(mon); a = a.crop((0, 0, a.width, min(a.height, 19))); s.obj.append((a, cx - a.width // 2, foot - a.height))


def s_herd():
    s = Screen("THE HERD", "4/6", "heart"); tabs(s, TABS, 0)
    rows = (("BLUEBELL", "wooloo", 3, "wool", 2), ("DUMPLING", "wooloo", 2, None, 0), ("SPARKY", "mareep", 3, "wool", 1), ("DAISY", "miltank", 4, "milk", 4))
    for r, (n, m, st, p, c) in enumerate(rows):
        y = 34 + ROW * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, ROW - 1, sel); row_mon(s, m, 22, y + 18); s.text(37, y + 1, n, INK, sh); stars(s, 106, y + 5, st)
        if p:
            a = ICON[p]; a = a.crop((0, 0, a.width, 18)) if a.height > 18 else a
            s.obj.append((a, 172 - a.width // 2, y + (19 - a.height) // 2)); s.text(182, y + 1, "×%d" % c, INK, sh)
        else:
            s.text(216, y + 1, "Hungry", RED[0], sh, right=True)
    s.scroll(34, 111, 0, 74)
    s.tray(None, "Two fleeces to collect. It's been fed\nand brushed today, and it loves it here.", [("A", "Choose")], "Wooloo, Lv 12, outside today")
    s.obj.append((small("wooloo"), 400, 400)); s.obj.pop()
    return s.done()


def s_animal():
    s = Screen("BLUEBELL", "Lv 12", "heart")
    rounded_box(s.cv, 6, 20, 92, 74, 4, PANEL, INK, WHITE, PANEL_SHADE); disc(s.cv, 52, 50, 25, PANEL_SHADE, None); disc(s.cv, 52, 50, 24, WHITE, INK)
    im = Image.open(os.path.join(ROOT, "graphics/pokemon/wooloo/front.png")).crop((0, 0, 64, 64))
    a = K.sheet_rgba(im, K.load_jasc(os.path.join(ROOT, "graphics/pokemon/wooloo/normal.pal"))); b = a.getbbox(); a = a.crop(b)
    s.obj.append((a, 52 - a.width // 2, 70 - a.height)); s.text(52 - text_width("Wooloo", "narrow") // 2, 77, "Wooloo", INK)
    rounded_box(s.cv, 104, 20, 130, 74, 4, PANEL, INK, WHITE, PANEL_SHADE)
    s.text(112, 21, "Quality", INK_SOFT); stars(s, 164, 25, 3)
    s.text(112, 39, "Friendship", INK_SOFT); s.bar(170, 44, 56, .72)
    s.text(112, 57, "Today", INK_SOFT); s.tag(156, 60, GREEN, label="Fed", w=28); s.tag(188, 60, GREEN, label="Brushed", w=40)
    s.text(112, 75, "Ready", INK_SOFT); s.obj.append((ICON["wool"], 158, 77)); s.text(176, 75, "2 fleeces")
    for k, t in enumerate(("Feed", "Brush", "Collect", "Take out")):
        s.pill(6 + 57 * k, 97, 55, 14, k == 2); s.text(6 + 57 * k + 27 - text_width(t, "narrow") // 2, 96, t, INK, SELECT_DARK if k == 2 else PANEL_SHADE)
    s.tray("wool", "Shear it. Two fleeces will go in\nthe store. The next is due tomorrow.", [("A", "Collect"), ("B", "Back")], "Wool")
    return s.done()


def s_party():
    s = Screen("THE HERD", "4/6", "heart"); tabs(s, TABS, 1)
    rows = (("PONYTA", "ponyta", "Can come", GREEN[0]), ("GOGOAT", "gogoat", "Holding mail", RED[0]), ("TORTERRA", "torterra", "Not for a ranch", INK_SOFT), ("CHANSEY", "chansey", "Can come", GREEN[0]))
    for r, (n, m, t, c) in enumerate(rows):
        y = 34 + ROW * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, ROW - 1, sel); row_mon(s, m, 22, y + 18); s.text(37, y + 1, n, INK, sh); s.text(218, y + 1, t, c, sh, right=True)
    s.scroll(34, 111, 0, 50)
    s.tray(None, "It keeps its moves, its level and what\nit's holding. Take it back any time.", [("A", "Leave here")], "Ponyta, Lv 24")
    return s.done()


def field(t, text, items, cur, mon="wooloo", at=(32, 23), me=(33, 23)):
    w = RM.layout_b(t, "first"); w.sprites = []; w.player(*me, "left"); w.mon(mon, *at, "right"); w.mon("wooloo", 30, 25, "down"); w.who("expert_m", 29, 21, "right")
    o = screen(w.draw(), *me)
    if items:
        menu(o, 18, 1, 11, items, cur)
    say(o, text, not items); return o


def s_care(t):
    return field(t, "BLUEBELL the Wooloo is happy.\nThere are 2 fleeces to collect.", [("Feed", "Done"), ("Brush", ""), ("Collect", "2"), ("Take along", ""), ("Leave", "")], 2)


def s_phone():
    w = RM.layout_b(RM.Ranch(), "first"); w.sprites = []; w.player(33, 17, "down"); o = screen(w.draw(), 33, 17)
    say(o, "SENG: Four fleeces waiting, {PLAYER}!\nAnd the feed bin's down to 2.".replace("{PLAYER}", "BRENDAN")); return o


# ---------------------------------------------------------------- sheets
def layouts(t):
    names = {"a": "A  The yard on the bank: closest to the plan you approved. Buildings along the top, paddocks below",
             "b": "B  The farmyard (recommended): every building faces one big yard, with both paddocks just across from it",
             "c": "C  The lane: the animals greet you on the left as you walk in, and the buildings are spread about"}
    for k, f in (("a", RM.layout_a), ("b", RM.layout_b), ("c", RM.layout_c)):
        ims = [f(t, s).draw().convert("RGB") for s in ("open", "first", "full")]; W, H = ims[0].size
        o = Image.new("RGB", (W * 3 + 64, H + 92), BG); d = ImageDraw.Draw(o); d.text((16, 10), names[k], font=F_(28), fill=HEAD)
        for i, (im, c) in enumerate(zip(ims, ("Opening day", "First paddock bought, with the two Wooloo", "Fully built, after phase 12"))):
            d.text((16 + i * (W + 16), 50), c, font=F_(20), fill=CAP); o.paste(im, (16 + i * (W + 16), 78))
        o.save(os.path.join(Wd.OUT, "phase8_1_layout_%s.png" % k)); print("phase8_1_layout_%s.png" % k, o.size)


def art_sheet(t):
    w = RM.RanchWorld(t); w.w, w.h = 36, 25; w.g = {(x, y): 1 for x in range(36) for y in range(25)}; P_ = w.piece
    w.road([(1, 7, 34, 8)])
    for n, x, y in (("Barn", 1, 2), ("Barn, open", 7, 2), ("Big barn", 13, 2), ("Milking shed", 21, 2), ("Tool shed", 28, 3), ("Nest", 31, 6), ("Sign, egg", 27, 6), ("Feed bin", 12, 5), ("Milk churn", 26, 6), ("Milk churn", 20, 6),
                    ("Trough, full", 2, 12), ("Trough, empty", 5, 12), ("Hay rack", 9, 11), ("Gate, shut", 13, 12), ("Sign, fleece", 25, 12), ("Sign, egg", 27, 12), ("Sign, bed", 29, 12), ("Sign, rosette", 31, 12)):
        P_(n, x, y)
    w.worn(17, 11, 22, 13)
    w.paddock(1, 15, 16, 23, 6, "n"); w.paddock(19, 15, 34, 23, 25, "n", "shut"); w.worn(4, 18, 9, 20); w.worn(11, 20, 14, 22); P_("Trough, full", 12, 17); P_("Hay rack", 2, 16)
    w.worn(22, 18, 27, 20); P_("Trough, empty", 31, 17); P_("Hay rack", 20, 16); P_("Log house, 5 wide", 31, 9) if False else None
    for n, x, y, f in (("wooloo", 6, 19, "left"), ("wooloo", 9, 21, "down"), ("miltank", 13, 18, "up"), ("mareep", 4, 22, "right"), ("ponyta", 24, 19, "left")):
        w.mon(n, x, y, f)
    w.player(7, 14, "down"); w.who("expert_m", 25, 14, "down"); w.player(10, 8, "up"); w.player(3, 9, "down")
    im = w.draw().convert("RGB"); im = im.crop((0, 0, 576, 400)).resize((1728, 1200), 0)
    used = sum(c[0] for c in t.count.values())
    o = Image.new("RGB", (1760, 1330), BG); d = ImageDraw.Draw(o); d.text((16, 10), "New art for the ranch", font=F_(26), fill=HEAD)
    d.text((16, 44), "Top: the barn as it is now, then open, the big barn (7 wide), the milking shed (the same tiles in the roof's blues) and the tool shed as a hatchery. Middle: trough full and empty, hay rack, field gates, grazed grass, signs.", font=F_(15), fill=SUB)
    d.text((16, 64), "%d new tiles, %d blocks, palettes 2, 8, 11 and 12, 0 clashes. No new colours. The ranch's tileset then has %d tiles and %d blocks free." % (used, sum(c[1] for c in t.count.values()), len(t.free), len(t.gaps)), font=F_(15), fill=SUB)
    o.paste(im, (16, 98)); o = o.crop((0, 0, 1760, 98 + 1200 + 16)); o.save(os.path.join(Wd.OUT, "phase8_2_art.png")); print("phase8_2_art.png", o.size)


def rug():
    """48 x 32 for the cottage: a shaggy fleece rug with a knitted border. Palette 8 of the cottage's tileset"""
    p = RM.A.P[8]; a = RM.A.Art(48, 32)
    for y in range(32):
        for x in range(48):
            e = min(x, 47 - x, y, 31 - y); sx, sy = min(x, 47 - x), min(y, 31 - y)
            if sx + sy < 3 or (e == 0 and (x + y) % 2):
                continue
            c = "s" if e == 0 else "D" if e == 2 else "M" if e == 3 and (sx + sy) % 4 < 2 else "L" if e == 3 else "D" if e == 4 else "x"
            if c == "x" and (x % 8, y % 8) in ((1, 2), (5, 6)):
                c = "s"
            a.put(x, y, p[c])
    a.rows(18, 11, "..sswssss... .swwwwwwwsii swwwwwwwwiii swwwwwwwwiwi swwwwwwwwiii .swwwwwwws.. ..ssssssss.. ..i.i..i.i..", p)
    return a


def icon_compare():
    """the four the owner asked to have redrawn, before and after"""
    o = Image.new("RGB", (790, 520), BG); d = ImageDraw.Draw(o); d.text((16, 10), "Wool, eggs, feed and cushions: perspective pass", font=F_(26), fill=HEAD)
    for r, (t, ic) in enumerate((("V1", RI.icons(RI.V1)), ("V2: tops you look down on, fronts in shade, and an egg of each colour", ICON))):
        y = 52 + r * 232; d.text((16, y), t, font=F_(16), fill=CAP)
        for k, n in enumerate(RI.V1):
            x = 16 + k * 190; d.rounded_rectangle((x, y + 26, x + 180, y + 216), 8, fill=(240, 240, 232)); i = ic[n]; j = i.resize((i.width * 8, i.height * 8), 0); o.paste(j, (x + 90 - j.width // 2, y + 100 - j.height // 2), j)
            o.paste(i, (x + 8, y + 190), i); d.text((x + 34, y + 190), NAMES[n], font=F_(15), fill=(50, 50, 60))
    o.save(os.path.join(Wd.OUT, "phase8_4_icons_v2.png")); print("phase8_4_icons_v2.png", o.size)


def icon_sheet():
    o = Image.new("RGB", (1330, 560), BG); d = ImageDraw.Draw(o); d.text((16, 10), "The ranch's goods", font=F_(26), fill=HEAD)
    d.text((16, 44), "Same rules and palettes as the produce icons. Milk is Moomoo Milk's own icon, because that's what it becomes in the Bag. Real size beside each name", font=F_(15), fill=SUB)
    for k, n in enumerate(("wool", "milk", "eggs", "feed", "cheese", "cushion", "nasi_lemak")):
        x = 16 + k * 186; d.rounded_rectangle((x, 76, x + 176, 260), 8, fill=(240, 240, 232)); i = ICON[n]; j = i.resize((i.width * 7, i.height * 7), 0); o.paste(j, (x + 88 - j.width // 2, 160 - j.height // 2), j)
        o.paste(i, (x + 8, 236 - i.height // 2 + 4), i); d.text((x + 34, 234), NAMES[n], font=F_(15), fill=(50, 50, 60))
    d.text((16, 280), "The wool rug from quest 4, 3 x 2, on the cottage's floor and at 6 times the size", font=F_(15), fill=CAP)
    import struct as st
    pr = RM.tsio.Pair("primary/secret_base" if os.path.isdir(os.path.join(ROOT, "data/tilesets/primary/secret_base")) else "primary/building", "secondary/pinestamp_cottage")
    raw = open(os.path.join(ROOT, "data/layouts/PinestampCottage/map.bin"), "rb").read(); g = st.unpack("<%dH" % (len(raw) // 2), raw); im = Image.new("RGB", (256, 192))
    for k, m in enumerate(g):
        pr.render_meta(im, m & 1023, k % 16 * 16, k // 16 * 16)
    r = art_rgba(rug()); im.paste(r, (64, 112), r); pl = strip(os.path.join(Wd.PICS, "people/brendan/walking.png"), 0); im.paste(pl, (48, 96 + 16), pl)
    v = im.crop((16, 48, 232, 168)).resize((432, 240), 0); o.paste(v, (16, 304)); b = r.resize((288, 192), 0); o.paste(b, (480, 320), b)
    o.save(os.path.join(Wd.OUT, "phase8_4_icons.png")); print("phase8_4_icons.png", o.size)


def art_rgba(a):
    im = Image.new("RGBA", (a.w, a.h))
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x]:
                im.putpixel((x, y), tuple(a.px[y][x]) + (255,))
    return im


if __name__ == "__main__":
    want = sys.argv[1:] or ["layouts", "art", "screens", "icons"]; T_ = RM.Ranch()
    if "layouts" in want:
        layouts(T_)
    if "art" in want:
        art_sheet(T_)
    if "screens" in want:
        board("phase8_3_screens.png", "The herd", "In the style of the farm's screens. Opened at the barn; talking to an animal outside gives the short menu instead",
              [("The herd: L and R change page", s_herd()), ("One animal", s_animal()), ("The party: who can come, and why not", s_party()), ("Talking to one in the paddock", s_care(T_)), ("Uncle Seng on the phone", s_phone())], cols=3, scale=2)
    if "icons" in want:
        icon_sheet(); icon_compare()
