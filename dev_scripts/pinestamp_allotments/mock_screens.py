"""Pinestamp allotments mockups: what the player sees, 240 x 160, in the game's own font and Orchid windows.
usage (.venv/bin/python dev_scripts/pinestamp_allotments/mock_screens.py): writes mockups/*.png"""
import os
import math
from world import *                                                         # noqa: F401,F403
import world as Wd
import kit
from kit import *                                                           # noqa: F401,F403
import windows as Wn
import system_ext as X
import dex_ext as D
import mock_call as C
import mock_quests as Q
import terraces as T
from gamefont import draw_text, text_width
import farm2 as F2

X.SIL.update({
    "sprout": ["XX...XX", "XXX.XXX", ".XXXXX.", "..XXX..", "...X...", "...X...", ".XXXXX."],
    "hammer": [".XXXXX.", "XXXXXXX", ".XXXXX.", "...X...", "...X...", "...X...", "...X..."],
    "coins": ["..XXX..", ".X...X.", "X..X..X", "X..X..X", "X..X..X", ".X...X.", "..XXX.."],
    "pot": ["..X.X..", ".X.X...", ".......", "XXXXXXX", ".XXXXX.", ".XXXXX.", "..XXX.."],
    "heart": [".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."],
    "book": ["XXX.XXX", "X.XXX.X", "X.XXX.X", "X.XXX.X", "XXX.XXX", "...X..."],
    "up": ["...X...", "..XXX..", ".XXXXX.", "XXXXXXX", "..XXX..", "..XXX.."],
    "down": ["..XXX..", "..XXX..", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."],
})
X.KEYPAD["START"] = (48, 24)                                                 # the sheet's START glyph is three tiles wide
GREEN, RED, BLUE, GOLD, GREY = ((40, 104, 64), (72, 160, 88), (144, 208, 136)), ((152, 40, 72), (216, 88, 112), (240, 152, 168)), \
    ((32, 80, 136), (64, 128, 200), (136, 184, 232)), ((136, 96, 24), (200, 152, 48), (240, 208, 120)), ((96, 96, 120), (144, 144, 160), (192, 192, 200))

# ---------------------------------------------------------------------- icons: crops come from the tileset, made goods are placeholders
INKS = {"k": (40, 40, 64), "w": (248, 248, 248), "s": (208, 208, 224), "c": (248, 240, 208), "t": (248, 216, 144), "T": (224, 168, 88), "b": (176, 112, 64),
        "B": (104, 64, 48), "r": (224, 72, 64), "R": (160, 40, 56), "g": (112, 192, 88), "G": (40, 120, 72), "o": (248, 152, 56), "O": (200, 96, 32),
        "y": (248, 224, 104), "p": (144, 88, 160), "P": (88, 56, 112)}
JAR = """.....kkkkkk.....|....kwwwwwsk....|....ksssssskk...|.....kkkkkk.....|....k11111 2k...|...k1w111112k...|...k1w111112k...|...kccccccsk....|...kcc11ccsk....|
...kcc11ccsk....|...kccccccsk....|...k1111112k....|...k1111122k....|....kkkkkkk....."""
PIX = {
    "bread": "................|................|................|....BBBBBBBB....|..BBtcTtcTtcBB..|.BtcTttcTttcTtB.|.BcTttcTttcTttB.|BttttttttttttttB|BTTTTTTTTTTTTTbB|BTTTTTTTTTTTTTbB|.BbbbbbbbbbbbbB.|..BBBBBBBBBBBB..",
    "flour": "................|.....BBBBBB.....|.....BccccB.....|......BTTB......|.....BccccB.....|....BcccccsB....|...BccccccssB...|...BcccGGccsB...|...BccGGGGcsB...|...BcccGGccsB...|...BccccccssB...|...BcccccsssB...|....BsssssssB...|.....BBBBBBB....",
    "tart": "................|................|................|.....BBBBBB.....|...BBTooooTBB...|..BTooyyooooTB..|.BTooyoooooOoTB.|.BTooooooooOoTB.|.BTToooooooOTTB.|.BtTTTOOOOTTTbB.|..BtTbTTbTTbbB..|...BBbbbbbbBB...|.....BBBBBB.....",
    "basket": "................|.....BBBBBB.....|....Bt....TB....|...Bt......TB...|...Bt......TB...|..BBBBBBBBBBBB..|.BytTytTytTytTB.|.BBBBBBBBBBBBBB.|.BtTytTytTytTbB.|..BTytTytTytbB..|..BytTytTytTbB..|..BtTytTytTbbB..|...BBBBBBBBBB...",
    "kueh": "................|................|................|................|...kkkkkkkkkk...|..kwwwwwwwwwwk..|..kccccccccccsk.|..kgggggggggGk..|..kgggggggggGk..|..kyyyyyyyyyTk..|..kyyyyyyyyyTk..|..kTTTTTTTTTTk..|...kkkkkkkkkk...",
    "sambal": "................|................|................|....kkkkkkkk....|..kkprrprrprkk..|.krrpPrrpPrrprk.|.kwrrrpPrrrpPsk.|.kwwrrrrrrrrssk.|..kwwwwwwwssssk.|...kwwwwwsssk...|....kkssssskk...|......kkkk......",
    "straw": "................|..y..T...y...T..|..Ty.yT..Ty.yT..|...Ty.yT.yTyT...|....TyTyTyTy....|.....yTyTyT.....|.....RrrrrrR....|......TyTyT.....|.....TyTyTyT....|....TyTyTyTyT...|...Ty.TyTy.TyT..|..Ty..yT.yT..Ty.|..T...T...y...T.",
}


def pix(text, sub=None):
    im = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    for y, r in enumerate(text.replace("\n", "").split("|")):
        for x, c in enumerate(r.replace(" ", "")[:16]):
            c = (sub or {}).get(c, c)
            if c != ".":
                im.putpixel((x, y), INKS[c] + (255,))
    return im


def art(a):
    im = Image.new("RGBA", (a.w, a.h), (0, 0, 0, 0))
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x]:
                im.putpixel((x, y), tuple(a.px[y][x]) + (255,))
    return im.crop((0, a.h - 16, 16, a.h))


_c, _s = dict(F2.crops()), dict(F2.small())
ICON = {n: art(_c[k]) for n, k in (("carrot", "Carrots"), ("cabbage", "Cabbage"), ("pumpkin", "Pumpkins"), ("pakchoi", "Pak choi"), ("strawberry", "Strawberries"),
                                   ("wheat", "Wheat"), ("sweetcorn", "Sweetcorn"), ("tomato", "Tomatoes on canes"), ("aubergine", "Aubergines"))}
ICON.update({"seeds": art(_s["Sacks of seed"]), "vegbox": art(_s["Crate of tomatoes"]), "jam": pix(JAR, {"1": "r", "2": "R"}), "pickles": pix(JAR, {"1": "g", "2": "G"}),
             "honey": pix(JAR, {"1": "o", "2": "O"})})
ICON.update({k: pix(v) for k, v in PIX.items()})
ICON["rice"] = pix("................|.........y......|.....y..yTy.....|....yTy.yTy.y...|....yTy..T.yTy..|.y...T..G..yTy..|yTy..G..G...T...|yTy..G..G..G....|.T...gG.G..G....|.G...G.gG.G.....|..G...G.G.G.g...|..gG..G.GgG.....|...G..gGG.G.....|....G..GGG......|.....G.GG.......|......GGG.......")


def ow(name):                                                               # a ranch animal's head and body, 16 x 16 rows can hold
    d = os.path.join(ROOT, "graphics/pokemon", name)
    return strip(os.path.join(d, "overworld.png"), 0, 32, 32, False, K.load_jasc(os.path.join(d, "overworld_normal.pal")))


# ---------------------------------------------------------------------- helpers
def fit(t, w, font="normal"):
    for l in t.split("\n"):
        assert text_width(l, font) <= w, "%d > %d: %s" % (text_width(l, font), w, l)
    return t


def say(out, text, more=True):
    fit(text, 214)
    X.message(out, text)
    if more:
        l = text.split("\n")
        X.down_arrow(out, 18 + text_width(l[-1]), 124 + 16 * (len(l) - 1))


def win(out, tx, ty, tw, th, fn):
    def f(cv):
        Wn.std_frame(cv, tx, ty, tw, th); fn(cv, tx * 8, ty * 8)
    K.layer(out, f, "orchid")


def menu(out, tx, ty, tw, items, cursor):
    def f(cv, x, y):
        Wn.selection_bar(cv, x + 1, y + 1 + cursor * 16, tw * 8 - 2, 14)
        for i, (a, b) in enumerate(items):
            draw_text(cv, x + 6, y + i * 16, a, INK, PANEL_SHADE, font="narrow")
            if b:
                draw_text(cv, x + tw * 8 - 6 - text_width(b, "narrow"), y + i * 16, b, INK, PANEL_SHADE, font="narrow")
            assert text_width(a + b, "narrow") < tw * 8 - 12, a
    win(out, tx, ty, tw, len(items) * 2, f)


def put(out, im, x, y):
    out.alpha_composite(im, (x, y))


class Screen:
    """a full-screen menu: header, rows, tray. Art first, sprites on top, like the GBA's layers"""
    def __init__(self, title, right="", key="sprout", theme="leaf"):
        self.s = C.Sheet(theme); self.cv = self.s.cv; self.obj = []
        cv = self.cv
        D.header_band(cv, 0, 239, round_left=False)
        rounded_box(cv, 4, 2, 14, 12, 3, ACCENT_LIGHT, INK, WHITE, ACCENT)
        X.centred_sil(cv, 5, 3, 13, 10, key, ACCENT_DARK, None)
        draw_text(cv, 23, 0, title, WHITE, ACCENT_DARK)
        draw_text(cv, 236 - text_width(right), 0, right, WHITE, ACCENT_DARK)

    def text(self, x, y, t, fg=INK, sh=PANEL_SHADE, font="narrow", right=False):
        if not isinstance(fg, int):
            fg = self.s.c(fg)
        draw_text(self.cv, x - (text_width(t, font) if right else 0), y, t, fg, sh, font=font)

    def pill(self, x, y, w, h=16, sel=False):
        rounded_box(self.cv, x, y, w, h, 4, *((SELECT, INK, SELECT_LIGHT, SELECT_DARK) if sel else (PANEL, INK, WHITE, PANEL_SHADE)))

    def tag(self, x, y, cols, sil=None, label=None, w=18):
        dk, fc, lt = (self.s.c(c) for c in cols)
        rounded_box(self.cv, x, y, w, 12, 3, fc, INK, lt, dk)
        if sil:
            X.centred_sil(self.cv, x + 1, y + 1, 16, 10, sil, WHITE, dk)
        if label:
            draw_text(self.cv, x + (w - text_width(label, "small")) // 2, y - 2, label, WHITE, dk, font="small")

    def well(self, x, y, icon, r=12):
        disc(self.cv, x, y, r, PANEL_SHADE, None); disc(self.cv, x, y, r - 1, WHITE, INK)
        if icon:
            self.obj.append((ICON[icon] if isinstance(icon, str) else icon, int(x) - (8 if isinstance(icon, str) else icon.width // 2), int(y) - (8 if isinstance(icon, str) else icon.height // 2)))

    def scroll(self, y0, y1, a, b):
        D.track(self.cv, 230, y0, 236, y1)
        rounded_box(self.cv, 231, y0 + 1 + a, 5, b, 1, SELECT, INK, SELECT_LIGHT, SELECT_DARK)

    def tray(self, icon, text, hints=(), head=None, y=114):
        D.tray(self.cv, y)
        if icon:
            self.well(20, 137, icon, 16)
            self.cv.vline(40, y + 6, 154, PANEL_SHADE); self.cv.vline(41, y + 6, 154, WHITE)
        x = 47 if icon else 8
        if head:
            self.text(x, y + 4, head, GREEN[0])
        h = 236
        for k, l in reversed(list(hints)):
            w = text_width(l, "narrow"); kw = {"A": 8, "B": 8, "START": 24}[k]
            h -= w + kw + 3
            X.keypad(self.cv, h, y + 8, k); draw_text(self.cv, h + kw + 3, y + 4, l, INK_SOFT, PANEL_SHADE, font="narrow"); h -= 7
        if head:
            assert x + text_width(head, "narrow") < h + 8, head
        fit(text, 236 - x); draw_text(self.cv, x, y + 16, text, INK, PANEL_SHADE, line_h=14)

    def bar(self, x, y, w, frac, cols=GREEN, h=6):
        rounded_box(self.cv, x, y, w, h + 2, 2, PANEL_DARK, INK, PANEL_SHADE, PANEL_DARK)
        n = round((w - 2) * frac)
        if n > 2:
            rounded_box(self.cv, x, y, n + 2, h + 2, 2, self.s.c(cols[1]), INK, self.s.c(cols[2]), self.s.c(cols[0]))

    def done(self):
        out = K.grid_frame(3); out.alpha_composite(self.s.rgba())
        for im, x, y in self.obj:
            out.alpha_composite(im, (x, y))
        return out


SHOTS = {}


def shot(f):
    SHOTS[f.__name__] = f
    return f


# ====================================================================== 1. growing
def plot_scene(crop, wet, watering=False, face="up"):
    w = Wd.farm("growing", people=False)
    w.bed(*B1, back=["Carrots"] * 3 + [crop] + [None] * 2 if crop != "Carrots" else ["Carrots"] * 6, front=["Young"] * 3 + ["Seedling"] * 3,
          wet={(0, "b"), (1, "b"), (2, "b"), (0, "f"), (1, "f"), (2, "f")} | ({(3, "b")} if wet else set()))
    w.player(35, 22, face, watering)
    return screen(w.draw(), 35, 22)


@shot
def grow_1_plant():
    o = plot_scene(None, False)
    menu(o, 18, 1, 11, [("Carrots", "×12"), ("Pak choi", "×10"), ("Wheat", "×20"), ("Never mind", "")], 0)
    say(o, "The soil is soft and loose.\nWhat would you like to plant?", False)
    return o


@shot
def grow_2_water():
    o = plot_scene("Seedling", True, True)
    say(o, "BRENDAN watered the carrots.\nThe soil turned dark and damp.")
    return o


@shot
def grow_3_check():
    o = plot_scene("Young", False)
    say(o, "Carrots. Ripe in about an hour,\nbut the soil's dry. Water them?", False)
    X.yes_no(o)
    return o


@shot
def grow_4_harvest():
    o = plot_scene("Carrots", False)

    def f(cv, x, y):
        draw_text(cv, x + 22, y, "Carrots", INK, PANEL_SHADE, font="narrow"); draw_text(cv, x + 90 - text_width("14/30", "narrow"), y, "14/30", INK, PANEL_SHADE, font="narrow")
    win(o, 1, 1, 12, 2, f); put(o, ICON["carrot"], 10, 8)
    say(o, "BRENDAN picked 4 carrots!\nThey went into the farm store.")
    return o


# ====================================================================== 2. store and crafting
@shot
def craft_1_store():
    s = Screen("FARM STORE", "¥3,240")
    X.keypad(s.cv, 4, 22, "L")
    for i, t in enumerate(("Crops", "Made", "Seeds")):
        s.pill(22 + 46 * i, 18, 44, 14, i == 0)
        s.text(44 + 46 * i - text_width(t, "narrow") // 2, 17, t, INK if i == 0 else INK_SOFT, SELECT_DARK if i == 0 else PANEL_SHADE)
    X.keypad(s.cv, 162, 22, "R")
    for r, (n, i, q, m) in enumerate((("Carrots", "carrot", 14, "up"), ("Wheat", "wheat", 22, None), ("Cabbages", "cabbage", 6, None), ("Pumpkins", "pumpkin", 3, None), ("Aubergines", "aubergine", 30, "down"))):
        y = 34 + 16 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, 15, sel); s.obj.append((ICON[i], 14, y - 1)); s.text(36, y - 1, n, INK, sh)
        s.text(190, y - 1, "%d/30" % q, RED[0] if q == 30 else INK, sh, right=True)
        if m:
            s.tag(204, y + 1, GREEN if m == "up" else RED, m)
    s.scroll(34, 111, 0, 42)
    s.tray("carrot", "Wanted at the next market,\nso they'll sell for half more.", [("A", "Use")], "¥40 each")
    return s.done()


RECIPES = [("Veg box", "vegbox", 3), ("Pickles", "pickles", 5), ("Straw basket", "basket", 2), ("Bread", "bread", 0), ("?????", None, 0)]


def table(cur=0):
    s = Screen("WORK TABLE", "Jobs 1/4", "hammer")
    for r, (n, i, q) in enumerate(RECIPES):
        y = 20 + 18 * r; sel = r == cur; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(6, y, 124, 16, sel); s.text(30, y, n, INK if q else INK_SOFT, sh)
        if i:
            s.obj.append((ICON[i], 10, y))
            s.text(124, y, "×%d" % q, INK if q else INK_SOFT, sh, right=True)
    rounded_box(s.cv, 136, 20, 98, 88, 4, PANEL, INK, WHITE, PANEL_SHADE)
    return s


def needs(s, rows, y0=26):
    s.text(144, y0 - 5, "Needs", INK_SOFT)
    for k, (i, n, have, need) in enumerate(rows):
        y = y0 + 11 + 22 * k
        s.obj.append((ICON[i], 142, y)); s.text(162, y, n)
        s.text(229, y, "%d/%d" % (have, need), GREEN[0] if have >= need else RED[0], right=True)


@shot
def craft_2_table():
    s = table()
    needs(s, (("carrot", "Carrot", 14, 2), ("cabbage", "Cabbage", 6, 1), ("tomato", "Tomato", 3, 1)))
    s.tray("vegbox", "A bit of everything, boxed up.\nTakes an hour. Sells for ¥470.", [("A", "Make"), ("START", "Mix")], "Veg box")
    return s.done()


@shot
def craft_3_mix():
    s = Screen("MIX SOMETHING", "", "hammer")
    for k, i in enumerate(("pumpkin", "flour", None)):
        s.well(38 + 42 * k, 42, i, 17)
        if k < 2:
            s.text(56 + 42 * k, 34, "+", WHITE, INK_SOFT, "normal")
    s.text(144, 34, "=", WHITE, INK_SOFT, "normal")
    disc(s.cv, 186, 42, 21, SELECT_DARK, None); disc(s.cv, 186, 42, 20, SELECT_LIGHT, INK); s.text(183, 34, "?", INK, SELECT_DARK, "normal")
    goods = ["carrot", "wheat", "cabbage", "pumpkin", "aubergine", "tomato", "sweetcorn", "strawberry", "flour", "straw"]
    for k, i in enumerate(goods):
        x, y = 8 + 23 * k, 76
        rounded_box(s.cv, x, y, 21, 30, 3, *((SELECT, INK, SELECT_LIGHT, SELECT_DARK) if i == "flour" else (PANEL, INK, WHITE, PANEL_SHADE)))
        s.obj.append((ICON[i], x + 2, y + 1)); n = str((14, 22, 6, 2, 30, 3, 8, 12, 4, 9)[k])
        draw_text(s.cv, x + 11 - text_width(n, "small") // 2, y + 15, n, INK, SELECT_DARK if i == "flour" else PANEL_SHADE, font="small")
    s.tray(None, "Put in two or three things and see\nif they go together. Nothing's wasted.", [("A", "Add"), ("B", "Take out"), ("START", "Try it")])
    return s.done()


@shot
def craft_4_found():
    s = Screen("MIX SOMETHING", "", "hammer")
    for k in range(16):
        a = math.pi * k / 8
        for r in range(30, 44):
            if (k % 2 == 0 or r < 37):
                s.cv.set(round(120 + math.cos(a) * r), round(60 + math.sin(a) * r), SELECT if k % 2 else SELECT_LIGHT)
    disc(s.cv, 120, 60, 27, SELECT_DARK, None); disc(s.cv, 120, 60, 26, SELECT_LIGHT, INK); disc(s.cv, 120, 60, 21, WHITE, SELECT_DARK)
    s.obj.append((ICON["tart"], 112, 52))
    o = s.done()
    say(o, "Pumpkin and flour… It worked!\nBRENDAN learnt to make pumpkin tart!")
    return o


@shot
def craft_5_batch():
    s = table(1)
    needs(s, (("carrot", "Carrot", 14, 2), ("cabbage", "Cabbage", 6, 1)))
    o = s.done()

    def f(cv, x, y):
        draw_text(cv, x + 4, y, "×3", INK, PANEL_SHADE); draw_text(cv, x + 92 - text_width("¥1,020"), y, "¥1,020", INK, PANEL_SHADE)
    win(o, 17, 11, 12, 2, f)
    say(o, "How many jars of pickles?\nThree will take an hour and a half.", False)
    return o


@shot
def craft_6_jobs():
    s = Screen("JOBS", "3/4", "pot")
    for r, (n, i, w, fr, t) in enumerate((("Pickles ×3", "pickles", "Work table", 1, "Ready"), ("Bread ×4", "bread", "Bakery kitchen", .6, "45 min"), ("Flour ×6", "flour", "Hand mill", .25, "1 h 30"), (None,) * 5)):
        y = 20 + 23 * r; s.pill(6, y, 228, 21, r == 0); sh = SELECT_DARK if r == 0 else PANEL_SHADE
        if not n:
            s.text(34, y + 2, "Free", INK_SOFT); continue
        s.obj.append((ICON[i], 12, y + 2)); s.text(34, y + 2, n, INK, sh); s.text(96, y + 2, w, INK_SOFT, sh)
        if fr == 1:
            s.tag(192, y + 4, GREEN, label="Ready", w=36)
        else:
            s.bar(168, y + 6, 30, fr); s.text(229, y + 2, t, INK, sh, font="small", right=True)
    s.tray("pickles", "Done! Press A to put three\njars in the farm store.", [("A", "Collect")], "Pickles")
    return s.done()


# ====================================================================== 3. market
@shot
def market_1_board():
    w = Wd.farm("growing", people=False); w.player(36, 15, "up"); o = screen(w.draw(), 36, 15)

    def f(cv, x, y):
        draw_text(cv, x + 4, y, "SATURDAY MARKET", ACCENT_DARK, PANEL_SHADE); draw_text(cv, x + 204 - text_width("6 am to 8 pm", "narrow"), y, "6 am to 8 pm", INK_SOFT, PANEL_SHADE, font="narrow")
        cv.hline(x + 4, x + 203, y + 17, PANEL_SHADE)
        for k, (a, b, c) in enumerate((("Wanted", "Carrots", "Half more"), ("Too many", "Aubergines", "40% less"), ("Order", "6 carrots for the baker", "¥360"), ("Order", "2 veg boxes for House 1", "¥1,410"))):
            yy = y + 21 + 16 * k
            draw_text(cv, x + 4, yy, a, INK_SOFT, PANEL_SHADE, font="narrow"); draw_text(cv, x + 52, yy, b, INK, PANEL_SHADE, font="narrow")
            draw_text(cv, x + 204 - text_width(c, "narrow"), yy, c, INK, PANEL_SHADE, font="narrow")
    win(o, 2, 2, 26, 11, f)
    say(o, "It's the notice board.\nTomorrow is market day!")
    return o


@shot
def market_2_stall():
    w = Wd.market(); w.player(20, 18, "up"); w.sprites = [p for p in w.sprites]
    o = screen(w.draw(), 20, 18)
    say(o, "GREENGROCER: Morning! What have\nyou brought me? I'm out of carrots.")
    return o


@shot
def market_3_sell():
    s = Screen("SELL", "¥3,240", "coins")
    for r, (n, i, q, p, m) in enumerate((("Carrots", "carrot", 14, 60, "up"), ("Cabbages", "cabbage", 6, 110, None), ("Aubergines", "aubergine", 30, 66, "down"), ("Veg box", "vegbox", 2, 470, None))):
        y = 20 + 18 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(6, y, 220, 16, sel); s.obj.append((ICON[i], 12, y)); s.text(34, y, n, INK, sh); s.text(130, y, "×%d" % q, INK_SOFT, sh, right=True)
        s.text(196, y, "¥%d" % p, INK, sh, right=True)
        if m:
            s.tag(202, y + 2, GREEN if m == "up" else RED, m)
    s.scroll(20, 107, 0, 60)
    o = s.done()

    def f(cv, x, y):
        draw_text(cv, x + 4, y, "×14", INK, PANEL_SHADE); draw_text(cv, x + 92 - text_width("¥840"), y, "¥840", INK, PANEL_SHADE)
    win(o, 17, 11, 12, 2, f)
    say(o, "Fourteen carrots? Wonderful.\nThat comes to ¥840.", False)
    return o


@shot
def market_4_pitch():
    w = Wd.market(); w.player(25, 8, "down")
    w.who("beauty", 25, 11, "up"); w.who("camper", 27, 11, "left"); w.who("hiker", 22, 11, "right"); w.emote("exclamation", 25, 11)
    o = screen(w.draw(), 25, 10)                                            # the camera slides down two, or the text box hides the customers

    def f(cv, x, y):
        draw_text(cv, x + 2, y, "Takings", INK_SOFT, PANEL_SHADE, font="narrow"); draw_text(cv, x + 86 - text_width("¥1,240", "narrow"), y, "¥1,240", INK, PANEL_SHADE, font="narrow")
        draw_text(cv, x + 2, y + 16, "Left to sell", INK_SOFT, PANEL_SHADE, font="narrow"); draw_text(cv, x + 86 - text_width("9", "narrow"), y + 16, "9", INK, PANEL_SHADE, font="narrow")
    win(o, 1, 1, 11, 4, f)
    say(o, "BEAUTY: Pumpkin tart! Did you make\nthese? I'll have two, please.")
    return o


@shot
def market_5_invest():
    w = Wd.market(); w.player(23, 18, "up"); o = screen(w.draw(), 23, 18)
    win(o, 1, 1, 8, 2, lambda cv, x, y: draw_text(cv, x + 62 - text_width("¥4,080"), y, "¥4,080", INK, PANEL_SHADE))
    say(o, "BAKER: Come in as my partner for\n¥2,000? You could use my kitchen.", False)
    X.yes_no(o)
    return o


# ====================================================================== 4. people, phone, quests
def hearts(cv, x, y, n):
    H = [".kk.kk.", "krrkrrk", "krrrrrk", "krrrrrk", ".krrrk.", "..krk..", "...k..."]
    for k in range(5):
        stamp(cv, x + 10 * k, y, H, {"k": INK, "r": SPARE_A if k < n else WHITE})


@shot
def people_1_gift():
    w = Wd.farm("growing", people=False); w.who("expert_m", 39, 16, "left"); w.player(38, 16, "right"); w.emote("heart", 39, 16)
    o = screen(w.draw(), 38, 16)

    def f(cv):
        Wn.std_frame(cv, 1, 1, 13, 2); draw_text(cv, 12, 8, "SENG", INK, PANEL_SHADE); hearts(cv, 58, 13, 3)
    K.layer(o, f, "orchid", spare_a=(224, 72, 88))
    say(o, "SENG: A pumpkin tart, for me?\nNobody's baked for me in years.")
    return o


@shot
def people_2_contacts():
    C.CONTACTS[:] = [("MOM", "mom", None, "Tosa Port", "home", "", ""), ("UNCLE SENG", "expert_m", "expert_m", "Pinestamp", "new", "Looks after your plots.\nCall him to hear what's ready.",
                     fit("SENG: Your pumpkins are ripe, all\neight. And the store's nearly full!", 214))] + C.CONTACTS[2:]
    was, X.SIL["new"] = X.SIL["new"], ["XX", "XX", "XX", "XX", "..", "XX"]   # the CALL app's "!"; the QUESTS app has its own "new"
    o = C.screen_list(1); X.SIL["new"] = was
    return o


@shot
def people_3_call():
    return C.screen_calling(1, 80)


@shot
def ranch_1_quests():
    s = Q.Sheet(); Q.header(s, "Learning the Ropes", "3/8"); cv = s.cv
    X.keypad(cv, 4, 22, "B"); draw_text(cv, 16, 17, "Back", WHITE, INK_SOFT, font="narrow")
    rounded_box(cv, 52, 19, 184, 12, 3, PANEL_DARK, INK, PANEL_SHADE, PANEL_DARK)
    rounded_box(cv, 54, 21, round(180 * 3 / 8), 8, 2, s.c(GREEN[1]), INK, s.c(GREEN[2]), s.c(GREEN[0]))
    for k in range(1, 8):
        cv.vline(54 + round(180 * k / 8), 21, 28, INK_SOFT)
    Q.rows(s, [(n, t, False, None) for n, t in (("Two of a Kind", "done"), ("Phone a Farmer", "done"), ("The First Fleece", "active"), ("Make Hay", "new"), ("Good Breeding", "locked"))], 2, .3, 40)
    D.track(cv, 230, 35, 236, 111); rounded_box(cv, 231, 46, 5, 46, 1, SELECT, INK, SELECT_LIGHT, SELECT_DARK)
    Q.tray(s, "Ranch", fit("Brush your Wooloo, then sell\nthree fleeces at the market.", 189), "Fleeces 1/3")
    o = K.grid_frame(3); o.alpha_composite(s.rgba()); put(o, ow("wooloo"), 4, 119)
    return o


# ====================================================================== 5. ranch
@shot
def ranch_2_care():
    w = Wd.ranch(); w.sprites = [p for p in w.sprites if p[2] // 16 not in (11, 13)]; w.player(11, 21, "left")
    o = screen(w.draw(), 11, 21)
    menu(o, 18, 3, 11, [("Brush", ""), ("Shear", "Ready"), ("Take along", ""), ("Leave", "")], 1)
    say(o, "BLUEBELL the Wooloo is happy.\nHer fleece is thick and ready.", False)
    return o


@shot
def ranch_3_herd():
    s = Screen("HERD", "6/6", "heart")
    rows = (("BLUEBELL", "wooloo", 3, "Wool"), ("DUMPLING", "wooloo", 2, "Wool"), ("SPARKY", "mareep", 3, None), ("DAISY", "miltank", 4, "Milk"), ("EMBER", "ponyta", 2, None))
    for r, (n, m, st, p) in enumerate(rows):
        y = 20 + 18 * r; sel = r == 3; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(6, y, 220, 16, sel); a = ow(m); top = a.getbbox()[1]; s.obj.append((a.crop((4, top, 28, top + 15)), 10, y)); s.text(38, y, n, INK, sh)
        for k in range(st):
            Q.star(s.s, 112 + 10 * k, y + 3)
        if p:
            s.tag(184, y + 2, BLUE if p == "Milk" else GREEN, label=p, w=36)
    s.scroll(20, 107, 0, 70)
    s.tray(ow("miltank"), "Four pails of milk waiting.\nFed, and very fond of you.", [("A", "Choose")], "Miltank, Lv 26")
    return s.done()


@shot
def ranch_4_pair():
    s = Screen("HATCHERY", "Pair 1", "heart")
    for x, m, n, st in ((58, "ponyta", "EMBER", 2), (182, "ponyta", "CINDER", 4)):
        rounded_box(s.cv, x - 46, 22, 92, 84, 4, PANEL, INK, WHITE, PANEL_SHADE); s.well(x, 50, ow(m), 22)
        s.text(x - text_width(n, "narrow") // 2, 74, n)
        for k in range(st):
            Q.star(s.s, x - 5 * st + 10 * k, 91)
    dk, fc, lt = (s.s.c(c) for c in RED)
    rounded_box(s.cv, 108, 52, 24, 22, 4, fc, INK, lt, dk); X.centred_sil(s.cv, 109, 53, 22, 20, "heart", WHITE, dk)
    s.tray(None, "They seem to like each other.\nCheck for an egg each morning.", [("A", "Swap"), ("B", "Back")], "Egg chance: 50%")
    return s.done()


@shot
def ranch_5_books():
    s = Screen("THE BOOKS", "¥26,400", "book")
    rounded_box(s.cv, 6, 20, 228, 114, 4, PANEL, INK, WHITE, PANEL_SHADE)
    s.text(168, 21, "This market", INK_SOFT, right=True); s.text(228, 21, "Last", INK_SOFT, right=True)
    rows = (("Crops and goods", 9400, 7200), ("Wool, milk and eggs", 11000, 8650), ("Orders", 3500, 0), ("Wages", -2400, -2400), ("Feed and upkeep", -1550, -1900), ("Loan", -1100, -1100))
    f = lambda v: ("-" if v < 0 else "") + "¥{:,}".format(abs(v))                                                                                                  # noqa: E731
    for k, (n, a, b) in enumerate(rows):
        y = 34 + 13 * k
        s.text(14, y, n); s.text(168, y, f(a), RED[0] if a < 0 else INK, right=True); s.text(228, y, f(b), RED[0] if b < 0 else INK_SOFT, right=True)
    s.cv.hline(12, 227, 115, PANEL_DARK)
    s.text(14, 116, "PROFIT", INK, font="normal"); s.text(168, 116, f(sum(r[1] for r in rows)), GREEN[0], font="normal", right=True); s.text(228, 116, f(sum(r[2] for r in rows)), GREEN[0], right=True)
    D.tray(s.cv, 138, seam=False)
    x = 8
    for k, l in (("A", "Pay in or take out"), ("START", "Wages")):
        kw = 8 if k == "A" else 24
        X.keypad(s.cv, x, 145, k); draw_text(s.cv, x + kw + 4, 141, l, INK, PANEL_SHADE, font="narrow"); x += kw + 18 + text_width(l, "narrow")
    return s.done()


# ====================================================================== 6. clearing the land
def tm_icon():
    im = Image.open(os.path.join(ROOT, "graphics/items/icons/hm.png")); p = os.path.join(ROOT, "graphics/items/icon_palettes/normal_tm_hm.pal")
    im = K.sheet_rgba(im, K.load_jasc(p)); im = im.crop(im.getbbox())
    return im.resize((16, 16), 0) if max(im.size) > 18 else im


@shot
def land_0_reward():
    w = Wd.farm("growing", people=False, land=0); w.player(37, 16, "right"); w.who("expert_m", 38, 16, "left"); o = screen(w.draw(), 37, 16)
    win(o, 1, 1, 12, 2, lambda cv, x, y: draw_text(cv, x + 24, y, "HM01 Cut", INK, PANEL_SHADE, font="narrow")); put(o, tm_icon(), 10, 8)
    say(o, "SENG: Sown, grown and sold! Take\nthis. There's more land out there.")
    return o


@shot
def land_1_cut():
    w = Wd.farm("new", people=False); w.player(28, 16, "left"); w.mon("farfetchd", 29, 16, "left"); o = screen(w.draw(), 28, 16)
    say(o, "Thick brush. It could be cut down.\nAsk FARFETCH'D to clear it?", False)
    X.yes_no(o)
    return o


@shot
def land_2_cleared():
    w = Wd.farm("new", people=False, land=1, keep=lambda x, y: x < 17 or y > 26)
    w.player(22, 22, "left"); w.mon("farfetchd", 20, 22, "left"); o = screen(w.draw(), 21, 22)
    say(o, "FARFETCH'D used CUT!\nThere's an old bed under here!")
    return o


@shot
def land_3_scyther():
    w = Wd.farm("new", people=False, land=1); w.player(19, 14, "up"); w.who("expert_m", 20, 14, "left"); o = screen(w.draw(), 19, 14)
    say(o, "SENG: CUT won't get through that.\nA Scyther, now. That'd do it.")
    return o


@shot
def land_4_coat():
    w = Wd.farm("new", people=False, land=2); w.player(16, 10, "right"); w.who("expert_m", 17, 10, "left"); w.mon("scyther", 14, 10, "right"); o = screen(w.draw(), 16, 10)
    say(o, "SENG: This was in the old shed.\nTry it on that Scyther of yours.")
    win(o, 1, 1, 12, 2, lambda cv, x, y: draw_text(cv, x + 22, y, "Metal Coat", INK, PANEL_SHADE, font="narrow"))
    im = Image.open(os.path.join(ROOT, "graphics/items/icons/metal_coat.png")); p = os.path.join(ROOT, "graphics/items/icon_palettes/metal_coat.pal")
    im = K.sheet_rgba(im, K.load_jasc(p) if os.path.exists(p) else None); put(o, im.crop(im.getbbox()).resize((16, 16), 0) if max(im.crop(im.getbbox()).size) > 18 else im.crop(im.getbbox()), 10, 8)
    return o


@shot
def land_5_scizor():
    w = Wd.farm("new", people=False, land=3, keep=lambda x, y: x < 8 or y > 24)
    w.player(14, 20, "left"); w.mon("scizor", 9, 20, "left"); o = screen(w.draw(), 11, 20)
    say(o, "SCIZOR crushed the rocks between\nits pincers!")
    return o


@shot
def land_6_level():
    w = Wd.farm("new", people=False, land=3); w.player(20, 29, "down"); w.mon("scizor", 22, 29, "down"); o = screen(w.draw(), 20, 29)

    def f(cv, x, y):
        draw_text(cv, x + 4, y, "SCIZOR", INK, PANEL_SHADE, font="narrow"); draw_text(cv, x + 92 - text_width("Lv 43/50", "narrow"), y, "Lv 43/50", INK, PANEL_SHADE, font="narrow")
    win(o, 1, 1, 12, 2, f)
    say(o, "SCIZOR can't shift these old trees.\nIt might manage at level 50.")
    return o


@shot
def land_7_hearts():
    s = Screen("THE NORTH PATH", "7/8", "heart")
    P8 = (("Uncle Seng", 5), ("Baker", 4), ("Beekeeper", 4), ("Pine carver", 4), ("House 1", 5), ("House 2", 4), ("Miller", 4), ("Seed seller", 3))
    H = [".kk.kk.", "krrkrrk", "krrrrrk", "krrrrrk", ".krrrk.", "..krk..", "...k..."]
    red = s.s.c((224, 72, 88))
    for k, (n, h) in enumerate(P8):
        x, y = 5 + 116 * (k % 2), 20 + 22 * (k // 2); s.pill(x, y, 114, 19, h < 4); s.text(x + 6, y + 1, n, INK, SELECT_DARK if h < 4 else PANEL_SHADE)
        for i in range(5):
            stamp(s.cv, x + 72 + 8 * i, y + 6, H, {"k": INK, "r": red if i < h else WHITE})
    s.tray(None, "One more heart with the seed seller,\nand the whole town will lend a hand.", [("B", "Back")], "Four hearts each")
    return s.done()


@shot
def land_8_together():
    w = Wd.farm("new", people=False, land=5, keep=lambda x, y: y < 5)
    for n, x, y, f in (("expert_m", 23, 7, "right"), ("woman_1", 26, 7, "left"), ("hiker", 24, 6, "up"), ("camper", 26, 5, "left"), ("beauty", 23, 5, "right"), ("man_3", 23, 9, "right"), ("woman_5", 26, 9, "left"), ("fat_man", 24, 9, "up")):
        w.who(n, x, y, f)
    w.mon("scizor", 25, 6, "up"); w.player(25, 8, "up"); o = screen(w.draw(), 25, 8)
    say(o, "SENG: All together now!\nOne, two… HEAVE!")
    return o


# ====================================================================== 7. rice
def rice(state, stages, sprites, cam):
    w = T.terraces(state, stages)
    for n, *a in sprites:
        getattr(w, n)(*a)
    return screen(w.draw(), *cam)


LOW = {(3, 1): None, (2, 0): "Young", (2, 1): "Young"}


@shot
def rice_1_rebuild():
    o = rice(1, {(3, 0): "Seedling"}, [("player", 15, 16, "up"), ("who", "expert_m", 18, 16, "left")], (16, 16))
    say(o, "SENG: One terrace up, three to go.\nRebuild the next one for ¥4,000?", False)
    X.yes_no(o)
    return o


@shot
def rice_2_plant():
    o = rice(2, {**LOW, (3, 0): None}, [("player", 14, 18, "up")], (14, 18))
    menu(o, 18, 1, 11, [("Rice", "×8"), ("Never mind", "")], 0)
    say(o, "The paddy's full of water.\nPlant the whole strip?", False)
    return o


@shot
def rice_3_grow():
    o = rice(2, {**LOW, (3, 0): "Seedling"}, [("player", 14, 18, "up")], (14, 18))
    say(o, "Rice. Ripe in about two hours.\nThe paddy waters it for you.")
    return o


@shot
def rice_4_harvest():
    o = rice(4, {(3, 0): "Ripe", (3, 1): "Ripe", (2, 0): "Ripe", (2, 1): "Young", (1, 0): "Young", (1, 1): "Seedling"}, [("player", 14, 18, "up"), ("who", "expert_m", 18, 17, "left")], (14, 18))
    win(o, 1, 1, 12, 2, lambda cv, x, y: (draw_text(cv, x + 22, y, "Rice", INK, PANEL_SHADE, font="narrow"), draw_text(cv, x + 90 - text_width("24/30", "narrow"), y, "24/30", INK, PANEL_SHADE, font="narrow")))
    put(o, ICON["rice"], 10, 8)
    say(o, "BRENDAN cut 16 bundles of rice!\nThey went into the farm store.")
    return o


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    ripe = {(k, s): v for k, v in enumerate(("Seedling", "Young", "Ripe", "Ripe")) for s in (0, 1)}
    maps = [("map_1_new", Wd.farm("new")), ("map_2_growing", Wd.farm("growing")), ("map_3_full", Wd.farm("full")), ("map_4_market", Wd.market()), ("map_5_ranch", Wd.ranch())]
    maps += [("land_%d" % k, Wd.farm("new", k == 0, k)) for k in range(6)]
    maps += [("terraces_1", T.terraces(1, {(3, 0): "Seedling"}, [("who", "expert_m", 18, 21, "left"), ("player", 17, 21, "right")])),
             ("terraces_2", T.terraces(4, {**ripe, (0, 1): None, (1, 1): "Seedling", (2, 1): "Young"}, [("who", "expert_m", 15, 23, "right"), ("player", 12, 18, "up")]))]
    for n, w in maps:
        w.draw().convert("RGB").save(os.path.join(OUT, n + ".png"))
    for n, f in SHOTS.items():
        im = f(); assert im.size == (240, 160), n
        im.convert("RGB").save(os.path.join(OUT, n + ".png"))
    print(len(SHOTS), "screens and", len(maps), "maps")
