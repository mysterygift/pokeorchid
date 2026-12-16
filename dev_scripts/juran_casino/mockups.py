"""python mockups.py <folder>: the rooms and the pieces, as sheets to choose from"""
import os
import sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scene  # noqa: E402
from scene import Room, font  # noqa: E402

P = "people/"
GRUNT_M, GRUNT_F, GENT = P + "team_aqua/aqua_member_m", P + "team_aqua/aqua_member_f", P + "gentleman"
YOU = P + "brendan/walking"
LEE = P + "hotelier"                                    # Tycoon Lee, installed in T1 (OBJ_EVENT_GFX_HOTELIER)
# Mauville's own, by block
BANK = [[0, 0x224, 0x225, 0]] + [[0x226, 0x22C, 0x22D, 0x227]] * 3 + [[0x226, 0x234, 0x235, 0x227]]
ROULETTE = [[0x222, 0x223], [0x22A, 0x22B], [0x232, 0x233]]


def rope(r, x, y, n):
    r.add("rope", x, y, to="r")
    for i in range(1, n - 1):
        r.add("rope", x + i, y, to="-")
    r.add("rope", x + n - 1, y, to="l")


def bar(r, x, y):
    """two lengths of counter, joined where the art can"""
    new = scene.ART[0] is scene.art_depth
    r.add("bar", x, y, **({"right": False} if new else {})), r.add("bar", x + 3, y, **({"left": False} if new else {}))


def booth(r, x, staff=GENT):
    """the cashier's booth against the wall, with someone at each window"""
    r.add("cashier_back", x, 0), r.add("cashier", x, 0)
    for w in scene.art_depth.BOOTH_WINDOWS:
        r.person(staff, 0, x + w, 2)


def floor(goons=True):
    """1. the secret floor; the same colours when it reopens, without the goons"""
    r = Room(26, 16, "night")
    r.lay("rug", 10, 10, w=4, h=6)
    r.add("bar_shelf", 1, 0), r.add("bar_shelf", 4, 0), bar(r, 1, 3)
    for x in (1, 3, 5):
        r.add("stool", x, 4)
    r.person(GENT, 0, 3, 2)
    r.add("spade", 8, 0), r.add("heart", 9, 0), r.add("jackpot", 10, 0), r.add("club", 14, 0), r.add("diamond", 15, 0)
    for i, x in enumerate(range(9, 15)):
        r.add("slot_win" if i == 4 else "slot_on", x, 1)
        if i in (1, 3, 4):
            r.add("stool", x, 3)
    booth(r, 17), r.add("meowth", 16, 2), r.add("meowth", 22, 2)
    r.add("curtain", 23, 0)
    r.vanilla(BANK, 2, 6)
    r.vanilla(ROULETTE, 8, 6)
    r.add("wheel", 11, 4)
    r.add("dice", 14, 6), r.add("poker", 20, 6)
    r.add("blackjack", 16, 10), r.add("blackjack", 20, 10)
    r.person(GENT, 1, 13, 3), r.person(GENT, 2, 1, 8, True), r.person(GENT, 1, 21, 12), r.person(GENT, 1, 15, 8), r.person(GENT, 1, 18, 4)
    rope(r, 6, 13, 4), rope(r, 14, 13, 4)
    if goons:
        r.person(GRUNT_M, 0, 18, 8), r.person(GRUNT_M, 0, 10, 12), r.person(GRUNT_F, 0, 13, 12)
    r.person(YOU, 1, 11, 14)
    return r


def rigged(look="night"):
    """2. the rigged machines"""
    r = Room(17, 12, look)
    r.add("doors", 12, 0), r.add("monitors", 1, 0), r.add("jackpot", 6, 0), r.add("heart", 11, 0), r.add("spade", 5, 0)
    for j, y in enumerate((3, 7)):
        for i in range(10):
            if i == 5:
                continue
            r.add("slot_win" if (i, j) == (7, 0) else "slot_off" if (i, j) in ((2, 1), (8, 1)) else "slot_on", 2 + i, y)
    rope(r, 11, 2, 5)
    r.person(GRUNT_F, 0, 13, 4), r.person(GRUNT_M, 2, 7, 6), r.person(GENT, 1, 4, 9), r.person(YOU, 1, 9, 5)
    return r


CAGED = ((1, 3, "glimmet"), (11, 1, "komala"), (14, 1, "sinistea"), (11, 4, "tadbulb"))   # the four Torrent had in the Night Safari


def stores():
    """3. the stores. The caged Pokemon are sprites, with the bars drawn over them"""
    r = Room(17, 12, "night", steel=True)
    for x, y in ((1, 2), (2, 2), (3, 2), (5, 4), (5, 5), (5, 6), (6, 6), (9, 2), (9, 3), (9, 4), (12, 8), (13, 8), (14, 8), (2, 8), (3, 8), (8, 9), (9, 9)):
        r.add("crate" if (x * 3 + y) % 4 else "crate_plain", x, y - 1)
    for x, y, n in CAGED:
        r.add("cage_back", x, y), r.add("cage", x, y), r.person(f"graphics/pokemon/{n}/overworld", 0, x + 1, y + 2)
    r.add("cage_empty", 4, 9)
    r.person(GRUNT_M, 0, 7, 4), r.person(GRUNT_F, 2, 8, 8), r.person(YOU, 1, 7, 10)
    return r


def counting():
    """4. the counting room"""
    r = Room(15, 11, "night", steel=True)
    r.add("vault", 6, 0), r.add("monitors", 1, 0), r.add("safe", 10, 1), r.add("safe", 11, 1), r.add("safe", 12, 1)
    r.add("money", 2, 4), r.add("money", 10, 4), r.add("money", 2, 7), r.add("plans", 10, 0)
    r.add("crate_plain", 13, 7), r.add("crate_plain", 12, 7)
    r.person(GRUNT_F, 0, 7, 4), r.person(YOU, 1, 7, 8)
    return r


def office():
    """5. the office"""
    r = Room(15, 11, "night")
    r.lay("rug", 4, 4, w=7, h=6)
    r.add("aquarium", 1, 1), r.add("plans", 6, 0), r.add("portrait", 5, 0), r.add("portrait", 9, 0), r.add("bar_shelf", 11, 0)
    r.add("meowth", 4, 2), r.add("meowth", 10, 2)
    r.add("chair", 7, 2), r.add("desk", 5, 4)
    r.add("safe", 13, 4), r.add("chair", 1, 6), r.add("stool", 2, 8)
    r.person(LEE, 0, 7, 3), r.person(YOU, 1, 7, 7)
    return r


BG, INK, SOFT = (30, 28, 44), (255, 255, 255), (190, 186, 214)


def sheet(title, sub, cells, out, cols=2):
    """cells: (caption, picture)"""
    rows = [cells[i:i + cols] for i in range(0, len(cells), cols)]
    W = max(sum(c[1].width for c in r) + 24 * (len(r) - 1) for r in rows) + 48
    H = 96 + sum(max(c[1].height for c in r) + 62 for r in rows)
    im = Image.new("RGB", (W, H), BG)
    d = ImageDraw.Draw(im)
    d.text((24, 18), title, INK, font(32, True)), d.text((24, 58), sub, SOFT, font(18))
    y = 96
    for r in rows:
        x = 24
        for cap, i in r:
            d.text((x, y + 6), cap, INK, font(20, True))
            im.paste(i, (x, y + 34))
            x += i.width + 24
        y += max(c[1].height for c in r) + 62
    im.save(out)


NAMES = [("blackjack", "Blackjack"), ("poker", "Poker"), ("dice", "Big and Small dice"), ("wheel", "Lucky wheel"), ("slot_on", "Slot machine"), ("slot_win", "Paying out"), ("slot_off", "Switched off"),
         ("bar_shelf", "Bar shelves"), ("bar", "Bar counter"), ("stool", "Stool"), ("jackpot", "Jackpot sign"), ("spade", "Neon suits"), ("curtain", "Curtained doorway"), ("doors", "Padded doors"),
         ("rope", "Velvet rope"), ("meowth", "Lucky gold Meowth"), ("rug", "Rug, any size"), ("monitors", "Cameras"), ("aquarium", "Fish tank"), ("crate", "Faked crate"), ("crate_plain", "Plain crate"), ("cage", "Cage"),
         ("cage_empty", "Opened up"), ("vault", "Vault door"), ("safe", "Safe"), ("money", "Counting table"), ("chair", "Leather chair"), ("plans", "Resort plans"), ("portrait", "Tycoon Lee's portrait"),
         ("pipe", "Store wall and floor")]


def catalogue(out, cols=8, sc=3):
    cw, ch = 64 * sc // 1 + 12, 48 * sc + 40
    rows = -(-len(NAMES) // cols)
    im = Image.new("RGB", (cols * cw + 36, rows * ch + 100), BG)
    d = ImageDraw.Draw(im)
    d.text((24, 18), "The new pieces", INK, font(32, True)), d.text((24, 58), "With the booth and the desk, which are too wide for this sheet, beside everything Mauville's Game Corner already has", SOFT, font(18))
    for i, (n, label) in enumerate(NAMES):
        r = Room(4, 5, "night")
        a = None
        if n == "rope":
            rope(r, 0, 3, 4)
        elif n == "spade":
            for k, q in enumerate(("spade", "heart", "club", "diamond")):
                r.add(q, k, 3)
        elif n == "pipe":
            for x in range(4):
                r.lay("pipe" if x < 2 else "panel", x, 2), r.lay("concrete", x, 4)
        else:
            a = scene.ART[0].PIECES[n]()
            if n == "cage":
                r.add("cage_back", 0, 2), r.person("graphics/pokemon/komala/overworld", 0, 1, 4)
            r.add(n, (4 - a.w // 16) // 2, 5 - a.h // 16)
        p = r.done(sc).crop((0, 32 * sc, 64 * sc, 80 * sc))
        x, y = 24 + i % cols * cw, 96 + i // cols * ch
        im.paste(p, (x, y)), d.text((x, y + 48 * sc + 6), label, INK, font(17))
    im.save(out)


def room_sheets(S):
    sheet("The secret floor", "One set of colours, before and after it reopens", [("", floor().done(3))], S + "/1_floor.png", 1)
    sheet("The back rooms", "", [("The rigged machines", rigged().done(3)), ("The stores", stores().done(3)), ("The counting room", counting().done(3)), ("The office", office().done(3))], S + "/2_back_rooms.png")
    catalogue(S + "/3_pieces.png")

    def close(r, x0, y0, x1, y1):
        return r.done(5).crop((x0 * 80, y0 * 80, x1 * 80, y1 * 80))
    sheet("What changed", "", [("The booth, with two cashiers behind it", close(floor(), 16, 0, 23, 5)), ("Tycoon Lee behind his desk", close(office(), 4, 0, 11, 8)), ("The vault door", close(counting(), 5, 0, 10, 4)), ("The cages", close(stores(), 11, 0, 17, 7))],
          S + "/0_changes.png", 2)
    for name, rooms in (("casino set", [floor(), rigged()]), ("back room set", [stores(), counting(), office()])):
        print(name, scene.room_cost(rooms), "colours outside a tile's palette:", scene.cost()[1])


if __name__ == "__main__":                                       # v1 and v2 in mockups/ are kept as they were sent
    scene.ART[0] = scene.art_depth
    out = os.path.join(sys.argv[1], "v3")
    os.makedirs(out, exist_ok=True)
    room_sheets(out)
