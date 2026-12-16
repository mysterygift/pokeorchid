"""Mockups of the three games' screens, 240 by 160 each: python mockups.py"""
import math
import os
import sys

from PIL import Image, ImageDraw

from frame import (FONT, AMBER, BLUE, BLUED, DEEP, G, GOLD, GOLDD, GOLDK, GREY, HERE, INK, K, MID, MINT, PALE, PINE, RED, REDD, ROOT, RUST, WHITE, WINE, Screen, card, chips,
                   cup, die, width)

sys.path.append(os.path.join(ROOT, "dev_scripts", "juran_casino"))
from scene import font, sprite  # noqa: E402

WOOD, WOODL, WOODD = (205, 131, 82), (230, 172, 115), (139, 74, 49)


# ------------------------------------------------------------------ blackjack
def table():
    s = Screen(MID)
    for y in range(12, 144):                                     # the rail curves round the player's side of the cloth
        for x in range(176):
            d = math.hypot((x - 87.5) / 112, (y - 2) / 141)
            if d > 1:
                s.put(x, y, PINE if d < 1.012 else WOODL if d < 1.03 else WOOD if d < 1.07 else WOODD)
            elif .985 < d:
                s.put(x, y, DEEP)
    s.rect(0, 12, 175, 13, DEEP)
    for x in range(18, 158):                                     # two printed lines, with the rule between them
        for r, w in ((58, 1), (72, 1)):
            y = r + round(8 * math.sqrt(max(0, 1 - ((x - 87.5) / 84) ** 2))) - 6
            s.put(x, y, MINT)
    s.mid(88, 63, "BLACKJACK PAYS 3 TO 2", MINT, None)
    for y in range(-11, 12):
        for x in range(-16, 17):
            d = (x / 16.5) ** 2 + (y / 11.5) ** 2
            if .82 < d <= 1:
                s.put(88 + x, 89 + y, MINT)
    s.box(146, 14, 173, 34, INK, K, 2), s.box(148, 16, 171, 26, WINE, REDD, 1)        # the shoe the cards come out of
    s.rect(149, 28, 170, 31, PALE), s.rect(149, 31, 170, 31, (156, 156, 156))
    s.panel()
    return s


def hand(s, cards, x, y, step=16):
    for i, c in enumerate(cards):
        card(s, x + i * step, y, *(c or (None, None)))


def tag(s, x, y, n, c=INK):
    w = width(str(n)) + 6
    s.box(x, y, x + w, y + 10, c, K, 1), s.cap(x + 3, y + 2, str(n), WHITE, None)


def side(s, dealer, you, bet, menu=None, at=0, off=()):
    s.cap(181, 37, "DEALER", AMBER), s.cap(222, 37, "%2s" % dealer)
    s.cap(181, 48, "YOU", AMBER), s.cap(222, 48, "%2s" % you)
    s.cap(181, 59, "BET", AMBER), s.cap(235 - width(str(bet)), 59, str(bet))
    s.rect(180, 70, 235, 70, K)
    for i, t in enumerate(menu or ()):
        y = 76 + i * 14
        if i == at:
            s.box(179, y - 3, 236, y + 9, RUST, K, 2), s.cap(183, y, ">", WHITE)
        s.cap(192, y, t, (139, 139, 139) if t in off else WHITE)


def blackjack():
    out = []
    s = table()                                                  # 1 the bet
    side(s, "", "", 80)
    s.mid(208, 78, "YOUR BET", AMBER), s.mid(208, 92, "^ 80 _".replace("^", "<").replace("_", ">"))
    s.mid(208, 106, "10 TO 100", (172, 172, 172))
    chips(s, 88, 92, "BRRR")
    s.counters(1250, 0, "WIN"), s.bar((("A", "DEAL"), ("B", "QUIT")))
    out.append(("Betting: up and down change it, A deals", s.im))
    s = table()                                                  # 2 a card turning over as it's dealt
    hand(s, [("K", "S"), None], 64, 17), hand(s, [("8", "H")], 64, 104)
    card(s, 80, 104, "3", "C", 10), card(s, 124, 40)
    side(s, 10, 8, 80), chips(s, 88, 92, "BRRR")
    s.counters(1170, 0, "WIN"), s.bar((("A", "DEAL"), ("B", "QUIT")))
    out.append(("Dealing: each card slides from the shoe and turns", s.im))
    s = table()                                                  # 3 the player's choice
    hand(s, [("K", "S"), None], 64, 17), hand(s, [("8", "H"), ("3", "C")], 64, 104)
    side(s, 10, 11, 80, ("HIT", "STAND", "DOUBLE", "SPLIT"), 2, ("SPLIT",)), chips(s, 88, 92, "BRRR")
    s.counters(1170, 0, "WIN"), s.bar((("SELECT", "RULES"), ("A", "OK")))
    out.append(("Playing: what can't be done is greyed out", s.im))
    s = table()                                                  # 4 a split
    hand(s, [("6", "D"), None], 64, 17), hand(s, [("8", "H"), ("K", "C")], 26, 104, 14), hand(s, [("8", "S"), ("2", "D"), ("9", "C")], 98, 104, 14)
    chips(s, 50, 92, "BRRR"), chips(s, 126, 92, "BRRR")
    tag(s, 66, 92, 18), tag(s, 142, 92, 19, RUST)
    side(s, 6, 19, 160, ("HIT", "STAND"), 1)
    s.counters(1090, 0, "WIN"), s.bar((("SELECT", "RULES"), ("A", "OK")))
    out.append(("A split pair: two hands, two bets", s.im))
    s = table()                                                  # 5 blackjack
    hand(s, [("9", "S"), ("7", "D")], 64, 17), hand(s, [("A", "S"), ("Q", "H")], 64, 104)
    chips(s, 77, 91, "BRRR"), chips(s, 100, 91, "GRR")
    side(s, 16, 21, 80), s.mid(208, 84, "BLACK", GOLD), s.mid(208, 95, "JACK!", GOLD), s.mid(208, 112, "+120", WHITE)
    for x, y in ((20, 60), (34, 100), (150, 62), (138, 116), (24, 30), (128, 24), (156, 96)):
        s.draw(x, y, "..Y.. ..Y.. YYWYY ..Y.. ..Y..", dict(Y=GOLD, W=WHITE))
    s.counters(1370, 200, "WIN"), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Blackjack: the slot machines' jackpot tune", s.im))
    s = table()                                                  # 6 bust
    hand(s, [("K", "S"), ("7", "C")], 64, 17), hand(s, [("J", "D"), ("5", "S"), ("9", "H")], 56, 104)
    side(s, 17, 24, 80), s.mid(208, 84, "BUST", RED)
    s.counters(1170, 0, "WIN"), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Losing", s.im))
    return out


# ------------------------------------------------------------------ liar's dice
SEATS = (("MEI", "people/old_woman", 29), ("HOUSE", "people/contest_judge", 88), ("REX", "people/rich_boy", 147))


def lounge():
    s = Screen(WINE)
    for y in range(12, 52):                                      # the room's red velvet behind them, dark at the top
        for x in range(176):
            s.put(x, y, (115, 24, 49) if y < 16 else (139, 32, 65) if (x + (y // 4 % 2) * 4) % 8 else (164, 57, 74))
    for y in range(44, 144):                                     # the table, seen from above: a padded rail, a green cloth
        for x in range(176):
            d = abs((x - 87.5) / 92) ** 3.2 + abs((y - 106) / 62) ** 3.2
            if d <= 1:
                c = MID if d < .74 else DEEP if d < .79 else WOOD if d < .93 else WOODL if y < 80 else WOODD
                s.put(x, y, c)
            elif y >= 52:
                s.put(x, y, (98, 24, 57))
    for x in range(30, 146):
        if x % 4 < 2:
            s.put(x, 96 + round(6 * math.sin((x - 30) / 115 * math.pi)), MINT)
    s.panel()
    return s


def people(s, out=()):
    for i, (n, p, x) in enumerate(SEATS):
        im = sprite(p, 0, False)
        im = im.crop((0, 2, im.width, 32))
        if i in out:
            im = Image.eval(im, lambda v: v)
            px = im.load()
            for b in range(im.height):
                for a in range(im.width):
                    if px[a, b][3]:
                        g = sum(px[a, b][:3]) // 4
                        px[a, b] = (g, g, g + 12, 255)
        s.paste(im, x - im.width // 2, 21)
        for b in range(50, 53):                                  # the rail in front of them
            for a in range(-12, 13):
                s.put(x + a, b, WOODL if b == 50 else WOOD)
        s.mid(x, 14, n, WHITE if i not in out else (148, 115, 123))


def bubble(s, x, y, n, f):
    w = 33
    x = max(2, min(x - w // 2, 173 - w))
    s.box(x, y, x + w, y + 20, WHITE, INK, 2)
    s.cap(x + 4, y + 7, str(n), INK, None), s.cap(x + 10, y + 7, "x", (98, 98, 123), None), die(s, x + 16, y + 2, f)


def dside(s, n, f, left, who=None):
    s.mid(208, 36, "LAST BID" if who else "YOUR BID", AMBER)
    if n:
        s.cap(188, 50, "%d" % n), s.cap(198, 50, "x"), die(s, 208, 45, f)
    if who:
        s.mid(208, 66, "BY " + who, (197, 197, 197))
    s.rect(180, 76, 235, 76, K)
    s.cap(181, 82, "DICE", AMBER), s.cap(235 - width(str(left)), 82, str(left))


def shaken(s, x, y, f, stop=48):
    """the shake, frame by frame (30 a second here, 60 in the game): the same upright sprite, turned either way about its middle"""
    if f < 4:
        return cup(s, x, y, f * 3, f * 4)
    if f < stop:
        t = f - 4
        return cup(s, x + round(3 * math.sin(t * 1.55)), y, 11 + round(2 * math.cos(t * 3.1)), 24 * math.sin(t * 1.55 + .9))
    t = f - stop                                                 # slammed down: straightens, lands, squashes, settles
    if t < 3:
        return cup(s, x, y, (9, 5, 0)[t], (-10, -4, 0)[t])
    cup(s, x, y, 0, 0, True, *{3: (1.12, .86), 4: (1.06, .93), 5: (.97, 1.04)}.get(t, (1, 1)))


def shake():
    """the round's opening, animated: shake, slam, and a look under your own"""
    xs, frames = (16, 75, 134), []
    back = lounge()
    people(back)
    clean = back.im.copy()
    for f in range(112):
        s = back
        s.im = clean.copy()
        s.px = s.im.load()
        for x, d in zip(xs, (5, 11, 8)):
            shaken(s, x, 54, max(0, f - d // 3), 46 + d)
        if f < 70:
            shaken(s, 75, 104, f)
            s.mid(208, 78, "SHAKE!" if f < 48 else "", GOLD)
        else:                                                    # yours goes up, leans back and slides to the left; only you see
            t = min(1, (f - 70) / 14)
            e = t * t * (3 - 2 * t)
            for i, n in enumerate((1, 3, 3, 5, 6)):
                if 46 + i * 19 < 75 + 26 or f > 76:
                    die(s, round(81 + (46 + i * 19 - 81) * min(1, max(0, (f - 74) / 10))), 120, n)
            cup(s, round(75 + (8 - 75) * e), 104 + round(4 * e), round(26 * math.sin(math.pi * t)), -22 * math.sin(math.pi * t))
            s.mid(208, 78, "YOUR DICE", GOLD)
        s.counters(1200, 190, "POT"), s.bar((("A", "STOP"),) if f < 48 else (("A", "NEXT"),))
        frames.append(s.im.resize((720, 480), Image.NEAREST))
    return frames


def spin():
    """the wheel: the result is drawn first, then it's eased to a stop on it over five turns"""
    frames, end, T = [], 360 * 4 + 176, 130
    for f in range(T + 30):
        t = min(1, f / T)
        s = Screen(MINT)
        wheel(s, end * (1 - (1 - t) ** 3), 10 if f > T + 2 and (f // 5) % 2 == 0 or f > T + 20 else None, f // 8)
        s.panel(), odds(s, 3 if f > T + 2 else None)
        s.cap(181, 120, "BET", AMBER), s.cap(235 - width("50"), 120, "50")
        s.counters(1200 + (150 if f > T + 20 else 0), 150 if f > T + 2 else 0), s.bar((("A", "FASTER"),))
        frames.append(s.im.resize((480, 320), Image.NEAREST))
    return frames


def liar():
    out = []
    xs = [16, 75, 134]
    s = lounge()                                                 # 1 ante
    people(s)
    for x in xs:
        cup(s, x, 54)
    cup(s, 75, 104)
    for x, y in ((57, 98), (78, 97), (99, 97), (120, 98)):
        chips(s, x, y, "B")
    s.mid(208, 36, "YOUR BET", AMBER), s.mid(208, 50, "< 50 >"), s.mid(208, 64, "10 TO 100", (172, 172, 172)), s.rect(180, 76, 235, 76, K)
    s.mid(208, 82, "LAST ONE IN", WHITE), s.mid(208, 93, "TAKES THE", WHITE), s.mid(208, 104, "POT", GOLD)
    s.counters(1250, 190, "POT"), s.bar((("SELECT", "RULES"), ("A", "BET"), ("B", "QUIT")))
    out.append(("Betting: everybody puts in the same", s.im))
    s = lounge()                                                 # 2 the shake
    people(s)
    for x, j in zip(xs, (0, 3, 5)):
        shaken(s, x, 54, 9 + j)
    shaken(s, 75, 104, 11)
    for x, y, d in ((62, 98, 1), (64, 112, 1), (112, 98, -1), (110, 112, -1)):           # the rattle
        for k in range(5):
            s.put(x + k * d, y - k, WHITE), s.put(x + k * d, y - k + 1, WHITE)
    s.mid(208, 78, "SHAKE!", GOLD)
    s.counters(1200, 190, "POT"), s.bar((("A", "STOP"),))
    out.append(("The shake: four cups rattle, A stops yours", s.im))
    s = lounge()                                                 # 3 your bid
    people(s)
    for x in xs:
        cup(s, x, 54)
    bubble(s, 147, 85, 4, 3)
    for i, n in enumerate((1, 3, 3, 5, 6)):
        die(s, 46 + i * 19, 120, n, False, n in (1, 5))
    cup(s, 8, 108)
    dside(s, 5, 5, 20), s.mid(208, 64, "< >  FACE", (197, 197, 197))
    s.box(179, 96, 236, 108, RUST, K, 2), s.cap(183, 99, ">"), s.cap(192, 99, "BID")
    s.cap(192, 113, "LIAR!")
    s.counters(1200, 190, "POT"), s.bar((("SELECT", "RULES"), ("A", "OK")))
    out.append(("Your bid: only your own dice show. Ones are wild", s.im))
    s = lounge()                                                 # 4 a call
    people(s)
    for x in xs:
        cup(s, x, 54)
    bubble(s, 88, 85, 8, 5)
    for i, n in enumerate((1, 3, 3, 5, 6)):
        die(s, 46 + i * 19, 120, n)
    cup(s, 8, 108)
    s.box(100, 25, 130, 40, RED, K, 2), s.cap(105, 29, "LIAR!", WHITE, None)
    for k in range(7):                                           # its tail, towards whoever said it
        s.rect(130, 29 + k, 136 - abs(k - 3) * 2, 29 + k, K)
        if 0 < k < 6:
            s.rect(129, 29 + k, 134 - abs(k - 3) * 2, 29 + k, RED)
    dside(s, 8, 5, 20, "HOUSE")
    s.counters(1200, 190, "POT"), s.bar((("A", "NEXT"),))
    out.append(("Somebody calls", s.im))
    s = lounge()                                                 # 5 the cups lift
    people(s)
    rolls = ((2, 5, 1, 4, 4), (5, 5, 6, 2, 3), (1, 2, 6, 6, 4))
    for i, x in enumerate(xs):
        for j, n in enumerate(rolls[i]):
            die(s, x - 9 + (j % 3) * 15 + (8 if j > 2 else 0), 62 + (j // 3) * 14, n, n not in (1, 5), n in (1, 5))
        cup(s, x, 54, 34, (-14, -10, 14)[i], False)
    for i, n in enumerate((1, 3, 3, 5, 6)):
        die(s, 46 + i * 19, 120, n, n not in (1, 5), n in (1, 5))
    dside(s, 8, 5, 20, "HOUSE")
    s.cap(181, 96, "COUNT", AMBER), s.cap(231, 96, "7"), s.mid(208, 112, "ONE SHORT", RED)
    s.counters(1200, 190, "POT"), s.bar((("A", "NEXT"),))
    out.append(("Every cup lifts and the dice are counted aloud", s.im))
    s = lounge()                                                 # 6 the win
    people(s, (0, 1, 2))
    chips(s, 76, 94, "GB"), chips(s, 100, 94, "RRRR")      # 190
    for x, y in ((20, 68), (40, 92), (150, 72), (128, 96), (66, 62), (112, 64)):
        s.draw(x, y, "..Y.. ..Y.. YYWYY ..Y.. ..Y..", dict(Y=GOLD, W=WHITE))
    s.mid(208, 48, "LAST ONE", GOLD), s.mid(208, 59, "IN!", GOLD), s.mid(208, 80, "+140", WHITE)
    s.counters(1390, 190, "POT"), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Winning: everybody else has been knocked out", s.im))
    s = lounge()                                                 # 7 knocked out
    people(s, (1,))
    for x in xs[::2]:
        cup(s, x, 54)
    cup(s, 8, 108)
    for i, n in enumerate((2, 2, 4, 6, 3)):
        die(s, 46 + i * 19, 120, n, True)
    dside(s, 4, 6, 15, "YOU"), s.cap(181, 94, "COUNT", AMBER), s.cap(231, 94, "2"), s.mid(208, 112, "YOU'RE OUT", RED)
    s.counters(1200, 190, "POT"), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Losing: the HOUSE went first, then you. No need to watch the rest", s.im))
    s = Screen(None, "info_box")                                 # 8 the rules, on the slot machine's own help page
    for i, (t, c) in enumerate((("LIAR'S DICE", AMBER), ("EVERYONE HIDES FIVE DICE", WHITE), ("BID HOW MANY OF A NUMBER", WHITE), ("ARE UNDER ALL THE CUPS", WHITE), ("1 COUNTS AS ANYTHING", RED),
                                ("THE NEXT BID MUST BE MORE", WHITE), ("OR THE SAME AND HIGHER", WHITE), ("TOO MANY? CALL LIAR!", WHITE), ("WHOEVER IS WRONG IS OUT", GOLD))):
        s.cap(17 if i else 17, 28 + i * 11, t, c)
    s.panel(), s.mid(208, 40, "LAST ONE IN", WHITE), s.mid(208, 52, "TAKES IT", GOLD)
    s.counters(1250, 0, "POT"), s.bar((("SELECT", "BACK"),))
    out.append(("SELECT shows the rules, as on the slot machines", s.im))
    s = lounge()                                                 # 9 no coins
    people(s)
    for x in xs:
        cup(s, x, 54)
    cup(s, 75, 104)
    s.counters(0, 0, "POT"), s.textbox("You don't have enough COINS.\nCome back with at least 10!")
    out.append(("With no coins: the game's own message box", s.im))
    return out


# ------------------------------------------------------------------ the lucky wheel
V = 0                                                            # a Voltorb: nothing
RING = [6, V, 2, V, 1, V, V, 2, V, V, 3, V, V, 2, V, 1, V, V, 2, V]
LOOK = {6: (GOLD, GOLDD, RUST), 3: (RED, REDD, WHITE), 2: (BLUE, BLUED, WHITE), 1: (PALE, (172, 180, 197), INK)}
BALL = "...####... ..#rrrr#.. .#rrrrrr#. #r##rr##r# #rw#rr#wr# #wwwwwwww# #ww####ww# .#wwwwww#. ..#wwww#.. ...####..."


R, DISC = 61, {}


def disc(hot=None):
    """the whole wheel, hub and all, drawn once the right way up: 128 by 128, which is 16 by 16 tiles and so fits an affine background's 256"""
    if hot in DISC:
        return DISC[hot]
    im = Image.new("RGBA", (128, 128))
    px, hub = im.load(), Image.open(os.path.join(G, "roulette", "center.png"))
    p = hub.getpalette()
    for y in range(128):
        for x in range(128):
            dx, dy = x - 63.5, y - 63.5
            d = math.hypot(dx, dy)
            if d > R:
                continue
            a = (math.degrees(math.atan2(dx, -dy)) + 9) % 360    # the first wedge's middle is straight up
            k = int(a // 18)
            v = RING[k]
            f = a % 18 - 9                                       # degrees off the middle of its wedge
            c = (GREY, INK)[k % 2] if not v else LOOK[v][0] if f < 4 else LOOK[v][1]
            if d > 15 and abs(f) > 9 - 40 / d:
                c = K if d > 57 or not v else WHITE if v != 1 else INK
            u, w = d * math.sin(math.radians(f)), (46 - d * math.cos(math.radians(f)))
            if not v:
                i, j = int(math.floor(u + 5)), int(math.floor(w + 5))
                if 0 <= i < 10 and 0 <= j < 10 and BALL.split()[j][i] != ".":
                    c = {"#": K, "r": RED, "w": PALE}[BALL.split()[j][i]]
            else:
                rows = FONT[str(v)]
                i, j = int(math.floor((u + len(rows[0])) / 2)), int(math.floor((w + 7) / 2))
                if 0 <= j < 7 and 0 <= i < len(rows[0]) and rows[j][i] == "#":
                    c = LOOK[v][2]
            if hot is not None and k != hot:
                c = tuple(q * 5 // 8 for q in c)
            px[x, y] = c + (255,)
            i, j = x - 32, y - 32
            if math.hypot(dx, dy) < 28 and hub.getpixel((i, j)):                     # roulette's own hub
                v = hub.getpixel((i, j))
                px[x, y] = tuple(p[v * 3:v * 3 + 3]) + (255,)
    DISC[hot] = im
    return im


def wheel(s, turn, hot=None, beat=0):
    """the disc turned as the GBA's affine background turns it: one look-up a pixel, no smoothing. The rim, its bulbs and the pointer stay put"""
    cx, cy = 87.5, 79.5
    for y in range(12, 144):
        for x in range(176):
            dx, dy = x - cx, y - cy
            d = math.hypot(dx, dy)
            if d > R + 4:
                if math.hypot(dx - 3, dy - 3) <= R + 4:
                    s.put(x, y, DEEP)
            elif d > R - 1:
                s.put(x, y, INK if d > R + 3 or d <= R else GOLD if dx + dy < -20 else GOLDD if dx + dy < 40 else GOLDK)
    art, t = disc(hot).load(), math.radians(turn)
    for y in range(128):
        for x in range(128):
            u, v = x - 63.5, y - 63.5
            if math.hypot(u, v) > R - 1:
                continue
            i, j = math.floor(u * math.cos(t) + v * math.sin(t) + 64), math.floor(-u * math.sin(t) + v * math.cos(t) + 64)
            if 0 <= i < 128 and 0 <= j < 128 and art[i, j][3]:
                s.put(24 + x, 16 + y, art[i, j][:3])
    for j in range(13):                                          # the pointer
        w = 6 - j // 2
        for i in range(-w, w + 1):
            s.put(88 + i, 12 + j, K if abs(i) == w or j == 12 else WHITE if i < -1 and j < 6 else RED if i < 2 else REDD)
    for k in range(20):                                          # bulbs round the rim, chasing
        a = math.radians(k * 18 + 9)
        x, y = round(cx + (R + 2) * math.sin(a)), round(cy - (R + 2) * math.cos(a))
        for i, j in ((0, 0), (1, 0), (0, 1), (1, 1)):
            s.put(x + i, y + j, (WHITE if (k + beat) % 2 else GOLDK) if i + j < 2 else AMBER)


def odds(s, at=None):
    s.mid(208, 36, "OUT OF 20", AMBER)
    for i, (v, n) in enumerate(((6, 1), (3, 1), (2, 4), (1, 2), (0, 12))):
        y = 48 + i * 13
        if v == at:
            s.box(179, y - 3, 236, y + 9, RUST, K, 2)
        if v:
            s.cap(184, y, "x%d" % v, LOOK[v][0])
        else:
            s.draw(184, y - 2, BALL, {"#": K, "r": RED, "w": PALE})
        s.cap(232 - width(str(n)), y, str(n))
    s.rect(180, 113, 235, 113, K)


def lucky():
    out = []
    s = Screen(MINT)
    wheel(s, 0), s.panel(), odds(s)
    s.cap(181, 120, "BET", AMBER), s.cap(206, 120, "< 50 >")
    s.counters(1250, 0), s.bar((("A", "SPIN"), ("B", "QUIT")))
    out.append(("Betting: the odds are on the wall", s.im))
    s = Screen(MINT)
    wheel(s, 203), s.panel(), odds(s)
    s.cap(181, 120, "BET", AMBER), s.cap(235 - width("50"), 120, "50")
    s.counters(1200, 0), s.bar((("SELECT", "ODDS"),)[:0] or (("A", "FASTER"),))
    out.append(("Spinning: it clicks past the pointer, slower and slower", s.im))
    s = Screen(MINT)
    wheel(s, 176, 10), s.panel(), odds(s, 3)
    s.cap(181, 120, "BET", AMBER), s.cap(235 - width("50"), 120, "50")
    for x, y in ((8, 20), (160, 26), (10, 124), (158, 126), (6, 70), (164, 76)):
        s.draw(x, y, "..Y.. ..Y.. YYWYY ..Y.. ..Y..", dict(Y=GOLD, W=WHITE))
    s.counters(1350, 150), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Winning: the wedge stays lit and the coins count up", s.im))
    s = Screen(MINT)
    wheel(s, 338, 1), s.panel(), odds(s, 0)
    s.cap(181, 120, "BET", AMBER), s.cap(235 - width("50"), 120, "50")
    s.counters(1200, 0), s.bar((("A", "AGAIN"), ("B", "QUIT")))
    out.append(("Losing: a Voltorb", s.im))
    return out


def sheet(name, title, sub, shots, cols=3):
    gap, n = 20, 3
    w, h = cols * (720 + gap) + gap, 92 + -(-len(shots) // cols) * (480 + 46)
    im = Image.new("RGB", (w, h), (30, 28, 44))
    d = ImageDraw.Draw(im)
    d.text((gap, 12), title, fill=(236, 236, 244), font=font(30, True)), d.text((gap, 52), sub, fill=(184, 180, 208), font=font(17))
    for i, (t, s) in enumerate(shots):
        x, y = gap + i % cols * (720 + gap), 86 + i // cols * (480 + 46)
        d.text((x, y), "%d  %s" % (i + 1, t), fill=(236, 236, 244), font=font(17, True))
        im.paste(s.resize((240 * n, 160 * n), Image.NEAREST), (x, y + 26))
    out = os.path.join(HERE, "mockups")
    os.makedirs(out, exist_ok=True)
    im.save(os.path.join(out, name))


def film(name, frames):
    frames = [f.quantize(255, dither=Image.NONE) for f in frames]
    frames[0].save(os.path.join(HERE, "mockups", name), save_all=True, append_images=frames[1:], duration=[30] * (len(frames) - 1) + [900], loop=0, optimize=False)


if __name__ == "__main__":
    sheet("1_blackjack.png", "Blackjack", "The slot machine's cabinet, counters, colours and bar. 240 by 160, at three times its size", blackjack())
    sheet("2_liars_dice.png", "Liar's dice", "Five dice each. A bid says how many of a number are under all the cups. Whoever is wrong when it's called is out", liar())
    sheet("3_lucky_wheel.png", "Lucky wheel", "Twenty wedges, every one as likely as the next. The hub is the roulette wheel's", lucky(), 2)
    film("2_liars_dice_shake.gif", shake()), film("3_lucky_wheel_spin.gif", spin())
