"""Phase 10's mockup sheets: the books, the hired hands, and the bunkhouse and the second paddock on the map.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase10.py [map] [books] [hands]   -> mockups/phase10_*.png, touches nothing else"""
import struct
from mock_phase9 import *                                                   # noqa: F401,F403

BUNKHOUSE, PADDOCK2 = (35, 8), (4, 19, 19, 31)
# who, their sprite, what they like doing, how good they are at it
PEOPLE = (("Hana", "woman_1", "Field hand"), ("Ikhwan", "camper", "Stock hand"), ("Boon", "hiker", "Stall keeper"), ("Wei Jie", "boy_1", "Stock hand"), ("Su Ling", "woman_2", "Field hand"), ("Mr Tan", "gentleman", "Stall keeper"))


class Built(RM.RanchWorld):
    """the ranch as it is in data/ with the hatchery, and phase 10's two buildings drawn on it"""
    def __init__(self, t, bunkhouse=True, paddock2=True):
        super().__init__(t); raw = open(os.path.join(ROOT, "data/layouts/PinestampRanch_Hatchery/map.bin"), "rb").read()
        for i, e in enumerate(struct.unpack("<%dH" % (48 * 42), raw)):
            self.g[i % 48, i // 48] = e & 1023
        P_ = self.piece
        roads = [(24, 15, 47, 16), (26, 10, 33, 16), (14, 15, 24, 16), (14, 11, 15, 16)]          # as it is
        if bunkhouse:
            self.clear(36, 7, 37, 9); roads.append((35, 12, 39, 16))
        if paddock2:
            self.clear(4, 18, 19, 31); self.clear(6, 17, 7, 17); self.clear(8, 31, 9, 33); self.clear(12, 13, 13, 15); roads += [(12, 15, 24, 16), (12, 15, 13, 18)]
        self.road(roads)
        for n, x, y in (("Barn, open", 27, 5), ("Round bale", 32, 8), ("Feed bin", 26, 8), ("Tool shed", 13, 7)):
            P_(n, x, y)
        if bunkhouse:
            P_("Log house, 5 wide", *BUNKHOUSE); P_("Sign, bed", 34, 11)
        if paddock2:
            self.paddock(*PADDOCK2, 12, "n"); self.worn(7, 21, 12, 24); self.worn(13, 26, 17, 29); P_("Trough, full", 15, 21); P_("Hay rack", 5, 20); pond(self, 5, 27, 9, 29); P_("Sign, fleece", 15, 18)
        self.sprites.append((0, art_rgba(nest(0)), 16 * 16, 10 * 16)); self.g[16, 10] = RM.GRASS

    def clear(self, x0, y0, x1, y1):
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                self.g[x, y] = RM.GRASS


def sheet_map(t):
    w = Built(t)
    for n, x, y, f in (("wooloo", 32, 23, "left"), ("wooloo", 34, 26, "down"), ("ponyta", 38, 24, "left"), ("ponyta", 11, 26, "right"), ("miltank", 15, 24, "left")):
        w.mon(n, x, y, f)
    w.who("farmer_m", 35, 17, "left"); w.who("camper", 31, 20, "down"); w.who("hiker", 31, 11, "down"); w.player(37, 13, "up")
    im = w.draw().convert("RGB"); o = Image.new("RGB", (im.width + 32, im.height + 90), BG); d = ImageDraw.Draw(o)
    d.text((16, 10), "The bunkhouse (¥8,000) and the second paddock (¥12,000, or ¥6,000 after quest 8)", font=F_(20), fill=HEAD)
    d.text((16, 40), "Where the approved farmyard has them. Every tile is already in the ranch's set. Nothing changes at the ranch's east edge.", font=F_(12), fill=SUB)
    o.paste(im, (16, 70)); o.save(os.path.join(Wd.OUT, "phase10_1_map.png")); print("phase10_1_map.png", o.size); return w


# ---------------------------------------------------------------- the books
yen = lambda v: ("-" if v < 0 else "") + "¥{:,}".format(abs(v))               # noqa: E731
ROWS = (("Crops and goods", 4960, 3720), ("Wool, milk and eggs", 6110, 5240), ("Orders", 6000, 0), ("Wages", -2400, -2400), ("Running costs", -500, -500), ("Loan", -1100, -1100))


def books(hints=(("A", "Pay in or take out"), ("B", "Close")), head="The account", text="You've paid in ¥5,000 since the\nmarket on Saturday.", adjust=None):
    s = Screen("THE BOOKS", "¥26,400", "book")
    rounded_box(s.cv, 6, 18, 228, 94, 4, PANEL, INK, WHITE, PANEL_SHADE)
    s.text(168, 18, "This market", INK_SOFT, right=True); s.text(228, 18, "The last", INK_SOFT, right=True)
    for k, (n, a, b) in enumerate(ROWS):
        y = 30 + 11 * k
        s.text(13, y, n); s.text(168, y, yen(a), RED[0] if a < 0 else INK, right=True); s.text(228, y, yen(b), RED[0] if b < 0 else INK_SOFT, right=True)
    s.cv.hline(12, 227, 98, PANEL_DARK)
    s.text(13, 98, "Profit", INK); s.text(168, 98, yen(sum(r[1] for r in ROWS)), GREEN[0], right=True); s.text(228, 98, yen(sum(r[2] for r in ROWS)), GREEN[0], right=True)
    if adjust:
        rounded_box(s.cv, 52, 38, 136, 54, 4, SELECT_LIGHT, INK, WHITE, SELECT_DARK)
        s.text(120 - text_width(adjust[0], "narrow") // 2, 40, adjust[0], INK, SELECT_DARK); s.text(120 - text_width(adjust[1], "normal") // 2, 57, adjust[1], INK, SELECT_DARK, "normal"); s.text(120 - text_width(adjust[2], "narrow") // 2, 74, adjust[2], INK_SOFT, SELECT_DARK)
    s.tray(None, text, hints, head); return s.done()


def sheet_books():
    board("phase10_2_books.png", "The books", "On the shelf in the cottage, or ask Deng. Only what hands, orders and the ranch itself do goes in the account. What you sell yourself still goes in your purse",
          [("The books: this market and the last, side by side", books()),
           ("Paying in. Left and right change it by ¥1,000, up and down by ¥10,000", books((("A", "Pay in"), ("B", "Back")), "Pay in", "It comes out of your purse. You can\ntake it out again whenever you like.", ("Pay in", "‹  ¥5,000  ›", "Purse: ¥24,350")))], cols=2, scale=2)


# ---------------------------------------------------------------- the hands
def person(s, name, x, y):
    i = Wd.strip(os.path.join(Wd.PICS, "people", name + ".png"), 0); i = i.crop(i.getbbox()); s.obj.append((i, x - i.width // 2, y - i.height))


def hire(cur=1, hired=1):
    s = Screen("HIRED HANDS", "¥26,400", "book")
    for r in range(4):
        n, pic, likes = PEOPLE[r]; y = 18 + 24 * r; sel = r == cur; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 218, 22, sel); person(s, pic, 22, y + 21); s.text(38, y + 3, n, INK, sh); stars(s, 82, y + 7, (2, 1, 2, 1)[r])
        if r < hired:
            s.text(220, y + 3, "Field hand", GREEN[0], sh, right=True)
        else:
            s.text(220, y + 3, "For hire", INK_SOFT, sh, right=True)
    s.scroll(18, 112, 0, 62)
    n, _, likes = PEOPLE[cur]
    s.tray(None, "“I'm out with the Pokémon all day as it\nis. Somebody may as well pay me!”", [("A", "Hire"), ("B", "Close")], "Good with animals"); return s.done()


def one(cur, job="Field hand", ticks=("Bed 1", "Bed 2", "Bed 3", "Bed 4"), on=(1, 1, 0, 0), wage=1, tray=None, off=(3,)):
    s = Screen("HANA", "¥26,400", "book")
    rounded_box(s.cv, 6, 19, 62, 92, 4, PANEL, INK, WHITE, PANEL_SHADE); disc(s.cv, 37, 48, 22, PANEL_SHADE, None); disc(s.cv, 37, 48, 21, WHITE, INK); person(s, "woman_1", 37, 60); stars(s, 15, 75, 3)
    s.bar(14, 92, 46, .66)
    rows = (("Job", job), ("Pay", ("Low, ¥800", "Fair, ¥1,200", "Generous, ¥1,600")[wage]))
    for r, (l, v) in enumerate(rows):
        y = 19 + 19 * r; sel = cur == r; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(72, y, 162, 17, sel); s.text(79, y, l, INK_SOFT, sh); s.text(170 - text_width(v, "narrow") // 2, y, v, INK, sh)
        if sel:
            for dx, t in ((112, 1), (228, -1)):
                for k in range(4):
                    s.cv.vline(dx + k * t, y + 8 - k, y + 8 + k, INK)
    for k, l in enumerate(ticks):
        x, y = 72 + 82 * (k % 2), 58 + 18 * (k // 2); sel = cur == 2 + k; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(x, y, 80, 16, sel); rounded_box(s.cv, x + 5, y + 4, 9, 9, 1 + 0, WHITE, INK, WHITE, PANEL_SHADE)
        if on[k]:
            for i, (dx, dy) in enumerate(((7, 8), (8, 9), (9, 10), (10, 8), (11, 7), (12, 6))):
                s.cv.set(x + dx, y + dy, s.s.c(GREEN[0])); s.cv.set(x + dx, y + dy - 1, s.s.c(GREEN[0]))
        s.text(x + 18, y, l, INK_SOFT if k in off else INK, sh)
    s.pill(72, 94, 162, 17, cur == 6); s.text(153 - text_width("Let Hana go", "narrow") // 2, 94, "Let Hana go", INK, SELECT_DARK if cur == 6 else PANEL_SHADE)
    s.tray(None, *tray); return s.done()


def sheet_hands(t):
    w = Built(t, paddock2=False); w.who("farmer_m", 35, 17, "left"); w.player(34, 17, "right"); o = screen(w.draw(), 34, 17)
    say(o, "Hire Ikhwan? It's ¥800 now and every\nmarket day, out of the account.", False); X.yes_no(o, 1)
    board("phase10_3_hands.png", "Hired hands", "Ask Deng, talk to a hand, or try the bunkhouse door. Six locals for hire: one before there's a bunkhouse, three with it. The stars are the ranch's own",
          [("Who's for hire, and what they're like", hire()),
           ("It always says the price, and starts on No", o),
           ("One hand: up and down for the row, left and right to change it", one(0, tray=("Sows, waters and picks for you. They're\nin by six, and eat one in ten.", [("A", "Change"), ("B", "Back")], "Field hand"))),
           ("Better pay, faster learning. The bar's the way to the next star", one(1, wage=2, tray=("Every market day. The more it is, the\nfaster Hana learns.", [("A", "Change"), ("B", "Back")], "Generous pay"))),
           ("Stock hand", one(2, "Stock hand", ("Feed", "Brush", "Collect"), (1, 1, 1), 1, ("Out of the feed bin. Deng still sees to\nsix of them.", [("A", "Change"), ("B", "Back")], "Feed"), ())),
           ("Stall keeper", one(5, "Stall keeper", ("Crops", "Made goods", "Ranch goods", "Keep ten"), (0, 1, 1, 1), 1, ("Ten of everything stay in the store,\nfor cooking and for orders.", [("A", "Change"), ("B", "Back")], "Keep ten"), ()))], cols=3, scale=2)


if __name__ == "__main__":
    want = sys.argv[1:] or ["map", "books", "hands"]; T_ = RM.Ranch()
    if "map" in want:
        sheet_map(T_)
    if "books" in want:
        sheet_books()
    if "hands" in want:
        sheet_hands(T_)
