"""Icons for the ranch's goods, to the same rules and palettes as goods_icons2.py. Milk is the Bag's Moomoo Milk as it is, since that's what it becomes.
usage: imported by mock_phase8.py, and later by export_screens.py"""
import goods_icons2 as G2
from goods_icons2 import Icon


def wool(a):
    """a fleece, all curls"""
    return a.rows(1, 2, """...www..www...
                           ..wwwwwwwwwww.
                           .wwSSswwwSSsws
                           wwSwwSswSwwSws
                           wwSwswwwSwswwS
                           wwwSSwwwwSSwsS
                           swwwwwwwwwwwsS
                           wwwSSswwSSswsS
                           .wSwwSsSwwSsS.
                           .sSwswwSwswsS.
                           ..ssswwssssSS.
                           ...Ssss.SSS...""")


def eggs(a):
    """three, on straw"""
    return a.rows(1, 1, """.....wwww.....
                           ....wwwww2....
                           ....wwwwm2....
                           ..wwwwwwm2ww..
                           .wwwww4wwwww2.
                           .wwwwm4wwwwm2.
                           wwwwwm4wwwwmm2
                           wwwwwm4wwwwmm2
                           3wwwm24wwwwm24
                           13mm2143mmm245
                           y113411y341145
                           .4y11y41134y5.
                           ..4455445545..""")


def cheese(a):
    """a wedge, its top and its cut side showing"""
    return a.rows(1, 2, """..........yy..
                           .......yyyyyy.
                           ....yyyyyyyyyy
                           .yyyyyyyyyyyyy
                           wwwwwwwwwwwwwy
                           yyyyyyOoyyyyyo
                           yOoyyyooyyyyyo
                           yooyyyyyyOOoyo
                           yyyyOoyyyOooyo
                           yyyyyyyyyyyyoO
                           ooooooooooooOO""")


def feed(a):
    """an open sack, heaped, so it can't be taken for flour"""
    return a.rows(1, 1, """....yoyyoy....
                           ...yyoyyyoyy..
                           ..1yyyoyyoyy3.
                           ..11yyyyyyy33.
                           ..2111111133..
                           ...22222344...
                           ..222222233445
                           .2222llg233445
                           .222lgggG33445
                           .2222lgG333445
                           .322224g334455
                           ..32222334455.
                           ...33334455...""")


def cushion(a):
    """plump, with a button and piped edge"""
    for y in range(16):
        for x in range(16):
            u, v = abs(x + .5 - 8) / 7, abs(y + .5 - 8.4) / 5.4
            if u ** 3.4 + v ** 3.4 <= 1 + .12 * (u > .8 and v > .8):
                a.put(x, y, "w" if x + y < 11 else "s" if x + 1.4 * y < 25 else "S")
    for x, y in ((1, 3), (14, 3), (1, 13), (14, 13)):
        a.put(x, y, "r")
    a.rows(5, 6, "S..... .S..S. ..rr.. ..rr.. .S..S.")
    for x in range(3, 13):
        a.put(x, 13, "r" if (x % 2) else "S")
    return a


def nasi_lemak(a):
    """a mound of rice on banana leaf, with egg, sambal and cucumber"""
    a.oval(8, 11, 7, 4, lambda x, y: "l" if x + y < 15 else "g" if x < 11 else "G")
    for x in range(3, 14, 3):
        a.put(x, 13, "g")
    a.ball(6, 6.4, 4, 4, "www1")
    a.rows(3, 5, "..1... .....1 .1.... ....1."),
    a.rows(9, 6, "rRr. hrrR rrRB .RB.")
    a.rows(8, 10, ".www. wyyow wyoow .www.")
    return a.rows(2, 10, ".lw. lwgl .ll.")


# ---- V2: the owner asked for a perspective pass on these four (16 December 2026). Tops you look down on, and fronts in shade

def wool2(a):
    """a fleece rolled up the way they're stored, on its side: the top lit, the rolled end showing on the right, and twine round it"""
    return a.rows(1, 3, """..www.www.....
                           .wwwwrwwwSss..
                           wwswwwrwSsDDs.
                           wwwwwwrwSDwwDs
                           wwwwswrSsDwDDs
                           swwwwwrSsDwwws
                           swswwsrSsDDDDs
                           sssswsrsSsDDs.
                           SssSssrssSsss.
                           SSssSrsSsSS...
                           .SSS.SSS......""")


def egg(a, x, y, light, main, dark, glint):
    rows = ("..LL..", ".LGLM.", ".LLLM.", "LLLMMM", "LLMMMD", "MMMMDD", ".MMDD.", "..DD..")
    cells = {(x + i, y + j): {"L": light, "M": main, "D": dark, "G": glint}[c] for j, r in enumerate(rows) for i, c in enumerate(r) if c != "."}
    for cx, cy in cells:
        for q in ((cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
            if q in a.px:                                                   # the line between it and what's behind
                a.put(*q, "6")
    for q, c in cells.items():
        a.put(*q, c)


def eggs2(a):
    """a white one, a brown one and a cream one, each with its own outline, sat in a nest of straw"""
    egg(a, 4, 1, "1", "2", "3", "w")
    egg(a, 1, 4, "w", "w", "m", "w")
    egg(a, 8, 4, "3", "4", "5", "1")
    return a.rows(1, 10, """......y.......
                            yy.y.y1yy..y.3
                            1yyy1yy3yy1y34
                            .4y3yy4y13y45.
                            ...44543445...""")

def feed2(a):
    """an open sack: you look down into its round mouth, full to the brim, over a rolled rim. The front's in shade to the right"""
    a.rows(1, 5, """.222222233344.
                    .222222233344.
                    .2222lg233344.
                    2222llgG333445
                    222lllgG333445
                    222llggG333445
                    2222lgG3333445
                    .322223333445.
                    ..3333334455..""")
    a.oval(8, 4.5, 6.5, 3.6, lambda x, y: "1" if x + y < 11 else "2" if x < 11 else "3")      # the rolled rim
    a.oval(8, 4.2, 5, 2.3, "5")
    return a.rows(4, 2, "..yyyy.. yyoyyyoy yyyoyyyo .oyyoyo.")


def cushion2(a):
    """two of them, one on top of the other: the top one's face with its button, and the fronts below"""
    a.rows(1, 9, """..DDDDDDDDDD..
                    .aaabbbbbbbbc.
                    abbbbbbbbbbccc
                    rrrrrrrrrrrrrr
                    .ccccccccccdd.""")
    return a.rows(1, 2, """..wwwwwwwwww..
                           .wwwwwwwwwwws.
                           wwwwwwrrwwwwss
                           wwwwwsrrswwsss
                           wwwwwwsswwssss
                           rrrrrrrrrrrrrr
                           .sssssssSSSSS.""")


V1 = {"wool": ("cool", wool), "eggs": ("warm", eggs), "feed": ("warm", feed), "cushion": ("cool", cushion)}

DRAW = {"wool": ("cool", wool2), "eggs": ("warm", eggs2), "cheese": ("hot", cheese), "feed": ("warm", feed2), "cushion": ("cool", cushion2), "nasi_lemak": ("hot", nasi_lemak)}
NAMES = {"wool": "Wool", "milk": "Milk", "eggs": "Eggs", "cheese": "Cheese", "feed": "Feed", "cushion": "Wool cushions", "nasi_lemak": "Nasi lemak"}


def icons(draw=DRAW):
    out = {}
    for n, (p, f) in draw.items():
        i = Icon(p)
        if n == "nasi_lemak":
            i.p = {**G2.HOT, "1": (230, 230, 180)}                          # the rice's shadow: WARM's cream
        out[n] = f(i) and i.image()
    if draw is DRAW:
        out["milk"] = G2.bag_picture("moomoo_milk")
    return out
