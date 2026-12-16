"""What goes round the games: the table for liar's dice, the prize counter and the old man. python extras.py"""
import importlib.util
import os
import sys

from PIL import Image, ImageDraw

from frame import G, HERE, ROOT, Screen

sys.path.append(os.path.join(ROOT, "dev_scripts", "juran_casino"))
import art_depth  # noqa: E402
import scene  # noqa: E402
from art_depth import Piece, box, felt  # noqa: E402
from depth import Stage  # noqa: E402

PRIZES = [("mr_mime", "MR. MIME", 1000, 25), ("klefki", "KLEFKI", 1500, 25), ("morpeko", "MORPEKO", 2000, 25), ("togepi", "TOGEPI", 3000, 10), ("munchlax", "MUNCHLAX", 4000, 20),
          ("eevee", "EEVEE", 5000, 20), ("porygon", "PORYGON", 6500, 25), ("dreepy", "DREEPY", 9999, 30)]


def liars():
    """the Big and Small table with another game on it: the same body, feet and size; green cloth, four cups and a throw where the mats and the dome were"""
    a = Piece(3, 2, 10)
    st = Stage(a, 0)
    feet = box(st, 3, 8, 23, 29, 0, 5, "a", "bba", 1) | box(st, 39, 44, 23, 29, 0, 5, "a", "baa", 1)
    top = box(st, 1, 46, 9, 29, 4, 9, "c", lambda x, z, f: "a" if z == 4 or f == "r" else "b", 2)
    a.drop(feet | {(x, y - 1) for x, y in top}, 4)
    felt(a, {(x, y) for x in range(4, 44) for y in range(12, 27)}, 9, "c")
    a.rect(4, 18, 43, 18, "b"), a.rect(44, 3, 44, 18, "b")
    cup = ".bbbbba. bccccccb abccccba .cbbbba. .cbbbba. cbbbbbba cbbbbbba GYYGGGGg .GGGGgg."
    for x, y in ((7, 2), (20, 2), (33, 2)):                      # one in front of each player, and yours
        a.on(x, y, cup, 1, 1)
    a.on(12, 9, cup, 1, 1)
    for x, y, p in ((23, 12, "WWWs WKWs WWWs ssss"), (28, 11, "WWWs WrWs WWWs ssss"), (33, 12, "KWWs WWWs WWKs ssss")):
        a.on(x, y, p)
    return a.edge()


def games():
    spec = importlib.util.spec_from_file_location("casino_rooms", os.path.join(ROOT, "dev_scripts", "juran_casino", "mockups.py"))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    scene.ART[0] = scene.art_depth
    return m


def piece(fn, sc=6):
    scene.ART[0].PIECES["_"] = fn
    r = scene.Room(5, 5, "night")
    r.add("_", 1, 3), r.person("people/old_woman", 1, 2, 2)
    return r.done(sc).crop((0, 24 * sc, 80 * sc, 80 * sc))


def view(m, cx, cy, people=()):
    """the casino floor as the player sees it, standing on a cell"""
    r = m.floor(False)
    r.later = [i for i in r.later if not (i[0] == "person" and i[1][0] == m.YOU)]
    if people:
        r.later = [i for i in r.later if not (i[0] == "person" and i[3] > 10)]
    for n, f, x, y, fl in ((m.YOU, 1, cx, cy, False),) + tuple(people):
        r.person(n, f, x, y, fl)
    im = r.done(1)
    out = Image.new("RGB", (240, 160))
    out.paste(im, (112 - cx * 16, 72 - cy * 16))
    s = Screen()
    s.im.paste(out, (0, 0))
    return s


def window(s, lines, x0, y0, x1, y1):
    s.textbox("", x0, y0, x1, y1)
    for i, t in enumerate(lines):
        if t:
            s.say(x0 + 9, y0 + 8 + 16 * i, t)


def counter(m, *say):
    s = view(m, 19, 4)
    window(s, say, 0, 112, 239, 159)
    window(s, ("COINS", " 6420"), 0, 0, 63, 47)
    window(s, [" " * 2 + n for _, n, _, _ in PRIZES[3:7]] + ["  CANCEL"], 96, 0, 239, 95)
    for i, (_, _, c, _) in enumerate(PRIZES[3:7]):
        s.say(200, 8 + 16 * i, "%d" % c)
    s.say(103, 8 + 32, "▶")
    return s.im


def old(m, f, dy, *lines):
    s = view(m, 11, 13, (("people/old_man", f, 11, 12 + dy, False),))
    if lines:
        window(s, lines, 0, 112, 239, 159)
    return s.im


def front(p):
    d = os.path.join(G, "pokemon", p)
    f = next(q for q in ("anim_front.png", "front.png") if os.path.exists(os.path.join(d, q)))
    im = Image.open(os.path.join(d, f))
    pal = [tuple(map(int, r.split())) for r in open(os.path.join(d, "normal.pal")).read().split("\n")[3:19]]
    im = im.crop((0, 0, 64, 64))
    out = Image.new("RGBA", (64, 64))
    for y in range(64):
        for x in range(64):
            v = im.getpixel((x, y))
            if v:
                out.putpixel((x, y), pal[v] + (255,))
    return out


INK, SOFT, BG = (236, 236, 244), (184, 180, 208), (30, 28, 44)


def labelled(d, im, x, y, title, pic):
    d.text((x, y), title, INK, scene.font(17, True))
    im.paste(pic, (x, y + 26))


def big(i, n=3):
    return i.resize((i.width * n, i.height * n), Image.NEAREST)


def table_sheet():
    was, now = piece(art_depth.dice), piece(liars)
    im = Image.new("RGB", (was.width * 2 + 60, was.height + 140), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 12), "The dice table", INK, scene.font(30, True)), d.text((20, 52), "Same table, feet, size and colours. Only what's on top changes", SOFT, scene.font(17))
    labelled(d, im, 20, 86, "Now: Big and Small", was), labelled(d, im, 40 + was.width, 86, "Proposed: liar's dice, four cups and a green cloth", now)
    im.save(os.path.join(HERE, "mockups", "4_dice_table.png"))


def prize_sheet(m):
    im = Image.new("RGB", (1560, 1250), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 12), "The prize counter", INK, scene.font(30, True))
    d.text((20, 52), "Coins cost 20 each at the Two Island Game Corner, so every prize also has a price in money. Only EEVEE can be had anywhere else in Tosa", SOFT, scene.font(17))
    for i, (p, n, c, lv) in enumerate(PRIZES):
        x, y = 20 + i % 4 * 385, 90 + i // 4 * 300
        d.rounded_rectangle((x, y, x + 365, y + 280), 10, (48, 45, 68))
        f = big(front(p))
        im.paste(f, (x + 86, y + 4), f)
        d.text((x + 16, y + 202), n, INK, scene.font(22, True)), d.text((x + 349, y + 202), "Lv. %d" % lv, SOFT, scene.font(19), anchor="ra")
        d.text((x + 16, y + 236), "{:,} coins".format(c), (255, 222, 74), scene.font(24, True)), d.text((x + 349, y + 240), "{:,} to buy outright".format(c * 20), SOFT, scene.font(17), anchor="ra")
    labelled(d, im, 20, 706, "At the counter, by the cashiers", big(counter(m, "Which would you like?"))), labelled(d, im, 780, 706, "With a full party and full boxes, your coins are kept", big(counter(m, "You've no room for it, I'm afraid.", "It'll be here when you have.")))
    im.save(os.path.join(HERE, "mockups", "5_prizes.png"))


def old_man_sheet(m):
    shots = [("He comes up to you on your first visit after it reopens", old(m, 0, 0, "Blast…can't believe I've lost it all.")),
             ("", old(m, 0, 0, "I won't be needing this coin case", "anymore, here take it.")),
             ("", old(m, 0, 0, "{PLAYER} received the COIN CASE!".replace("{PLAYER}", "BRENDAN"))),
             ("If you already have a Coin Case", old(m, 0, 0, "You've got a coin case already?", "Then you'll be out here next. Hmph."))]
    im = Image.new("RGB", (1500, 1160), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 12), "The old man", INK, scene.font(30, True)), d.text((20, 52), "Your words as you wrote them. Then he walks out of the door and is never seen again", SOFT, scene.font(17))
    for i, (t, s) in enumerate(shots):
        labelled(d, im, 20 + i % 2 * 740, 86 + i // 2 * 526, "%d  %s" % (i + 1, t or ("He goes on" if i == 1 else "It's yours")), big(s))
    im.save(os.path.join(HERE, "mockups", "6_old_man.png"))


if __name__ == "__main__":
    m = games()
    table_sheet(), prize_sheet(m), old_man_sheet(m)
