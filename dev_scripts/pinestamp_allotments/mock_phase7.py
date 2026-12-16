"""Phase 7's mockups: the store and crafting screens, the player's pitch and the harvest festival.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase7.py   -> mockups/phase7_*.png, touches nothing else"""
import sys
from mock_screens import *                                                  # noqa: F401,F403
import mock_screens as M
import goods_icons as GI
import goods_icons2
from PIL import ImageDraw, ImageFont

NEW, GROWING = GI.icons(), GI.icons(growing=True)
ICON.clear(); ICON.update(goods_icons2.icons())                                  # the approved ones
NAMES = {"carrots": "Carrots", "pak_choi": "Pak choi", "cabbages": "Cabbages", "pumpkins": "Pumpkins", "strawberries": "Strawberries", "wheat": "Wheat", "sweetcorn": "Sweetcorn",
         "tomatoes": "Tomatoes", "aubergines": "Eggant Berries", "straw": "Straw", "vegbox": "Veg boxes", "pickles": "Pickles", "basket": "Baskets", "flour": "Flour", "bread": "Bread",
         "tart": "Pumpkin tarts", "strawberry_jam": "Strawberry jam", "berry_jam": "Blukberry jam", "corn_kueh": "Corn kueh", "sambal": "Sambal Eggant", "rice": "Rice",
         "rice_flour": "Rice flour", "rice_dumplings": "Rice dumplings", "pumpkin_kueh": "Pumpkin kueh", "kaya_toast": "Kaya Toast"}


ROW = 20                                                                    # the jars are 20 tall, the Bag's own size


def put_icon(s, i, cx, cy):
    s.obj.append((ICON[i], cx - ICON[i].width // 2, cy - ICON[i].height // 2))


Screen.put_icon = put_icon


def tabs(s, names, on, w=46):
    X.keypad(s.cv, 4, 22, "L")
    for i, t in enumerate(names):
        s.pill(22 + (w + 2) * i, 18, w, 14, i == on)
        s.text(22 + (w + 2) * i + w // 2 - text_width(t, "narrow") // 2, 17, t, INK if i == on else INK_SOFT, SELECT_DARK if i == on else PANEL_SHADE)
    X.keypad(s.cv, 26 + (w + 2) * len(names), 22, "R")


def store(tab, rows, cur, scroll, tray):
    s = Screen("FARM STORE", "¥24,350")
    tabs(s, ("Crops", "Made", "Seeds"), tab)
    for r, (i, q, m) in enumerate(rows):
        y = 34 + ROW * r; sel = r == cur; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, ROW - 1, sel); s.put_icon(i, 22, y + ROW // 2 - 1); s.text(36, y + 1, NAMES[i], INK, sh)
        s.text(190, y + 1, "%d/99" % q, RED[0] if q == 99 else INK, sh, right=True)
        if m:
            s.tag(204, y + 3, GREEN if m == "up" else RED, m)
    s.scroll(34, 111, *scroll)
    s.tray(*tray)
    return s.done()


def craft(title, tab, right="Jobs 1/4", names=("Make", "Mix", "Jobs")):
    s = Screen(title, right, "hammer" if title == "WORK TABLE" else "pot")
    tabs(s, names, tab)
    return s


def recipes(s, rows, cur, scroll=None):
    for r, (i, q) in enumerate(rows):
        y = 34 + ROW * r; sel = r == cur; sh = SELECT_DARK if sel else PANEL_SHADE; fg = INK if q else INK_SOFT
        s.pill(6, y, 124, ROW - 1, sel); s.put_icon(i, 19, y + ROW // 2 - 1); s.text(31, y + 1, NAMES[i], fg, sh); s.text(124, y + 1, "×%d" % q, fg, sh, right=True)
    if scroll:
        D.track(s.cv, 132, 34, 138, 111); rounded_box(s.cv, 133, 35 + scroll[0], 5, scroll[1], 1, SELECT, INK, SELECT_LIGHT, SELECT_DARK)


def need(s, rows):
    rounded_box(s.cv, 142, 34, 92, 78, 4, PANEL, INK, WHITE, PANEL_SHADE)
    s.text(149, 34, "For each one", INK_SOFT)
    for k, (i, have, n) in enumerate(rows):
        y = 51 + 20 * k
        s.put_icon(i, 157, y + 8); s.text(170, y, "×%d" % n)
        s.text(228, y, "%d left" % have if have >= n else "Only %d" % have, GREEN[0] if have >= n else RED[0], right=True)


def s1_store_crops():
    return store(0, (("carrots", 14, "up"), ("pak_choi", 22, None), ("pumpkins", 99, None), ("strawberries", 30, "down")), 0, (0, 34),
                 ("carrots", "Wanted at Saturday's market,\nso they'll sell for half more.", [], "¥40 each, at the greengrocer's"))


def s2_store_made():
    return store(1, (("pickles", 5, None), ("bread", 8, None), ("strawberry_jam", 6, None), ("berry_jam", 2, None)), 1, (18, 29),
                 ("bread", "A Farmhouse Loaf, once it's in\nthe Bag. It restores 80 HP.", [("A", "To the Bag")], "¥215 each, at the bakery"))


def s3_table():
    s = craft("WORK TABLE", 0); recipes(s, (("vegbox", 3), ("pickles", 5), ("basket", 2)), 0)
    need(s, (("carrots", 14, 2), ("cabbages", 6, 1), ("tomatoes", 3, 1)))
    s.tray("vegbox", "A bit of everything, boxed up.\nTakes 1 h each.", [("A", "Make")], "¥470 each, at the greengrocer's")
    return s.done()


def s4_kitchen():
    s = craft("KITCHEN", 0, names=("Make", "Jobs")); recipes(s, (("corn_kueh", 5), ("rice_dumplings", 4), ("pumpkin_kueh", 5), ("kaya_toast", 5)), 2, (28, 48))
    need(s, (("pumpkins", 99, 1), ("rice_flour", 9, 1)))
    s.tray("pumpkin_kueh", "Steamed on a banana leaf.\nTakes 1 h each.", [("A", "Make")], "¥560 each, at the kueh cart")
    return s.done()


def s5_batch():
    s = craft("WORK TABLE", 0); recipes(s, (("vegbox", 3), ("pickles", 5), ("basket", 2)), 1)
    need(s, (("carrots", 14, 2), ("cabbages", 6, 1)))
    rounded_box(s.cv, 148, 92, 80, 16, 4, SELECT, INK, SELECT_LIGHT, SELECT_DARK)
    s.text(188 - text_width("×3", "narrow") // 2, 92, "×3", INK, SELECT_DARK)
    for dx, t in ((152, "left"), (218, "right")):
        for k in range(4):
            s.cv.vline(dx + (k if t == "left" else 3 - k), 100 - k, 100 + k, INK)
    s.tray("pickles", "How many? Three will take\n1 h 30 min, and sell for ¥1,020.", [("A", "Start"), ("B", "Back")], "Pickles")
    return s.done()


def s6_mix():
    s = craft("WORK TABLE", 1)
    for k, i in enumerate(("pumpkins", "rice_flour", None)):
        s.well(40 + 40 * k, 55, i, 15)
        if k < 2:
            s.text(57 + 40 * k, 47, "+", WHITE, INK_SOFT, "normal")
    s.text(141, 47, "=", WHITE, INK_SOFT, "normal")
    disc(s.cv, 178, 55, 18, SELECT_DARK, None); disc(s.cv, 178, 55, 17, SELECT_LIGHT, INK); s.text(175, 47, "?", INK, SELECT_DARK, "normal")
    for k, (i, n) in enumerate((("tomatoes", 3), ("aubergines", 30), ("straw", 9), ("vegbox", 1), ("rice", 24), ("rice_flour", 8), ("flour", 12), ("pickles", 8))):
        x, y = 15 + 26 * k, 76; sel = i == "rice_flour"
        rounded_box(s.cv, x, y, 24, 34, 3, *((SELECT, INK, SELECT_LIGHT, SELECT_DARK) if sel else (PANEL, INK, WHITE, PANEL_SHADE)))
        s.put_icon(i, x + 12, y + 11)
        draw_text(s.cv, x + 12 - text_width(str(n), "small") // 2, y + 20, str(n), INK, SELECT_DARK if sel else PANEL_SHADE, font="small")
    for x0, d in ((6, 1), (233, -1)):
        for k in range(5):
            s.cv.vline(x0 + d * k, 93 - k, 93 + k, SELECT)
    s.tray(None, "Put in two or three things and see\nif they go together. Nothing's used up.", [("A", "Add"), ("B", "Take out"), ("START", "Try it")], "Rice flour")
    return s.done()


def s7_found():
    s = craft("WORK TABLE", 1)
    for k in range(16):
        a = math.pi * k / 8
        for r in range(28, 40):
            if k % 2 == 0 or r < 34:
                s.cv.set(round(120 + math.cos(a) * r), round(74 + math.sin(a) * r), SELECT if k % 2 else SELECT_LIGHT)
    disc(s.cv, 120, 74, 25, SELECT_DARK, None); disc(s.cv, 120, 74, 24, SELECT_LIGHT, INK); disc(s.cv, 120, 74, 18, WHITE, SELECT_DARK)
    s.obj.append((ICON["pumpkin_kueh"], 112, 66))
    s.tray("pumpkin_kueh", "It works! It'll need a stove, and\nthe cottage has one.", [("A", "Next")], "New recipe: Pumpkin kueh")
    return s.done()


def s8_jobs():
    s = craft("WORK TABLE", 2, "Jobs 3/4")
    for r, (n, i, w, fr, t) in enumerate((("Pickles ×3", "pickles", "Table", 1, "Ready"), ("Bread ×4", "bread", "Kitchen", .6, "45 min"), ("Rice flour ×5", "rice_flour", "Hand mill", .25, "1 h 5 min"), (None,) * 5)):
        y = 34 + 20 * r; s.pill(6, y, 228, 18, r == 0); sh = SELECT_DARK if r == 0 else PANEL_SHADE
        if not n:
            s.text(34, y + 1, "Free", INK_SOFT); continue
        s.put_icon(i, 20, y + 9); s.text(34, y + 1, n, INK, sh); s.text(106, y + 1, w, INK_SOFT, sh)
        if fr == 1:
            s.tag(192, y + 3, GREEN, label="Ready", w=36)
        else:
            s.bar(152, y + 5, 30, fr); s.text(229, y + 1, t, INK, sh, font="small", right=True)
    s.tray("pickles", "All done! They'll go into the\nfarm store.", [("A", "Collect")], "Pickles")
    return s.done()


# ---------------------------------------------------------------- the town, and what the game's night does to it
NIGHT = tuple(int(v * 256) / 256 for v in (.456, .456, .615)); GLOW = (248, 184, 56)        # colour 0 of these palettes, which their .pla files ask for
LIT = {7: (9, 10), 11: (1, 2, 3, 4, 9, 10)}                                   # the .pla files: colours that shine instead of going dark
FEST_LIT = {**LIT, 12: (8, 9, 11, 12)}                                     # and the lanterns, moved to palette 12, where no stall shares their colours
LANTERN_PAL = {8: (246, 139, 115), 9: (222, 65, 65), 10: (156, 41, 65), 11: (255, 238, 139), 12: (246, 189, 65), 13: (213, 115, 49), 14: (172, 180, 197), 15: (106, 115, 139)}


class Lanterns:
    """the festival's tiles with the lantern strings moved onto palette 12, whose colours 8 to 15 nothing in this tileset uses"""
    def __init__(self, pair):
        self.p = pair; kit = KIT["pinestamp_festival"]["prefabs"]
        self.ids = {int(c.split("/")[0], 16) for n, r in kit.items() if n.startswith("Lanterns going north") for q in r for c in q}

    def __getattr__(self, n):
        return getattr(self.p, n)

    def render_meta(self, *a):
        return Wd.tsio.Pair.render_meta(self, *a)

    def render_entry(self, *a, **k):
        return Wd.tsio.Pair.render_entry(self, *a, **k)

    def pal(self, n):
        q = list(self.p.pal(n))
        for i, c in LANTERN_PAL.items() if n == 12 else ():
            q[i] = c
        return q

    def meta(self, m):
        e = self.p.meta(m)
        return [v & 0xFFF | 12 << 12 if v >> 12 == 8 and {c for r in self.p.tile(v & 1023) for c in r} & {8, 9, 10, 11, 12, 13} else v for v in e] if m in self.ids else e


class Night:
    """a tileset pair as the game tints it after dark (TimeMixPalettes in src/palette.c)"""
    def __init__(self, pair, lit):
        self.p, self.lit = pair, lit

    def __getattr__(self, n):
        return getattr(self.p, n)

    def render_meta(self, *a):
        return Wd.tsio.Pair.render_meta(self, *a)                           # so that it asks this class for its colours

    def render_entry(self, *a, **k):
        return Wd.tsio.Pair.render_entry(self, *a, **k)

    def pal(self, n):
        return [tuple(int(c + (g - c) / 2) for c, g in zip(col, GLOW)) if i in self.lit.get(n, ()) and n > 5 else tuple(int(c * k) for c, k in zip(col, NIGHT)) for i, col in enumerate(self.p.pal(n))]


def town(day, night=False, lit=None, people=True):
    """the town from its own layout script, which matches the installed map block for block. The player's stall stands where Grand Table did"""
    import town_layouts as TL
    t = TL.town_b(day, farm=True); rel = "pinestamp_festival" if day == "festival" else "pinestamp"
    w = Wd.World(t.w, t.h, rel); w.g = {k: v[0] for k, v in t.g.items()}
    orange = [[int(c.split("/")[0], 16) for c in r] for r in KIT["pinestamp"]["prefabs"]["Stall: Sweetcorn, aubergine and squash"]]
    if day == "festival":                                                   # the spare stall isn't in the festival's tiles yet
        src = Wd.tsio.Pair("primary/general", "secondary/pinestamp"); n = 2000; pair = w.pair; extra = {}
        for j, r in enumerate(orange):
            for i, m in enumerate(r):
                extra[n] = m; w.g[13 + i, 13 + j] = n; n += 1

        class Both:
            def pal(self, k): return pair.pal(k)
            def attr(self, m): return src.attr(extra[m]) if m in extra else pair.attr(m)
            def meta(self, m): return [(e & ~1023 | (e & 1023)) if (e & 1023) < 512 else (e, "src") for e in src.meta(extra[m])] if m in extra else pair.meta(m)
        w.extra = {(x, y): src for x in range(13, 16) for y in range(13, 17)}; w.orange = (src, orange)
        for (x, y) in w.extra:
            w.g[x, y] = 1
    else:
        for j, r in enumerate(orange):
            for i, m in enumerate(r):
                w.g[13 + i, 13 + j] = m
        w.orange = None
    w.people = t.people
    if people:
        for n, x, y in t.people:
            if n != "expert_m.png":
                w.who(n[:-4], x, y)
    w.night, w.lit = night, lit or LIT
    return w


def paint(w):
    """World.draw, with the spare stall laid in and the night put over it"""
    day_pair = w.pair; w.pair = Night(day_pair, w.lit) if w.night else day_pair
    sprites, w.sprites = w.sprites, []
    base = w.draw()
    if w.orange:
        src, ids = w.orange; sp = Night(src, w.lit) if w.night else src; o = Wd.World(3, 4, "pinestamp"); o.pair = sp
        o.g = {(i, j): m for j, r in enumerate(ids) for i, m in enumerate(r)}; base.paste(o.draw(), (13 * 16, 13 * 16))
    if w.night:
        sprites = [(a, tint(s) if a < 9999 else s, x, y) for a, s, x, y in sprites]
    top = top_layer(w)
    for a, s, x, y in sorted(sprites, key=lambda p: p[0]):
        if a < 9999:
            base.paste(s, (x, y), s)
    base.alpha_composite(top)
    for a, s, x, y in sprites:
        if a == 9999:
            base.paste(s, (x, y), s)
    w.pair, w.sprites = day_pair, sprites
    return base


def tint(s):
    out = s.copy()
    for y in range(s.height):
        for x in range(s.width):
            p = s.getpixel((x, y))
            if p[3]:
                out.putpixel((x, y), tuple(int(c * k) for c, k in zip(p, NIGHT)) + (255,))
    return out


def top_layer(w):
    top = Image.new("RGBA", (w.w * 16, w.h * 16))
    cells = [(x, y, w.pair, m) for (x, y), m in w.g.items()]
    if w.orange:
        src, ids = w.orange; sp = Night(src, w.lit) if w.night else src
        cells += [(13 + i, 13 + j, sp, m) for j, r in enumerate(ids) for i, m in enumerate(r)]
    for x, y, pair, m in cells:
        if pair.attr(m) >> 12:
            continue
        for i, e in enumerate(pair.meta(m)[4:]):
            t, cols = pair.tile(e & 1023), pair.pal(e >> 12)
            for b in range(8):
                for a in range(8):
                    c = t[7 - b if e >> 11 & 1 else b][7 - a if e >> 10 & 1 else a]
                    if c:
                        top.putpixel((x * 16 + i % 2 * 8 + a, y * 16 + i // 2 * 8 + b), cols[c] + (255,))
    return top


def panel(o, rows, tx=1, ty=1, tw=12):
    def f(cv, x, y):
        for k, (a, b) in enumerate(rows):
            draw_text(cv, x + 2, y + 16 * k, a, INK_SOFT, PANEL_SHADE, font="narrow"); draw_text(cv, x + tw * 8 - 2 - text_width(b, "narrow"), y + 16 * k, b, INK, PANEL_SHADE, font="narrow")
    win(o, tx, ty, tw, 2 * len(rows), f)


# ---------------------------------------------------------------- the pitch
def p1_town():
    w = town("market"); w.player(14, 15, "down"); w.who("beauty", 14, 17, "up"); w.who("camper", 16, 17, "left"); w.who("hiker", 17, 17, "left")
    return paint(w).crop((4 * 16, 8 * 16, 34 * 16, 28 * 16))


def p2_open():
    w = town("market"); w.player(14, 17, "up"); o = screen(paint(w), 14, 17)
    say(o, "Your pitch, on the village green.\nOpen up for the day?", False); X.yes_no(o)
    return o


def p3_setup():
    s = Screen("YOUR PITCH", "3 of 3", "coins")
    for r, (i, q, p, on) in enumerate((("tart", 4, 594, "Fair"), ("strawberry_jam", 6, 462, "High"), ("corn_kueh", 2, 605, None), ("sambal", 3, 572, None), ("pumpkin_kueh", 10, 677, "Fair"))):
        y = 20 + 18 * r; sel = r == 4; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(6, y, 220, 16, sel); s.obj.append((ICON[i], 11, y)); s.text(32, y, NAMES[i], INK, sh); s.text(128, y, "×%d" % q, INK_SOFT, sh, right=True)
        s.text(166, y, "¥%d" % p, INK, sh, right=True)
        if on:
            s.tag(186, y + 2, GREEN if on == "Fair" else GOLD, label=on, w=28)
        if sel:
            for x0, d in ((177, 1), (222, -1)):
                for k in range(4):
                    s.cv.vline(x0 + d * k, y + 8 - k, y + 8 + k, INK)
    s.scroll(20, 109, 52, 34)
    s.tray("pumpkin_kueh", "The best price on the green.\nMost people will take one or two.", [("A", "Take off"), ("START", "Open")], "Fair price")
    return s.done()


def p4_customer():
    w = town("market"); w.player(14, 15, "down"); w.who("beauty", 14, 17, "up"); w.who("camper", 16, 17, "left"); w.who("hiker", 17, 17, "left"); w.emote("exclamation", 14, 17)
    o = screen(paint(w), 14, 17); panel(o, (("Takings", "¥2,708"), ("Shoppers", "4 of 10")))
    say(o, "Pumpkin kueh! Did you make these?\nI'll have two, please.")
    return o


def p5_dear():
    w = town("market"); w.player(14, 15, "down"); w.who("camper", 14, 17, "up"); w.who("hiker", 17, 17, "left")
    o = screen(paint(w), 14, 17); panel(o, (("Takings", "¥4,062"), ("Shoppers", "5 of 10")))
    say(o, "¥462 for strawberry jam?\nI'd better ask at home first.")
    return o


def p6_close():
    w = town("market"); w.player(14, 17, "up"); o = screen(paint(w), 14, 17); panel(o, (("Takings", "¥9,840"), ("Sold", "15 goods")))
    say(o, "That's everybody for today!\nBRENDAN packed up the pitch.")
    return o


# ---------------------------------------------------------------- the festival
KEEPERS = (("woman_1", 20, 16), ("expert_f", 23, 16), ("man_3", 26, 16), ("cook", 29, 16), ("chef", 20, 23), ("hawker_f", 22, 23), ("girl_1", 26, 23), ("fat_man", 29, 23))
GUESTS = (("lass", 24, 19, "down"), ("little_boy", 22, 18, "up"), ("expert_m", 19, 11, "down"), ("old_woman", 23, 11, "down"), ("old_man", 25, 11, "left"), ("hiker", 26, 25, "up"))


def festival(night=False, lit=None, folk=True, lanterns=True):
    w = town("festival", night, lit, people=False)
    if lanterns:
        w.pair = Lanterns(w.pair)
        for x in (18, 31):
            for y in (13, 19):                                              # the lower string hangs from the upper one's last post
                for j, r in enumerate(KIT["pinestamp_festival"]["prefabs"]["Lanterns going north, 5 cells"]):
                    w.g[x, y + j] = int(r[0].split("/")[0], 16)
    for n, x, y in KEEPERS:
        w.who(n, x, y)
    if folk:
        for n, x, y, f in GUESTS:
            try:
                w.who(n, x, y, f)
            except FileNotFoundError:
                w.who("expert_f", x, y, f)
    return w


def f_map(night, lit=None, lanterns=True):
    w = festival(night, lit, lanterns=lanterns); w.player(16, 9, "down")
    return paint(w).crop((4 * 16, 4 * 16, 40 * 16, 30 * 16))


def f1_thanks():
    w = festival(folk=False); w.player(16, 13, "up")
    for n, x, y, f in (("expert_m", 16, 11, "down"), ("woman_1", 17, 11, "down"), ("cook", 18, 11, "down"), ("expert_f", 19, 12, "left"), ("man_3", 17, 10, "down"), ("lass", 16, 10, "down"), ("old_man", 18, 10, "down")):
        w.who(n, x, y, f) if os.path.exists(os.path.join(Wd.PICS, "people", n + ".png")) else w.who("expert_f", x, y, f)
    o = screen(paint(w), 16, 12); say(o, "SENG: We haven't had one of these in\ntwenty years. This is for you, {PLAYER}!".replace("{PLAYER}", "BRENDAN").replace("SENG: We", "We"))
    return o


def f2_rings(night=True):
    w = festival(night, FEST_LIT); w.player(28, 18, "up"); o = screen(paint(w), 28, 18).convert("RGBA")
    d = ImageDraw.Draw(o); x, y = 112 + 14, 72 - 18                          # the ring, sliding along the counter
    d.ellipse((x - 1, y, x + 12, y + 6), outline=(255, 255, 255, 255)); d.ellipse((x, y + 1, x + 11, y + 5), outline=(213, 49, 65, 255))
    panel(o, (("Rings", "2"), ("On a peg", "1")), tw=9)
    say(o, "Press A when the ring is over\na peg!", False)
    return o


def f3_show():
    w = festival(); w.player(24, 20, "up"); w.emote("exclamation", 24, 19); o = screen(paint(w), 24, 20)
    say(o, "First prize in the Harvest Show goes to\nBRENDAN's pumpkin kueh!")
    return o


def f4_pitch():
    w = festival(True, FEST_LIT); w.player(14, 15, "down"); w.who("beauty", 14, 17, "up"); w.who("camper", 16, 17, "left"); o = screen(paint(w), 14, 17)
    panel(o, (("Takings", "¥5,416"), ("Shoppers", "9 of 15"))); say(o, "I came for the lanterns, but that\npumpkin tart does look good.")
    return o


# ---------------------------------------------------------------- a stall of the player's own
def stall_town(art, day="market", night=False):
    """the town with one of the new stalls in place of the orange one, and the player behind it"""
    w = festival(night, FEST_LIT) if day == "festival" else town(day); w.orange = None
    for x in range(13, 16):
        for y in range(13, 17):
            w.g[x, y] = 1
    im = paint(w); b, f = art(); me = Wd.strip(os.path.join(Wd.PICS, "people/brendan/walking.png"), 0); me = tint(me) if night else me
    for lay in (b, me, f):
        if lay is me:
            im.alpha_composite(me, (14 * 16, 14 * 16)); continue
        for y in range(lay.h):
            for x in range(lay.w):
                if lay.px[y][x]:
                    im.putpixel((13 * 16 + x, 13 * 16 + y), (tuple(int(c * k) for c, k in zip(lay.px[y][x], NIGHT)) if night else tuple(lay.px[y][x])) + (255,))
    return im


def stall_board():
    import pitch_stall as Q
    cells = []
    for k, n, f in Q.IDEAS:
        new, free, clash = Q.new_tiles(f(), "pinestamp"); fest = Q.new_tiles(f(), "pinestamp_festival"); assert not clash
        cells.append(("%s%s: %s. %d new tiles; %d free in the town's set, %d in the festival's" % (k, " (recommended)" if k == "A" else "", n, new, free, fest[1]), stall_town(f).crop((9 * 16, 11 * 16, 32 * 16, 20 * 16))))
    board("phase7_7_pitch_stall.png", "A stall of your own", "Instead of Tycoon Lee's orange one. Same stand as the other stalls, with pumpkins, jam and cabbages on the counter", cells, 1, 3)


# ---------------------------------------------------------------- aubergines become Eggant Berries
def eggant_board():
    import eggant as E
    shots = []
    for after in (False, True):
        w = Wd.farm("full"); x0, y0 = Wd.B1
        if after:
            w.pair = E.After(w.pair, "pinestamp_allotments")
        farm = w.draw().crop(((x0 - 1) * 16, y0 * 16, (x0 + 10) * 16, (y0 + 8) * 16))
        t = town("market"); t.pair = E.After(t.pair, "pinestamp") if after else t.pair
        kit = KIT["pinestamp"]["prefabs"]["Allotment surplus mat"]
        for j, r in enumerate(kit):
            for i, c in enumerate(r):
                t.g[18 + i, 11 + j] = int(c.split("/")[0], 16)
        im = t.draw().crop((12 * 16, 10 * 16, 23 * 16, 18 * 16)); out = Image.new("RGB", (farm.width * 2 + 4, farm.height), (32, 32, 40)); out.paste(farm.convert("RGB"), (0, 0)); out.paste(im.convert("RGB"), (farm.width + 4, 0))
        shots.append((("Now: aubergines", "Eggant Berries")[after], out))
    board("phase7_10_eggant.png", "Aubergines become Eggant Berries", "On the farm, and on the market's spare stall and surplus mat. The same tiles recoloured, so nothing moves and no tiles are added", shots, 1, 3)


# ---------------------------------------------------------------- the icons' second pass
def item_icon(name, pal=None):
    """an item icon as the Bag shows it"""
    d = os.path.join(Wd.ROOT, "graphics/items"); im = Image.open(os.path.join(d, "icons", name + ".png")); out = Image.new("RGBA", im.size)
    f = os.path.join(d, "icon_palettes", (pal or name) + ".pal"); q = im.getpalette()
    cols = [tuple(map(int, r.split())) for r in open(f).read().split("\n")[3:19]] if os.path.exists(f) else [tuple(q[3 * k:3 * k + 3]) for k in range(16)]
    for y in range(im.height):
        for x in range(im.width):
            v = im.getpixel((x, y)) % 16
            if v:
                out.putpixel((x, y), cols[v] + (255,))
    return out


def icons2_board():
    """the originals V2 learned from, then V1 beside V2, then both in the store and the Bag"""
    import goods_icons2 as I2
    from PIL import ImageFont
    f = lambda n: ImageFont.load_default(size=n)  # noqa: E731
    v1, v2, bag = GI.icons(), I2.icons(), I2.bag_icons(); W = 1420; CARD = (240, 240, 232)
    out = Image.new("RGB", (W, 1500), (32, 32, 40)); d = ImageDraw.Draw(out)

    def icon(i, x, y, k):
        j = i.resize((i.width * k, i.height * k), 0); out.paste(j, (x, y), j)
    d.text((16, 8), "Produce icons, V2", fill=(232, 232, 232), font=f(24))
    d.text((16, 40), "Redrawn to the rules the original Ruby, Sapphire and Emerald item icons share. Five palettes, every colour taken from those icons and the Eggant Berry's picture", fill=(160, 160, 176), font=f(14))
    d.text((16, 68), "The originals (24 x 24): one dark outline, light from the top left, tops of jars and bowls showing, long things on the diagonal", fill=(248, 216, 120), font=f(15))
    for k, n in enumerate("tamato_berry belue_berry nomel_berry pomeg_berry lava_cookie moomoo_milk lemonade berry_juice charcoal soot_sack powder_jar coin_case".split()):
        x = 16 + k * 116; d.rounded_rectangle((x, 92, x + 108, 200), 8, fill=CARD); icon(item_icon(n), x + 6, 98, 4)
    y0 = 214; d.text((16, y0), "Store icons (16 x 16): V1 on the left, V2 on the right, real size underneath", fill=(248, 216, 120), font=f(15))
    for k, n in enumerate(v2):
        x, y = 16 + k % 7 * 199, y0 + 24 + k // 7 * 130; d.rounded_rectangle((x, y, x + 191, y + 122), 8, fill=CARD)
        icon(v2[n], x + 184 - 5 * v2[n].width if n != "kaya_toast" else x + 36, y + 6, 5), icon(v2[n], x + 184 - v2[n].width, y + 98, 1)
        if n != "kaya_toast":
            icon(v1[n], x + 8, y + 6, 5), icon(v1[n], x + 8, y + 98, 1)
        t = NAMES.get(n, n.replace("_", " ").capitalize()); d.text((x + 96 - d.textlength(t, font=f(13)) / 2, y + 98), t, fill=(50, 50, 60), font=f(13))
    y0 = 766; d.text((16, y0), "Bag icons (24 x 24): a new loaf; the jam stays, and its jar is the pattern for all three above. Beside them, the cafe items already in the game", fill=(248, 216, 120), font=f(15))
    for k, (t, i) in enumerate((("Loaf now", item_icon("old_gateau", "farm_loaf")), ("Loaf V2", bag["farm_loaf"]), ("Jam, unchanged", item_icon("honey", "farm_jam")),
                                ("Kaya Toast", item_icon("kaya_toast")), ("Steamed Bao", item_icon("steamed_bao")), ("Kopi", item_icon("kopi")), ("Green Tea", item_icon("green_tea")))):
        x = 16 + k * 199; d.rounded_rectangle((x, y0 + 24, x + 191, y0 + 194), 8, fill=CARD); icon(i, x + 24, y0 + 28, 6); d.text((x + 96 - d.textlength(t, font=f(13)) / 2, y0 + 174), t, fill=(50, 50, 60), font=f(13))
    y0 = 974; old = dict(ICON); d.text((16, y0), "In the screens. Kaya Toast keeps the picture it already has", fill=(248, 216, 120), font=f(15))
    ICON.update(v2)
    for k, s in enumerate((f() for f in (s2_store_made, s4_kitchen))):
        out.paste(s.convert("RGB").resize((690, 460), 0), (16 + k * 698, y0 + 24))
    ICON.update(old)
    out.save(os.path.join(OUT, "phase7_9_icons_v2.png")); print("phase7_9_icons_v2.png", out.size)


# ---------------------------------------------------------------- the board
def board(path, title, sub, shots, cols=3, scale=2, extra=None):
    f = lambda z: ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", z)       # noqa: E731
    w, h = shots[0][1].size; w *= scale; h *= scale; rows = -(-len(shots) // cols)
    im = Image.new("RGB", (cols * (w + 16) + 16, 64 + rows * (h + 34)), (32, 32, 42)); d = ImageDraw.Draw(im)
    d.text((16, 10), title, font=f(22), fill=(240, 240, 240)); d.text((16, 38), sub, font=f(14), fill=(170, 170, 180))
    for k, (cap, i) in enumerate(shots):
        x, y = 16 + k % cols * (w + 16), 64 + k // cols * (h + 34)
        d.text((x, y), cap, font=f(14), fill=(250, 210, 110)); im.paste(i.convert("RGB").resize((i.width * scale, i.height * scale), 0), (x, y + 20))
    im.save(os.path.join(Wd.OUT, path)); print(path, im.size)


def icon_board():
    f = lambda z: ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", z)       # noqa: E731
    im = Image.new("RGB", (1180, 900), (32, 32, 42)); d = ImageDraw.Draw(im)
    d.text((16, 10), "Produce icons, 16 x 16", font=f(22), fill=(240, 240, 240))
    d.text((16, 38), "Two palettes for all of them, made of colours already in the Pinestamp tiles. Shown at 5 times the size, with the real size beside each name", font=f(14), fill=(170, 170, 180))

    def row(names, icons, x0, y0, cols):
        for k, n in enumerate(names):
            x, y = x0 + k % cols * 128, y0 + k // cols * 112
            d.rounded_rectangle((x, y, x + 118, y + 104), 8, fill=(240, 240, 232)); j = icons[n].resize((80, 80), 0); im.paste(j, (x + 19, y + 4), j)
            im.paste(icons[n], (x + 4, y + 86), icons[n]); d.text((x + 23, y + 87), NAMES.get(n, "Seeds"), font=f(11), fill=(50, 50, 60))
    d.text((16, 70), "Crops, A (recommended): drawn as picked produce, so they match the made goods", font=f(15), fill=(250, 210, 110)); row(GI.ORDER[:9], NEW, 16, 94, 9)
    d.text((16, 212), "Crops, B: cut from the plants as they grow on the farm", font=f(15), fill=(250, 210, 110)); row(GI.ORDER[:9], GROWING, 16, 236, 9)
    d.text((16, 354), "Everything else", font=f(15), fill=(250, 210, 110)); row(GI.ORDER[9:], NEW, 16, 378, 9)
    im = im.crop((0, 0, 1180, 610)); im.save(os.path.join(Wd.OUT, "phase7_1_icons.png")); print("phase7_1_icons.png", im.size)


if __name__ == "__main__":
    which = sys.argv[1:] or ["icons", "screens", "pitch", "festival"]
    if "icons" in which:
        icon_board()
    if "screens" in which:
        board("phase7_2_screens.png", "The farm's screens", "L and R change page. The store, the work table, the hand mill and every kitchen share one layout, and every list scrolls",
              [("Store, crops", s1_store_crops()), ("Store, made goods: bread and jam go in the Bag", s2_store_made()), ("Work table", s3_table()), ("Kitchen. The hand mill is the same", s4_kitchen()),
               ("How many: left and right", s5_batch()), ("Mixing", s6_mix()), ("A match", s7_found()), ("Jobs", s8_jobs())], 3)
    if "pitch" in which:
        board("phase7_3_pitch.png", "Your pitch", "Tycoon Lee's old stall, kept as it is. The camera slides down two squares, so nobody is behind the text box",
              [("Standing in front of it", p2_open()), ("What to sell, and for how much", p3_setup()), ("A customer", p4_customer()), ("A high price puts some people off", p5_dear()), ("Closing time", p6_close())], 3)
        board("phase7_3_pitch_town.png", "Your pitch on a market day", "Where Grand Table stood, across the lane from the green", [("", p1_town())], 1, 2)
    if "icons2" in which:
        icons2_board()
    if "eggant" in which:
        eggant_board()
    if "stalls" in which:
        stall_board()
    if "glow" in which:
        import pitch_stall as Q
        shot = lambda n: stall_town(Q.curtain_stall, "festival", n).crop((4 * 16, 4 * 16, 40 * 16, 30 * 16))  # noqa: E731
        board("phase7_8_festival_glow.png", "The festival's lanterns, with no stalls lit", "The lanterns get colours of their own, so only they and the windows shine. Shown with stall A on your pitch", [("Day", shot(False)), ("Night", shot(True))], 2, 2)
    if "festival" in which:
        board("phase7_4_festival_day.png", "The harvest festival, by day", "Everything here is already in the festival's tiles, apart from the orange stall, which would be copied across from the town's", [("", f_map(False))], 1, 2)
        board("phase7_5_festival_night.png", "The harvest festival, at night", "The game darkens the town after 6 pm. Windows already stay lit. B needs one small palette file to make the lanterns shine",
              [("A: bunting only, nothing lit", f_map(True, None, False)), ("B (recommended): lanterns down both sides, lit, with the gate and bunting", f_map(True, FEST_LIT))], 2, 2)
        board("phase7_6_festival_scenes.png", "What happens at the festival", "", [("The town's thanks, the first time", f1_thanks()), ("Ring toss", f2_rings()), ("The Harvest Show", f3_show()), ("Your pitch is still open", f4_pitch())], 2)
