"""Phase 9's mockup sheets: the hatchery on the map, the pairing screens, the egg's moments and the breeding orders.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase9.py [map] [pairs] [moments] [orders]   -> mockups/phase9_*.png, touches nothing else"""
import struct
from mock_phase8 import *                                                   # noqa: F401,F403
import ranch_art as RA

P8 = RA.P[8]
EGG_PAL = K.load_jasc(os.path.join(ROOT, "graphics/pokemon/egg/normal.pal"))


# ---------------------------------------------------------------- the hatchery. Only the nests are new: the shed, the sign and the nest with two eggs are in the ranch's tileset
def nest(eggs):
    """ranch_art's nest, with none, one or two eggs in it"""
    a = RA.Art(16, 16); p = P8
    a.mask(RA.depth.oval(15, 9), lambda x, y: p["f"] if RA.hsh(x, y, 4) == 0 else p["e"] if y > 4 or x > 10 else p["d"], 0, 6)
    a.mask(RA.depth.oval(10, 5), p["D"], 3, 7)
    if eggs == 0:
        for x, y, c in ((5, 8, "e"), (6, 9, "f"), (9, 8, "f"), (10, 9, "e"), (7, 10, "e")):      # a few wisps in the bottom
            a.put(x, y, p[c])
    for x, y in {0: (), 1: ((6, 4),), 2: ((4, 4), (8, 5))}[eggs]:
        a.rows(x, y, ".ww. wwws wwws wwss .ss.", p)
    return RA.F.outline(a, 8)


class Installed(RM.RanchWorld):
    """the ranch as it is in data/, with the hatchery drawn on it"""
    def __init__(self, t, how=None, eggs=0):
        super().__init__(t); raw = open(os.path.join(ROOT, "data/layouts/PinestampRanch_Paddock/map.bin"), "rb").read()
        for i, e in enumerate(struct.unpack("<%dH" % (48 * 42), raw)):
            self.g[i % 48, i // 48] = e & 1023
        if not how:
            return
        for x in range(11, 26):
            for y in range(6, 19):
                if x < 24 or y < 15:
                    self.g[x, y] = RM.GRASS
        self.trees([(20, 6), (16, 4)] + ([(20, 12), (12, 14)] if how == "path" else []))
        self.road([(24, 15, 47, 16), (26, 10, 33, 16)] + ([(12, 11, 33, 16)] if how == "yard" else [(14, 15, 24, 16), (14, 11, 15, 16)]))
        for n, x, y in (("Barn, open", 27, 5), ("Round bale", 32, 8), ("Feed bin", 26, 8), ("Tool shed", 13, 7), ("Sign, egg", 12, 10)):
            self.piece(n, x, y)
        for c in ((18, 9), (19, 10)) + (((10, 11),) if how == "yard" else ((17, 13), (18, 17), (11, 12))):
            if self.g[c] == RM.GRASS:
                self.set(*c, 4)
        self.sprites.append((0, art_rgba(nest(eggs)), 16 * 16, 10 * 16))

    def herd(self):
        for n, x, y, f in (("wooloo", 32, 23, "left"), ("wooloo", 34, 26, "down"), ("ponyta", 38, 24, "left"), ("ponyta", 30, 28, "right")):
            self.mon(n, x, y, f)
        self.who("farmer_m", 35, 17, "left") if os.path.exists(os.path.join(Wd.PICS, "people/farmer_m.png")) else self.who("expert_m", 35, 17, "left")


def map_sheet(t):
    ims = []
    for cap, how in (("Today", None), ("A  The yard grows (recommended): the wide yard of the layout you picked, so the next buildings fit straight on to it", "yard"),
                     ("B  A path of its own: fewer trees go, and the yard is widened in a later phase", "path")):
        w = Installed(t, how, 1); w.herd(); w.player(14 if how else 24, 12 if how else 15, "up" if how else "left"); ims.append((cap, w.draw().convert("RGB").crop((4 * 16, 2 * 16, 44 * 16, 32 * 16))))
    W, H = ims[0][1].size; o = Image.new("RGB", (W * 3 + 64, H + 400), BG); d = ImageDraw.Draw(o)
    d.text((16, 10), "The hatchery, ¥12,000", font=F_(26), fill=HEAD); d.text((16, 44), "The shed, the sign and the two-egg nest are already in the ranch's tiles. Only the empty nest and the one-egg nest are new.", font=F_(15), fill=SUB)
    for i, (c, im) in enumerate(ims):
        x = 16 + i * (W + 16); cut = c.split(": ")
        d.text((x, 72), cut[0], font=F_(17), fill=CAP); d.text((x, 94), cut[1][0].upper() + cut[1][1:] if len(cut) > 1 else "", font=F_(13), fill=SUB); o.paste(im, (x, 116))
    d.text((16, H + 130), "The nest shows what's in it: no eggs, one, or two (one for each pair)", font=F_(17), fill=CAP)
    for k in range(3):
        w = RM.RanchWorld(t); w.w, w.h = 5, 4; w.g = {(x, y): RM.GRASS for x in range(5) for y in range(4)}; w.sprites.append((0, art_rgba(nest(k)), 32, 32))
        o.paste(w.draw().convert("RGB").crop((16, 16, 64, 64)).resize((240, 240), 0), (16 + k * 256, H + 154))
    o.save(os.path.join(Wd.OUT, "phase9_1_hatchery.png")); print("phase9_1_hatchery.png", o.size)


# ---------------------------------------------------------------- screens
TABS3 = ("Herd", "Party", "Pairs")


def egg_icon(w=24):
    a = K.sheet_rgba(Image.open(os.path.join(ROOT, "graphics/pokemon/egg/hatch.png")).crop((0, 0, 32, 32)), EGG_PAL); a = a.crop(a.getbbox())
    return a


def ow_full(mon):
    return small(mon)


def heart(s, cx, cy, on=True):
    rounded_box(s.cv, cx - 11, cy - 9, 22, 18, 4, *((s.s.c(RED[1]), INK, s.s.c(RED[2]), s.s.c(RED[0])) if on else (PANEL_DARK, INK, PANEL_SHADE, PANEL_DARK)))
    rows = [".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."]
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c == "X":
                s.cv.set(cx - 3 + i, cy - 3 + j, WHITE)


def card(s, x, y, mon, name, st, sel):
    s_ = (SELECT, INK, SELECT_LIGHT, SELECT_DARK) if sel else (PANEL, INK, WHITE, PANEL_SHADE)
    rounded_box(s.cv, x, y, 86, 76, 4, *s_); sh = SELECT_DARK if sel else PANEL_SHADE
    disc(s.cv, x + 43, y + 24, 21, sh, None); disc(s.cv, x + 43, y + 24, 20, WHITE, INK)
    if mon:
        a = ow_full(mon); s.obj.append((a, x + 43 - a.width // 2, y + 38 - a.height)); s.text(x + 43 - text_width(name, "narrow") // 2, y + 45, name, INK, sh); stars(s, x + 21, y + 62, st)
    else:
        s.text(x + 40, y + 16, "?", INK_SOFT, WHITE, "normal"); s.text(x + 43 - text_width("Choose", "narrow") // 2, y + 45, "Choose", INK_SOFT, sh)


def pairs_big(left, right, middle, tray, right_label="Pair 1/2", sel=0):
    s = Screen("THE HERD", right_label, "heart"); tabs(s, TABS3, 2)
    card(s, 6, 35, *left, sel == 0); card(s, 148, 35, *right, sel == 1)
    if isinstance(middle, str) and middle.endswith("%"):
        heart(s, 120, 62); s.tag(103, 80, GREEN, label=middle, w=34)
    elif middle == "-":
        heart(s, 120, 66, False)
    else:
        e = egg_icon(); s.obj.append((e, 120 - e.width // 2, 48)); s.tag(96, 80, GREEN if middle == "Ready!" else GOLD, label=middle, w=48)
    s.tray(None, *tray); return s.done()


def pairs_rows(tray):
    s = Screen("THE HERD", "Pairs 2/2", "heart"); tabs(s, TABS3, 2)
    for r, (a, b, m) in enumerate(((("wooloo", "BLUEBELL", 3), ("wooloo", "DUMPLING", 2), "egg"), (("ponyta", "EMBER", 2), ("ponyta", "CINDER", 4), "50%"))):
        y = 35 + 39 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(6, y, 228, 37, sel)
        for x, (mon, n, st) in ((10, a), (140, b)):
            i = ow_full(mon); s.obj.append((i, x + 15 - i.width // 2, y + 33 - i.height)); s.text(x + 32, y + 2, n, INK, sh); stars(s, x + 32, y + 21, st)
        if m == "egg":
            e = egg_icon(); s.obj.append((e, 124 - e.width // 2, y + 6))
        else:
            heart(s, 124, y + 12); s.text(124 - text_width(m, "narrow") // 2, y + 20, m, INK, sh)
    s.tray(None, *tray); return s.done()


def choose():
    s = Screen("WHO WITH BLUEBELL?", "", "heart")
    rows = (("DUMPLING", "wooloo", 2, "50%", GREEN[0]), ("SPARKY", "mareep", 3, "20%", GREEN[0]), ("DAISY", "miltank", 4, "Won't pair", INK_SOFT), ("PIP", "wooloo", 4, "Too young", RED[0]))
    for r, (n, m, st, t, c) in enumerate(rows):
        y = 20 + 23 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, 21, sel); row_mon(s, m, 22, y + 19); s.text(40, y + 2, n, INK, sh); stars(s, 112, y + 6, st); s.text(218, y + 2, t, c, sh, right=True)
    s.scroll(20, 110, 0, 60)
    s.tray(None, "They get along! Each morning\nthere's a 50% chance of an egg.", [("A", "Pair up"), ("B", "Back")], "Wooloo, Lv 12, male"); return s.done()


def pair_sheet():
    b, d_, e = ("wooloo", "BLUEBELL", 3), ("wooloo", "DUMPLING", 2), (None, None, 0)
    board("phase9_2_pairs.png", "Pairing", "A third page on the herd's screens, opened at the barn, the hatchery or with Deng. The stars, the list and the tray are the ones already there",
          [("A  One pair at a time (recommended). Up and down change pair", pairs_big(b, d_, "50%", ("They get along! Look in each\nmorning to see if there's an egg.", [("A", "Change"), ("B", "Back")], "Egg chance: 50%"))),
           ("B  Both pairs on one page: less to flick through, smaller pictures", pairs_rows(("There's an egg! It should\nhatch tomorrow.", [("A", "Choose"), ("B", "Back")], "Bluebell and Dumpling"))),
           ("Choosing a partner (the same for A and B)", choose()),
           ("A, with an egg laid", pairs_big(b, d_, "Tomorrow", ("There's an egg! It should\nhatch tomorrow.", [("A", "The egg"), ("B", "Back")], "Bluebell and Dumpling"), sel=2)),
           ("A, with one ready to hatch", pairs_big(b, d_, "Ready!", ("It's rocking about! Shall we\nsee who it is?", [("A", "The egg"), ("B", "Back")], "Bluebell and Dumpling"), sel=2)),
           ("A, a new pair. Pair 2 needs the hatchery", pairs_big(b, e, "-", ("Who would BLUEBELL get along\nwith? Choose somebody.", [("A", "Choose"), ("B", "Back")], "Pair 1"), sel=1))], cols=3, scale=2)


# ---------------------------------------------------------------- the egg
def yard(t, text, eggs, items=None, me=(16, 11), face="up", more=True, deng=None):
    w = Installed(t, "yard", eggs); w.player(*me, face)
    if deng:
        w.who("farmer_m", *deng)
    o = screen(w.draw(), *me)
    if items:
        menu(o, 16, 1, 13, items, 0)
    say(o, text, more); return o


def scene(text, stage):
    """the game's own hatching scene: its platform, its text box"""
    gfx = Image.open(os.path.join(ROOT, "graphics/trade/gba.png")) if os.path.exists(os.path.join(ROOT, "graphics/trade/gba.png")) else None
    o = Image.new("RGBA", (240, 160), (248, 248, 248, 255)); d = ImageDraw.Draw(o)
    for y in range(160):
        c = (224 - y // 5, 236 - y // 8, 248); d.line((0, y, 240, y), fill=c)
    d.ellipse((76, 88, 164, 112), fill=(136, 168, 192)); d.ellipse((76, 84, 164, 108), fill=(200, 220, 232)); d.ellipse((88, 88, 152, 104), fill=(224, 236, 244))
    if stage == "egg":
        i = K.sheet_rgba(Image.open(os.path.join(ROOT, "graphics/pokemon/egg/hatch.png")).crop((0, 64, 32, 96)), EGG_PAL)
    else:
        i = K.sheet_rgba(Image.open(os.path.join(ROOT, "graphics/pokemon/wooloo/front.png")).crop((0, 0, 64, 64)), K.load_jasc(os.path.join(ROOT, "graphics/pokemon/wooloo/normal.pal")))
    i = i.crop(i.getbbox()); o.alpha_composite(i, (120 - i.width // 2, 100 - i.height))
    say(o, text, stage != "name")
    if stage == "name":
        X.yes_no(o)
    return o


def moments(t):
    board("phase9_3_moments.png", "The egg and the hatching", "1 to 6 is the way I'd do it: an egg takes a day, then waits until you're there. It plays the game's own hatching scene (roughly drawn here), and you can name it. "
          "The other way: it hatches overnight, and you only get number 7",
          [("1  Deng rings about a pair's first egg", yard(t, "DENG: BRENDAN! There's an egg! Not one\nof Chansey's. This one's got somebody in!", 1, me=(22, 14), face="down")),
           ("2  The next day, at the nest", yard(t, "The egg's rocking about!\nIt looks ready to hatch.", 1, (("Watch it hatch", ""), ("Take the egg", ""), ("Leave it", "")), more=False)),
           ("3  Or take it before that, and walk it", yard(t, "BRENDAN took the egg.\nIt's lovely and warm.", 0)),
           ("4  The game's own scene", scene("Oh?", "egg")),
           ("5  With a name", scene("Would you like to give the newly\nhatched WOOLOO a nickname?", "name")),
           ("6  Straight into the herd", yard(t, "PIP has joined the herd! It can start\nwork in two days' time.", 0)),
           ("7  The other way: it hatched overnight", yard(t, "DENG: You've missed it! The egg hatched\nin the night. It's a Wooloo!", 0, me=(21, 13), face="right", deng=(22, 13, "left")))], cols=4, scale=2)


# ---------------------------------------------------------------- breeding orders
def front_in_frame(o, mon):
    i = K.sheet_rgba(Image.open(os.path.join(ROOT, "graphics/pokemon", mon, "anim_front.png")).crop((0, 0, 64, 64)), K.load_jasc(os.path.join(ROOT, "graphics/pokemon", mon, "normal.pal")))
    win(o, 10, 3, 8, 8, lambda cv, x, y: None); o.alpha_composite(i, (80, 24))


def notice(text, pic=True):
    w = Wd.farm("growing", people=False); me = (36, 15); w.player(*me, "up"); o = screen(w.draw(), *me)
    if pic:
        front_in_frame(o, "ponyta")
    say(o, text); return o


def order_list():
    s = Screen("FOR THE ORDER", "", "heart")
    rows = (("SPARK", "ponyta", 4, "Just right", GREEN[0]), ("EMBER", "ponyta", 2, "Too few stars", RED[0]), ("CINDER", "ponyta", 4, "In a pair", RED[0]), ("ROCKET", "ponyta", 5, "Not from an egg", INK_SOFT))
    for r, (n, m, st, t, c) in enumerate(rows):
        y = 20 + 23 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 224, 21, sel); row_mon(s, m, 22, y + 19); s.text(40, y + 2, n, INK, sh); stars(s, 96, y + 6, st); s.text(226, y + 2, t, c, sh, right=True)
    s.tray(None, "A four-star Ponyta, for a family in\nJuran City. They'll pay ¥9,000.", [("A", "This one"), ("B", "Back")], "Ponyta, Lv 1"); return s.done()


def ask(t, text):
    o = yard(t, text, 0, me=(34, 17), face="right", deng=(35, 17, "left"), more=False); X.yes_no(o, 1); return o


def orders(t):
    board("phase9_4_orders.png", "Breeding orders", "One at a time, on the farm's notice board. Only a Pokémon that hatched from an egg will do, so nobody can sell one they caught by mistake. Hand it to Deng, who asks twice",
          [("A  With a picture of who's wanted (recommended)", notice("“Wanted: a four-star Ponyta, for a\nfamily in Juran City. Pays ¥9,000.”")),
           ("B  Only words, like the other orders", notice("“Wanted: a four-star Ponyta, for a\nfamily in Juran City. Pays ¥9,000.”", False)),
           ("Who to send, and why not the others", order_list()),
           ("First time", ask(t, "DENG: SPARK, for the Juran City family?\nThey'll pay ¥9,000.")),
           ("Second time", ask(t, "DENG: You won't get SPARK back, you know.\nAre you quite sure?")),
           ("If it's shiny, Deng says so first", ask(t, "DENG: Hang on! SPARK is shiny! You might\nnever see another. Really send it?"))], cols=3, scale=2)


if __name__ == "__main__":
    want = sys.argv[1:] or ["map", "pairs", "moments", "orders"]; T_ = RM.Ranch()
    if "map" in want:
        map_sheet(T_)
    if "pairs" in want:
        pair_sheet()
    if "moments" in want:
        moments(T_)
    if "orders" in want:
        orders(T_)
