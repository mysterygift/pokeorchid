"""Mockups: buying and selling farm goods on the Mart's screen (src/shop.c) instead of pop-up menus.
Drawn with the Mart's own mockup code (orchid_ui/mock_mart.py), the goods' icons as they are in graphics/pinestamp_farm and the
furniture as the cottage's tileset draws it, so what's here is what the game would show.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_stall_mart.py [OUT_DIR]"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, "..", "orchid_ui"))
from PIL import Image, ImageDraw, ImageFont
from kit import *                                                           # noqa: F401,F403
import kit_ext as K
import mart_ext as M
import mock_mart as MM
import windows as Wn
from gamefont import draw_text, text_width

ROOT = K.ROOT; OUT = sys.argv[1] if __name__ == "__main__" and len(sys.argv) > 1 else os.path.join(HERE, "mockups")

# ---------------------------------------------------------------- look B: a farm stall. Only colours and what's on the shelf change
M.SHOP_RAMPS["farm"] = [(40, 104, 64), (72, 160, 88), (144, 208, 136)]
MART_GOODS, MART_SHELF = M.goods_pal, M.wall_shelf
#       I ink, W white, g grey, o/R/r tomato, P/p jar, t/T/k wood, G/d/l green, y straw, c carrot
FARM = {"I": 1, "W": 2, "g": 3, "o": 4, "R": 5, "r": 6, "l": 7, "c": 8, "C": 9, "y": 10, "t": 11, "T": 12, "k": 13, "G": 14, "d": 15}
FARM_PAL = [(0, 0, 0), (40, 40, 64), (255, 255, 255), (164, 164, 197), (255, 148, 57), (222, 74, 57), (156, 41, 49), (164, 222, 115),
            (248, 152, 48), (200, 96, 32), (248, 216, 112), (222, 205, 148), (172, 131, 74), (123, 98, 16), (82, 180, 82), (49, 123, 49)]
TOMATO = ["..G.G..", ".IGdGI.", "IoRRRRI", "IRRRRrI", "IRRRRrI", "IRRRrrI", ".IIIII."]
CABBAGE = [".IIIII.", "IlGGGdI", "IlllGGI", "IGlGGdI", "IGGlGdI", "IdGGddI", ".IIIII."]
PUMPKIN = ["....d....", ".IIIdIII.", "IcCccCccI", "IcCccCccI", "IcCccCcCI", "ICCcCCcCI", ".IIIIIII."]
CARROT = [".G.G.", "dGdG.", ".IdI.", "IccCI", "IccCI", "IcCCI", ".IcI.", ".ICI.", "..I.."]
JAR = [".IIIII.", "IWWWWgI", ".IIIII.", "IoRRRrI", "IWWWWgI", "IWRRWgI", "IRRRRrI", ".IIIII."]
JAR2 = [r.replace("o", "l").replace("R", "G").replace("r", "d") for r in JAR]


# Furniture has a shelf of its own: plants in pots, and the carver's small things
FLOWERS = ["..II.II..", ".IoRIoRI.", ".IRrIRrI.", "..IIyIII.", ".IoRIGdI.", ".IRrIGI..", "..IIGdI..", ".IIIIIII.", ".ItTTTTI.", "..ITTkI..", "..ITTkI..", "..IIIII.."]
LEAVES = ["....I....", "...IlI...", ".IIlGIII.", "IlGIGIlGI", "IGdGGGGdI", ".IIlGdII.", "..IGGdI..", "IIIIIIIII", "IoRRRRRrI", ".IRRRRrI.", ".IRRRRrI.", "..IIIII.."]
STOOL = [".IIIIIIIII.", "IyttttttTTI", "ITTTTTTTTkI", ".ITIIIIITI.", ".ITI...ITI.", ".ITIIIIITI.", ".ITI...ITI.", ".III...III."]
CHAIR = ["III.....", "ItI.....", "ITI.....", "ITI.....", "ITIIIIII", "ItttttTI", "ITTTTTkI", "ITIIIITI", "ITI..ITI", "ITI..ITI", "III..III"]
CHEST = ["IIIIIIIIIIIII", "IttttttttttTI", "ITTTTTTTTTTkI", "IIIIIIIIIIIII", "ITTTTIyITTTkI", "ITTTTIIITTTkI", "IIIIIIIIIIIII", "ITTTTIyITTTkI", "ITTTTIIITTTkI",
         "IIIIIIIIIIIII"]


def furniture_shelf(cv, x0, x1, plank_y):
    farm_shelf(cv, x0, x1, plank_y, [(4, FLOWERS), (18, STOOL), (34, LEAVES), (48, CHEST), (66, FLOWERS), (79, CHAIR)])


def farm_shelf(cv, x0, x1, plank_y, stock=None):
    by = plank_y - 1; top = plank_y - 15; g = lambda x, y, rows: stamp(cv, x, y, rows, {k: M.G4 + v for k, v in FARM.items()})
    cv.rect(x0, top, x1, by, M.G4 + FARM["k"]); cv.hline(x0, x1, top, M.G4 + FARM["I"]); cv.hline(x0 + 1, x1 - 1, top + 1, M.G4 + FARM["T"])
    cv.vline(x0, top, by, M.G4 + FARM["I"]); cv.vline(x1, top, by, M.G4 + FARM["I"]); cv.vline(x0 + 1, top + 1, by, M.G4 + FARM["T"])
    for x, rows in stock or []: g(x0 + x, by - len(rows) + 1, rows)
    for x, y in ((3, 6), (10, 6), (6, 12)) if not stock else (): g(x0 + x, by - y, TOMATO)
    for x in (20, 28) if not stock else (): g(x0 + x, by - 7, JAR if x == 20 else JAR2)
    for x in (38, 43, 48) if not stock else (): g(x0 + x, by - 8, CARROT)
    for x in (56, 65) if not stock else (): g(x0 + x, by - 6, PUMPKIN)
    for x, y in ((16, 6), (9, 6), (13, 12)) if not stock else (): g(x1 - x, by - y, CABBAGE)
    y = plank_y                                                             # the plank is the Mart's
    for k, c in enumerate((M.WOOD_LIGHT, M.WOOD, M.WOOD_DARK, INK)): cv.hline(x0, x1, y + k, M.s(c))
    cv.vline(x0, y, y + 3, M.s(INK)); cv.vline(x1, y, y + 3, M.s(INK))
    for bx in (x0 + 5, x1 - 9):
        stamp(cv, bx, y + 4, ["IBBBI", "IBBI.", "IBI..", "II..."], {"I": M.s(INK), "B": M.s(M.BRASS)})
        cv.set(bx + 1, y + 4, M.s(M.BRASS_LIGHT)); cv.set(bx + 1, y + 5, M.s(M.BRASS_LIGHT))


def dress(farm, shelf=None):
    M.goods_pal = (lambda: [snap(c) for c in FARM_PAL]) if farm else MART_GOODS
    M.wall_shelf = (shelf or farm_shelf) if farm else MART_SHELF
    return "farm" if farm else "mart"


# ---------------------------------------------------------------- pictures
ICONS = {"carrots": ("hot", 0), "pumpkins": ("hot", 1), "strawberries": ("hot", 2), "sweetcorn": ("hot", 3), "tomatoes": ("hot", 4), "veg_box": ("hot", 5),
         "pak_choi": ("cool", 0), "cabbages": ("cool", 1), "eggant": ("berry", 0), "rice": ("warm", 6), "wheat": ("warm", 0), "eggs": ("warm", 8),
         "feed": ("warm", 9), "bread": ("warm", 3), "cheese": ("warm", 10), "milk": ("milk", 0)}


def good(name):
    sheet, frame = ICONS[name]
    im = Image.open(os.path.join(ROOT, "graphics/pinestamp_farm/goods_%s.png" % sheet)).crop((0, 32 * frame, 32, 32 * frame + 32))
    return K.sheet_rgba(im)


def person(name, pal):
    return M.obj_person(os.path.join(ROOT, "graphics/object_events/pics/people", name + ".png"), pal, 0)


PEOPLE = {"merchant": ("pokefan_f", "npc_2"), "greengrocer": ("woman_1", "npc_1"), "baker": ("cook", "npc_3"), "florist": ("lass", "npc_4"),
          "carver": ("man_2", "npc_3"), "deng": ("farmer_m", "npc_farmer"), "tycoon": ("hotelier", "hotelier")}


def decor(ids, w):
    """The furniture's metatiles, as the cottage draws them: the top layer, which is all src/decoration.c takes"""
    tilesets = [os.path.join(ROOT, "data/tilesets", t) for t in ("primary/secret_base", "secondary/pinestamp_cottage")]
    raw = open(tilesets[1] + "/metatiles.bin", "rb").read(); mt = struct.unpack("<%dH" % (len(raw) // 2), raw); n = mt[(ids[0] - 512) * 8 + 7] >> 12
    pal = [snap(c) for c in K.load_jasc(tilesets[n > 5] + "/palettes/%02d.pal" % n)]; sheets = [Image.open(t + "/tiles.png") for t in tilesets]
    out = Image.new("RGBA", (16 * w, 16 * (len(ids) // w)), (0, 0, 0, 0)); op = out.load()
    for i, m in enumerate(ids):
        for q in range(4):
            e = mt[(m - 512) * 8 + 4 + q]; t = e & 511; px = sheets[(e & 1023) > 511].load()
            for y in range(8):
                for x in range(8):
                    v = px[t % 16 * 8 + (7 - x if e >> 10 & 1 else x), t // 16 * 8 + (7 - y if e >> 11 & 1 else y)] % 16
                    if v: op[i % w * 16 + q % 2 * 8 + x, i // w * 16 + q // 2 * 8 + y] = pal[v] + (255,)
    return out


DECOR = {"small_chair": ([0x2B8], 1), "small_desk": ([0x287], 1), "ragged_desk": ([0x293, 0x294, 0x295, 0x29B, 0x29C, 0x29D], 3), "red_plant": ([0x2D0, 0x2D8], 1),
         "colorful_plant": ([0x2E0, 0x2E2, 0x2E8, 0x2E9], 2)}


# ---------------------------------------------------------------- the new pieces
UP, DOWN = ["....I....", "...IWI...", "..IWFDI..", ".IWFFFDI.", "IIIFFDIII", "..IFFDI..", "..IFFDI..", "..IIIII.."], None
DOWN = UP[::-1]
MOOD = {"up": ((72, 160, 88), (40, 104, 64), (144, 208, 136)), "down": ((216, 88, 112), (152, 40, 72), (240, 152, 168))}


ARROW_X, PLATE_X, PLATE_W = 99, 46, 46


def arrows():
    """Both, one over the other, with a palette between them"""
    im = Image.new("P", (16, 16), 0); cv = Canvas(im)
    stamp(cv, 0, 0, UP, {"I": 1, "W": 4, "F": 2, "D": 3}); stamp(cv, 0, 8, DOWN, {"I": 1, "W": 7, "F": 5, "D": 6})
    pal = [snap(c) for c in [(0, 0, 0), (40, 40, 64)] + list(MOOD["up"]) + list(MOOD["down"])]
    im.putpalette([c for q in pal for c in q] + [0] * (768 - 3 * len(pal))); return im, pal


def mood(out, which, x, y):
    """A sprite on the pill's left end: up for a good price today, down for a poor one"""
    k = 0 if which == "up" else 8
    out.alpha_composite(K.sheet_rgba(arrows()[0].crop((0, k, 16, k + 8))), (x, y))


def plate(cv):
    """On the counter's front: how many of what's on the counter the player has"""
    rounded_box(cv, PLATE_X, 96, PLATE_W, 15, 3, M.s(PANEL), M.s(INK), M.s(WHITE), M.s(PANEL_SHADE))


def screen(who, rows, cur=0, scroll=0, money=3000, card="", have=None, qty=None, msg=None, yesno=None, farm=True, left=None, shelf=None):
    """rows: (name, tag, picture, mood). qty: (how many, total, money after)"""
    accent = dress(farm, shelf); full = rows + [("CANCEL", None, None, None)]; seen = full[scroll:scroll + 6]; sel = cur - scroll
    art = M.art_sheet(accent=accent); cv = Canvas(art)
    MM.a_art(cv, dict(), len(seen))
    tags = [max(44, text_width(r[1], "narrow") + 18) if r[1] else 0 for r in seen]; usual = max([44] + [text_width(r[1], "narrow") + 18 for r in rows if r[1] and r[0] != "Everything"])
    for r, row in enumerate(seen):
        w = 0 if not row[1] else max(usual, tags[r])
        if w: M.price_tag(cv, 104 + 128 - w - 2, 16 * r + 18, w, 12)
    if have is not None: plate(cv)
    base = K.grid_frame(0); name, pal = PEOPLE[who]; base.alpha_composite(person(name, pal), MM.A_CLERK)
    cells = {(x, y): 1 for y in (2 + 2 * sel, 3 + 2 * sel) for x in range(13, 29)}
    out = M.compose(art, cells, 0, accent, base=base)
    t = M.art_sheet(); tc = Canvas(t); m = "¥%d" % money
    draw_text(tc, 80 - text_width(m), 21, m, INK, PANEL_SHADE)
    for r, row in enumerate(seen):
        draw_text(tc, 111, 16 + 16 * r, row[0], INK, PANEL_SHADE, font="narrow")
        if row[1]: draw_text(tc, 224 - text_width(row[1], "narrow"), 16 + 16 * r, row[1], INK, SPARE_B, font="narrow")
    if have is not None:
        h = "Have %d" % have; draw_text(tc, 69 - text_width(h, "narrow") // 2, 96, h, INK, PANEL_SHADE, font="narrow")
    for line in card.split("\n"): assert text_width(line) <= 220, (line, text_width(line))
    draw_text(tc, 10, 116, card, INK, PANEL_SHADE, line_h=14)
    M.overlay(out, t, accent)
    pic = full[cur][2]
    if pic: K.place(out, pic, 68, 77)
    for r, row in enumerate(seen):
        if row[3]: mood(out, row[3], ARROW_X, 16 * r + 20)
    if len(full) > 6: out.alpha_composite(M.thumb(), (234, M.thumb_y(17, 110, scroll, len(full), 6)))
    win = M.art_sheet(); wc = Canvas(win); q = None
    if qty:
        q = MM.a_qty(None, wc, dict(items=[("", 1, None)], cursor=0, money=0, qty=1))
    if msg:
        for line in msg.split("\n"): assert text_width(line) <= 216, (line, text_width(line))
        MM.msg_box(wc, msg)
    if yesno is not None: MM.yesno(wc, yesno)
    M.overlay(out, win, accent)
    if q:
        t = M.art_sheet(); tc = Canvas(t); qs, tot, after = "×%03d" % qty[0], "¥%d" % qty[1], "¥%d" % qty[2]
        draw_text(tc, q["q"][0] - text_width(qs) // 2, q["q"][1], qs, INK, PANEL_SHADE)
        draw_text(tc, q["tot"][0] - text_width(tot), q["tot"][1], tot, INK, SPARE_B); draw_text(tc, q["left"][0] - text_width(after), q["left"][1], after, INK, PANEL_SHADE)
        M.overlay(out, t, accent); MM.chevrons_v(out, *q["chev"])
        c = M.art_sheet(16, 16); M.coin(Canvas(c), 6, 6); o = Image.new("RGBA", (16, 16), (0, 0, 0, 0)); M.overlay(o, c, accent); out.alpha_composite(o, q["coin"])
    return out


# ---------------------------------------------------------------- what's on them. Prices and wording as the game would have them
def seeds(**kw):
    rows = [("Carrots", "¥120", good("carrots"), None), ("Pak choi", "¥90", good("pak_choi"), None), ("Cabbages", "¥240", good("cabbages"), None),
            ("Strawberries", "¥240", good("strawberries"), None), ("Wheat", "¥120", good("wheat"), None), ("Tomatoes", "¥240", good("tomatoes"), None)]
    if kw.pop("full", False): rows[1] = ("Pak choi", "FULL", good("pak_choi"), None)
    return screen(kw.pop("who", "merchant"), rows, **kw)


SEED_CARD = "Heavier than they look.\nSix seeds to a packet.\nReady to pick in about 6 hours."


def veg(**kw):                                                              # cabbages are wanted and there's a glut of carrots
    everything = kw.pop("everything", "¥6156")
    rows = [("Carrots", "¥24", good("carrots"), "down"), ("Pak choi", "¥18" if kw.pop("enough", False) else "¥30", good("pak_choi"), None),
            ("Cabbages", "¥165", good("cabbages"), "up"), ("Tomatoes", "¥70", good("tomatoes"), None), ("Veg boxes", "¥470", good("veg_box"), None),
            ("Milk", "¥220", good("milk"), None), ("Everything", everything, None, None)]
    if rows[1][1] == "¥18": rows[1] = rows[1][:3] + ("down",)
    return screen("greengrocer", rows, **kw)


def furniture(who, rows, **kw):
    return screen(who, [(n, p, decor(*DECOR[d]) if d else None, None) for n, p, d in rows], shelf=furniture_shelf, **kw)


CARVER = [("Small Chair", "¥800", "small_chair"), ("Small Desk", "¥1500", "small_desk"), ("Fence Width", "¥300", None), ("Fence Length", "¥300", None),
          ("Ragged Chair", "¥1200", None), ("Ragged Desk", "¥3500", "ragged_desk")]
FLORIST = [("Red Plant", "¥1500", "red_plant"), ("Tropical Plant", "¥1500", None), ("Pretty Flowers", "¥1500", None), ("Colorful Plant", "¥3000", "colorful_plant"),
           ("Big Plant", "¥3000", None), ("Gorgeous Plant", "¥4000", None)]


def font(size):
    return ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", size)


def sheet(name, title, sub, items, cols=3):
    cw, ch, pad, cap = 480, 320, 16, 24; rows = -(-len(items) // cols); top = 60
    im = Image.new("RGB", (cols * (cw + pad) + pad, top + rows * (ch + cap + pad)), (28, 28, 36)); d = ImageDraw.Draw(im)
    d.text((pad, 8), title, fill=(255, 255, 255), font=font(22)); d.text((pad, 36), sub, fill=(170, 170, 185), font=font(15))
    for i, (c, fr) in enumerate(items):
        x, y = pad + i % cols * (cw + pad), top + i // cols * (ch + cap + pad)
        d.text((x, y), c, fill=(248, 208, 88), font=font(15)); im.paste(K.upscale(fr, 2).convert("RGB"), (x, y + cap - 3))
    im.save(os.path.join(OUT, name)); print(name, im.size)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    sheet("stall_1_looks.png", "The look", "The same screen twice. Only the awning, the counter's stripe and what's on the shelf differ.",
          [("A: just like the Mart", seeds(cur=2, have=12, card=SEED_CARD, farm=False)), ("B: a farm stall", seeds(cur=2, have=12, card=SEED_CARD))], 2)
    sheet("stall_2_buying.png", "Buying", "Whoever you're talking to stands behind the counter. The plate under the goods says how many you have.", [
        ("1. The list", seeds(cur=2, have=12, card=SEED_CARD)),
        ("2. How many: up and down, or left and right for ten", seeds(cur=2, have=12, qty=(3, 720, 2280), msg="Cabbages? Certainly.\nHow many packets would you like?")),
        ("3. Are you sure? The cursor starts on NO", seeds(cur=2, have=12, msg="Three packets of cabbages?\nThat will be ¥720.", yesno=1)),
        ("4. Back on the same row afterwards", seeds(cur=2, have=30, money=2280, card=SEED_CARD)),
        ("No room for another packet", seeds(cur=1, have=96, full=True, card="The quickest thing to grow.\nYou've no room for another packet.")),
        ("Deng's feed goes in the bin, one at a time up to 99", screen("deng", [("Feed", "¥25", good("feed"), None)], have=14, qty=(12, 300, 2700), msg="Straight into the bin, is it?\nHow much would you like?"))])
    sheet("stall_3_selling.png", "Selling", "Only what this buyer takes. An arrow marks what's fetching more or less than usual today.", [
        ("1. Wanted today", veg(cur=2, have=14, card="Heavier than they look.\nWanted today, at half as much again.\nThe price will drop after 15 of them.")),
        ("2. Too many about today", veg(cur=0, have=30, card="Sweet, and still a bit muddy.\nEvery stall's full of these today.\nThey can't pay much.")),
        ("3. The total is exact, even when the price drops part-way", veg(cur=1, have=22, qty=(20, 540, 3540), msg="Pak choi! How many?\nI'll pay less after the first 15.")),
        ("4. Are you sure?", veg(cur=1, have=22, msg="20 pak choi?\nI can pay you ¥540.", yesno=1)),
        ("5. Sold a lot of them already", veg(cur=1, have=2, money=3540, enough=True, everything="¥5616", card="The quickest thing to grow.\nThey've had a lot of these today,\nso the price is down.")),
        ("6. Everything at once", veg(cur=6, scroll=2, msg="The whole lot?\nI can pay you ¥6156.", yesno=1))])
    sheet("stall_4_furniture.png", "Furniture", "One at a time, so there's no quantity. It goes into the cottage's catalogue.", [
        ("The pine carver", furniture("carver", CARVER, cur=1, card="A small desk built\nfor one.")),
        ("Are you sure?", furniture("carver", CARVER, cur=5, money=8000, msg="A Ragged Desk?\nThat will be ¥3500.", yesno=1)),
        ("The florist's plants", furniture("florist", FLORIST, cur=0, card="A vivid red potted\nplant."))])
