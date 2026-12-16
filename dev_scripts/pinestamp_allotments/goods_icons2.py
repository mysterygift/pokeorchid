"""The farm's goods, V2: the same things as goods_icons.py, drawn the way Ruby, Sapphire and Emerald draw their item icons.
What the 202 original icons have in common (measured):
  - one outline all the way round in near-black (49, 49, 49), one pixel, corners cut: 93% of edge pixels
  - about nine colours: three or four tones to a material, and the dark ones shift in hue (yellow to ochre, orange to brick)
  - light from the top left: a soft highlight up there, with a hard white glint on glass and skins, and the dark tone as a crescent bottom right
  - seen from above: lids, bowls and baskets are ovals you look down into, boxes show their top and two sides
  - long things lie on the diagonal, pointing up to the right
Here the inside is drawn and the outline added round it. Five palettes; every colour comes from an original item icon.

usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/goods_icons2.py   -> checks them; mock_phase7.py icons2 draws the sheet"""
import math, os
from PIL import Image

K = (49, 49, 49)
HOT = {"k": K, "w": (255, 255, 255), "y": (255, 222, 82), "o": (255, 148, 49), "O": (230, 115, 49), "R": (205, 74, 49), "B": (131, 57, 49), "h": (255, 164, 131), "p": (255, 115, 90),
       "r": (213, 57, 32), "l": (148, 222, 74), "g": (90, 180, 82), "G": (49, 98, 82), "t": (213, 164, 90), "T": (139, 90, 16)}
COOL = {"k": K, "w": (255, 255, 255), "s": (213, 205, 238), "S": (180, 172, 205), "D": (148, 139, 172), "L": (180, 246, 98), "l": (148, 222, 74), "g": (90, 180, 82), "G": (49, 98, 82),
        "a": (205, 172, 255), "b": (156, 123, 230), "c": (123, 90, 197), "d": (82, 57, 156), "r": (213, 57, 32), "y": (230, 180, 65)}
WARM = {"k": K, "w": (255, 255, 255), "m": (230, 230, 180), "1": (255, 230, 164), "2": (230, 205, 131), "3": (213, 164, 90), "4": (205, 139, 65), "5": (180, 98, 41), "6": (115, 65, 24),
        "y": (255, 222, 82), "o": (255, 148, 49), "O": (230, 115, 49), "l": (148, 222, 74), "g": (90, 180, 82), "G": (49, 98, 82)}
# the berry palette is the cool one with the Eggant Berry's own blues and greens, from its Berry Tag picture, in place of the purples and greens
BERRY = {**COOL, "L": (231, 239, 165), "l": (165, 231, 90), "g": (82, 165, 66), "G": (57, 90, 41), "a": (189, 231, 255), "b": (115, 148, 214), "c": (66, 99, 189), "d": (41, 66, 140)}
PALS = {"hot": HOT, "cool": COOL, "warm": WARM, "berry": BERRY}


class Icon:
    def __init__(self, pal, n=16):
        self.p, self.n, self.px = PALS[pal], n, {}

    def put(self, x, y, c):
        if c and c not in ". ":
            self.px[x, y] = c

    def clear(self, *cells):
        for q in cells:
            self.px.pop(q, None)

    def rows(self, x0, y0, text):
        """a letter to a pixel, '.' leaves what is there, '_' clears it"""
        for j, r in enumerate(text.split()):
            for i, c in enumerate(r):
                self.clear((x0 + i, y0 + j)) if c == "_" else self.put(x0 + i, y0 + j, c)
        return self

    def ball(self, cx, cy, rx, ry, ramp, hi=.16, e=2):
        """a round thing: highlight top left, dark crescent bottom right. ramp: glow, light, main, dark"""
        for y in range(self.n):
            for x in range(self.n):
                u, v = (x + .5 - cx) / rx, (y + .5 - cy) / ry
                if abs(u) ** e + abs(v) ** e <= 1:
                    d = math.hypot(u + .38, v + .42)
                    self.put(x, y, ramp[0 if d < hi * 2 else 1 if d < .72 else 2 if d < 1.14 else 3])
        return self

    def oval(self, cx, cy, rx, ry, c):
        for y in range(self.n):
            for x in range(self.n):
                if ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2 <= 1:
                    self.put(x, y, c(x, y) if callable(c) else c)
        return self

    def image(self):
        """with the outline put round it"""
        ring = {(x + i, y + j) for x, y in self.px for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))} - set(self.px)
        im = Image.new("RGBA", (self.n, self.n))
        for q, c in list(self.px.items()) + [(q, "k") for q in ring]:
            assert 0 <= q[0] < self.n and 0 <= q[1] < self.n, ("outline runs off the icon", q)
            im.putpixel(q, self.p[c] + (255,))
        return im


# The jars are the Bag's Jam icon pixel for pixel, 20 x 20, only recoloured (the owner, 2026-12-16: "do NOT change the shape").
# Colours go into the picture's own slots: 1 ink, 2 cream, 3 light, 4 gleam, 5-6 the rim, 7-8 the neck, 9 main
JAM = [None, (48, 48, 48), (248, 248, 232), (232, 104, 104), (248, 208, 192), (184, 136, 72), (232, 200, 136), (104, 24, 40), (168, 32, 56), (208, 56, 72)]
BLUKBERRY = JAM[:3] + [(180, 115, 238), (230, 148, 255), JAM[5], JAM[6], (57, 65, 123), (82, 57, 139), (115, 82, 189)]
# brine instead of jam. The lid's spot keeps its own two greens (a, b), and the vegetables float behind the gleam
PICKLES = JAM[:3] + [(222, 222, 139), (248, 248, 214), JAM[5], JAM[6], (49, 98, 82), (106, 139, 57), (172, 189, 90)]
PICKLES_MORE = {"a": (148, 222, 74), "b": (248, 248, 232), "G": (57, 123, 57), "g": (148, 206, 98), "e": (206, 238, 148), "o": (246, 148, 57), "O": (205, 98, 41)}
PICKLES_VEG = """.....................
                 .....................
                 ...GGG...............
                 ..GgegG......OoO.....
                 ..GeeeG.....OooooO...
                 ..GgegG.....oooOoO...
                 ...GGG..GGG..OoO.....
                 .......GgegG........."""                                # from column 3, row 12


def jar(cols, veg=None, more={}):
    im = Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics/items/icons/honey.png")); out = Image.new("RGBA", im.size)
    for y in range(24):
        for x in range(24):
            k = im.getpixel((x, y)) % 16
            if not k:
                continue
            c = cols[k]
            if veg and y < 11 and k in (3, 4):
                c = more["a" if k == 3 else "b"]
            elif veg and 12 <= y < 20 and k in (3, 9) and 0 <= x - 3 < 21:
                v = veg.split()[y - 12][x - 3]; c = more.get(v, c)
            out.putpixel((x, y), c + (255,))
    return out.crop(out.getbbox())


def sack(a, tie, mark, neck):
    """a tied sack: the gathered neck above, a full round belly below"""
    a.ball(7.5, 9.9, 6, 5, "wwsS", e=3)
    a.rows(4, 1, neck)
    a.rows(5, 4, tie)
    a.put(5, 5, "S"), a.put(9, 5, "S"), a.put(7, 6, "s")
    return a.rows(5, 7, mark)


def carrots(a):
    ax, ay, bx, by = 1.6, 14.2, 11, 4.8; n = math.hypot(bx - ax, by - ay)
    for y in range(16):
        for x in range(16):
            u, v = x + .5 - ax, y + .5 - ay
            t = (u * (bx - ax) + v * (by - ay)) / n / n; q = (u * (by - ay) - v * (bx - ax)) / n          # along it, and across it (left is +)
            half = .5 + 2.9 * min(1, t * 1.25) ** .7 if t > 0 else 0
            if 0 <= t <= 1.02 and abs(q) <= half and not (t > .93 and abs(q) > half - 1):
                a.put(x, y, "y" if .25 < q / half < .7 and t > .55 else "o" if q / half > -.1 else "O" if q / half > -.6 else "R")
    for x, y in ((6, 8), (7, 9), (9, 6), (8, 11), (4, 11), (5, 12)):
        a.put(x, y, "R")
    return a.rows(9, 1, "l..g.. lg.lg. .lglgG ..lgG. .lgGGG ......")


def pak_choi(a):
    a.ball(7.5, 10.6, 5, 4.2, "wwsS")
    a.rows(2, 1, """..ll..lL....
                    .lLLglLLlg..
                    lLlgGLlLlgG.
                    lLggGLllgggG
                    .lgGlLlgGggG
                    .GgGwlgGwgG.
                    ..GwwwGswwG.
                    ..wwSwwsSs..""")
    for x, y in ((5, 9), (5, 10), (6, 11), (9, 9), (9, 10), (9, 11), (6, 12)):
        a.put(x, y, "S")
    return a


def cabbages(a):
    a.ball(7.5, 8, 6.4, 6.2, "LlgG")
    return a.rows(1, 2, """.............
                           ....G........
                           ...l.G..wL...
                           .....G.wL....
                           .g...GL...G..
                           ..Gg.L..GG...
                           ....GLgG.....
                           .L..lG.....g.
                           ..LlG.g...G..
                           ...G...GGG...""")


def pumpkins(a):
    a.ball(3.9, 9, 3, 4.4, "yoOR"), a.ball(11.4, 9, 3, 4.4, "ooOR")
    a.ball(7.5, 9.2, 3.4, 5, "yoOR")
    a.rows(4, 4, "RBBBBR .RBBR.")                                             # the dimple the stalk sits in
    for x, y in ((4, 7), (4, 8), (4, 9), (4, 10), (10, 7), (10, 8), (10, 9), (10, 10)):
        a.put(x, y, "R")
    return a.rows(6, 1, ".lgg .lG. .lG. .GG.")


def strawberries(a):
    a.rows(2, 4, """..pppprr...
                    .phhppprrr..
                    phhppprrrrB.
                    phppprrrrrB.
                    pppprrrrrrB.
                    .ppprrrrrBB.
                    ..pprrrrBB..
                    ...prrrBB...
                    ....rrBB....
                    .....BB.....""")
    for x, y in ((5, 7), (8, 8), (4, 9), (10, 7), (7, 11), (10, 10)):
        a.put(x, y, "y")
    return a.rows(2, 2, "...l.gl.g.. .lggllggG.. lgG.gG.gGG. .G..G...G..")


def wheat(a):
    a.rows(1, 1, """..1...1...1..
                    .112.112.112.
                    .143.143.143.
                    .112.112.112.
                    .143.143.143.
                    ..34.143.34..
                    ..1341134 3..""".replace("4 3", "43"))
    return a.rows(1, 8, """...1323234...
                           ....13234....
                           ....yoOO5....
                           ....12343....
                           ...1323434...
                           ..13.234.34..
                           ..3..24...4..""")


def sweetcorn(a):
    a.rows(3, 1, """.......yyo.
                    .....yywyoO
                    ....ywyyoyO
                    ...ywyoyyoO
                    ..yyyyyoyOR
                    ..yoyyoyoO.
                    .yyyoyyoO..
                    .yoyyoyO...
                    ..yyoyO....""")
    return a.rows(1, 6, """..l.........
                           .lg........g
                           .llg......lG
                           lllgg...llgG
                           .lllgG.llgG.
                           .glllggggG..
                           ..gglggGG...
                           .tGGGGG.....""")


def tomatoes(a):
    a.ball(7.5, 8.8, 6.3, 5.3, "hprB")
    a.put(4, 6, "w"), a.put(5, 6, "w"), a.put(4, 7, "w")
    return a.rows(4, 2, """....g...
                           ...lg.l.
                           lggllgG.
                           .GlgGggG
                           .lG.Gg..
                           .G...G..""")


def eggant_berries(a):
    """the Eggant Berry of the e-Reader cards, from the Berry Tag picture the owner supplied, brought down from 24 x 27"""
    return a.rows(1, 1, """.........lLg..
                           ......gLllLgG.
                           .....gLlglllg.
                           ....gllgLlllgG
                           gG.gllgLLLlgGG
                           gLLllgGlLllgGG
                           .GggGdGLllgGg.
                           ..cbbcGlLlgGg.
                           .babbbcGgGdGg.
                           caaabbccGcdGgg
                           cbabbbbccdd.GG
                           cbbbbbbccd....
                           .cbbbbccdd....
                           ..cccddd......""")


def straw(a):
    a.rows(1, 2, """..........1..
                    .......1.122.
                    ......112221.
                    .....1212132.
                    ....1212322..
                    ...oO123231..
                    ..12oO2323...
                    .121 2oO3....""".replace("1 2", "12"))
    return a.rows(1, 10, """1213235O4...
                            23143234....
                            .5254 34....
                            ..434 4.....""".replace("4 3", "43").replace("4 4", "44"))


def veg_boxes(a):
    a.ball(4.6, 5, 2.6, 2.8, "llgG"), a.ball(11, 5.2, 2.7, 2.7, "yoOR"), a.ball(7.8, 4.4, 2.8, 2.8, "hprB")
    a.rows(7, 1, "g. Gg")
    return a.rows(1, 6, """tt.........tt
                           ttt.......tTT
                           tttttttttttTT
                           tttttttttttTT
                           .TTTTTTTTTTT.
                           .ttttttttttT.
                           .TtttttttTTT.
                           ..BBBBBBBBB..""")


def baskets(a):
    for x, y in ((1, 7), (1, 6), (2, 5), (2, 4), (3, 3), (4, 2), (5, 1), (6, 1), (7, 1), (8, 1), (9, 2), (10, 3), (11, 4), (11, 5), (12, 6), (12, 7)):
        a.put(x + 1, y, "1" if x < 5 else "2" if x < 9 else "4")
    for y in range(8, 15):
        cut = {13: 1, 14: 2}.get(y, 0)
        for x in range(1 + cut, 15 - cut):
            q = (x // 2 + y) % 2
            a.put(x, y, ("12" if x < 5 else "23" if x < 10 else "45")[q] if y < 14 else "5")
    a.oval(8, 8.6, 7, 2.6, lambda x, y: "1" if x < 5 else "2" if x < 11 else "3")
    return a.oval(8, 8.6, 5.6, 1.6, "6")


def flour(a):
    return sack(a, "ryrrr", "..y.. .y.y. ..y.. .y.y. ..y..", ".ws.s. wwsSsS .wsSS.")


def rice_flour(a):
    return sack(a, "lgggG", "...g. .ggG. .gG.. .G.l. ..ll.", ".ws.s. wwsSsS .wsSS.")


def bread(a):
    """a farmhouse loaf on the diagonal, with three cuts across its top"""
    return a.rows(1, 3, """.......3333..
                           .....33221143
                           ....322115445
                           ..33221544345
                           .322344321145
                           3223432115455
                           3234221154445
                           3432115444556
                           3411154445566
                           44154444556..
                           .4444555566..
                           ..555566.....""")


def pumpkin_tarts(a):
    """an open tart from above: a crimped crust standing over its fluted side, the filling set down inside it"""
    for x in range(1, 15):                                                  # the side
        lo = 9 + int(round(3.6 * math.sqrt(max(0, 1 - ((x - 7.5) / 7) ** 2))))
        for y in range(8, lo + 1):
            a.put(x, y, ("4" if x % 2 else "5") if x < 11 else ("5" if x % 2 else "6"))
    a.oval(7.5 + .5, 7, 7, 4.8, lambda x, y: ("1" if (x + y) % 2 else "2") if x + y < 14 else ("2" if (x + y) % 2 else "4"))
    a.oval(8, 7.2, 5.2, 3.2, lambda x, y: "O" if y < 6 and x < 12 else "o")
    return a.rows(5, 6, ".www.. wwwwm. .wmm..")


def corn_kueh(a):
    """a cut block of layered kueh, corner on, sitting on a piece of banana leaf"""
    for x in range(1, 15):
        t = int(abs(x - 7.5)) // 2 + (int(abs(x - 7.5)) % 2)
        lo, hi = 2 + t, 8 - t
        for y in range(lo, hi + 1):
            a.put(x, y, "1" if y == lo and x < 8 else "y")
        for z in range(6):
            a.put(x, hi + 1 + z, "oommOg"[z] if x < 8 else "OO22" "5G"[z])
    for x, y in ((6, 4), (9, 5), (4, 5), (7, 6), (11, 5), (8, 7)):          # kernels set in the top
        a.put(x, y, "o")
    return a.rows(5, 4, "w")


def sambal_eggant(a):
    """a shallow bowl from above, heaped"""
    for y, cut in zip(range(8, 15), (0, 0, 1, 2, 3, 4, 4)):
        for x in range(1 + cut, 15 - cut):
            a.put(x, y, ("w" if x < 5 else "s" if x < 9 else "S" if x < 12 else "D") if y < 14 else "D")
    a.oval(8, 7.6, 7, 3.5, lambda x, y: "w" if x + y < 18 else "s"), a.oval(8, 7.7, 5.6, 2.5, "r")
    a.rows(3, 2, """....ab....
                    ..aabbcb..
                    .abbcrabc.
                    rbccrabccd
                    rrcdyabcdr
                    rrrrbcddrr
                    ..rrrdrr..""")
    a.put(6, 6, "l"), a.put(9, 3, "l"), a.put(10, 4, "g")
    return a


def rice(a):
    """a sheaf of rice: the ears hang over, where wheat stands up"""
    return a.rows(1, 1, """..11..11..11..
                           .1y3.1yy3.1y3.
                           1y31.yy33.13y3
                           y3.1y1331y1.33
                           3..yy3g33y3..3
                           ...y3lgg33y...
                           .....lggG.....
                           .....oOO5.....
                           .....lgGG.....
                           ....llgGGG....
                           ...lglggGGG...
                           ...lg.lgG.G...
                           ...g..gG..G...""")


def rice_dumplings(a):
    a.rows(1, 1, """......sS.....
                    .....lLg.....
                    .....LgG.....
                    ....lLlgG....
                    ....LllgG....
                    ...lLllggG...
                    ...LlllgGG...
                    ..sssllSSSS..
                    ..LllssSgGG..
                    .lLlllsggGGG.
                    .LllllsgggGG.
                    lLllllSgggGGG
                    .ggllgSggGGG.
                    ...gggGGGG...""")
    return a


def pumpkin_kueh(a):
    """a flat little pumpkin of dough, pressed with five grooves, on a round of banana leaf"""
    a.oval(8, 11, 7, 3, lambda x, y: "l" if x + y < 15 else "g" if x < 11 else "G")
    return a.rows(2, 4, """...oooooO...
                           .oyyOooOoO..
                           oywyyOGoOooO
                           oyyOOgGGOOoO
                           ooOoooOooO55
                           oOooooOoooO5
                           OOoooOOoooO5
                           .5OooO5OO55.
                           ..55555555..""")


def seeds(a):
    return a.rows(2, 1, """..wwwwwwww..
                           .wsssssssSS.
                           .wwwwwwwwSS.
                           .wwwwwwwsSD.
                           .wwLwwlwsSD.
                           .wLlgwlgsSD.
                           .wwlgglwsSD.
                           .wwwgGwwsSD.
                           .wwwgwwwsSD.
                           .yyyGyyysSD.
                           .yryyyryySD.
                           .yyyyyyyySD.
                           .SSSSSSSSDD.""")


DRAW = dict(carrots=("hot", carrots), pak_choi=("cool", pak_choi), cabbages=("cool", cabbages), pumpkins=("hot", pumpkins), strawberries=("hot", strawberries), wheat=("warm", wheat),
            sweetcorn=("hot", sweetcorn), tomatoes=("hot", tomatoes), aubergines=("berry", eggant_berries), straw=("warm", straw), vegbox=("hot", veg_boxes),
            basket=("warm", baskets), flour=("cool", flour), bread=("warm", bread), tart=("warm", pumpkin_tarts),
            corn_kueh=("warm", corn_kueh), sambal=("berry", sambal_eggant), rice=("warm", rice), rice_flour=("cool", rice_flour), rice_dumplings=("cool", rice_dumplings),
            pumpkin_kueh=("warm", pumpkin_kueh), seeds=("cool", seeds))


# ---------------------------------------------------------------- the loaf at the Bag's own 24 x 24
def bag_loaf(a):
    """the same loaf, with room for its cuts and the flour on it"""
    ax, ay, bx, by = 2.5, 17.5, 21, 7.5; n = math.hypot(bx - ax, by - ay)
    for y in range(24):
        for x in range(24):
            u, v = x + .5 - 11.75, y + .5 - 12.5
            t = (u * (bx - ax) + v * (by - ay)) / n; q = (u * (by - ay) - v * (bx - ax)) / n             # along the loaf, and across it (up is +)
            if abs(t / 10.4) ** 2.6 + abs(q / 6.6) ** 2.2 > 1:
                continue
            c = "2" if q > 3.4 else "3" if q > .4 else "4" if q > -3 else "5" if q > -5.2 else "6"
            if t > 7 and c in "234":
                c = {"2": "3", "3": "4", "4": "5"}[c]
            k = (t + q * .75 + 20) % 5.2                                   # three cuts, each with a pale lip and a shadow
            if q > -2.4 and q < 5 and abs(t + q * .75) < 7.8:
                c = "1" if k < 1.5 else "5" if k < 2.5 else c
            a.put(x, y, c)
    return a


BAG = {"farm_loaf": ("warm", bag_loaf)}                                    # the jam keeps the icon it has


def bag_icons():
    return {n: f(Icon(p, 24)).image() for n, (p, f) in BAG.items()}


def bag_picture(name):
    """an item's own Bag icon, at real size without the empty rows: Kaya Toast already has one, so the kitchen shows that"""
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics", "items"); im = Image.open(os.path.join(d, "icons", name + ".png")); out = Image.new("RGBA", im.size)
    cols = [tuple(map(int, r.split())) for r in open(os.path.join(d, "icon_palettes", name + ".pal")).read().split("\n")[3:19]]
    for y in range(im.height):
        for x in range(im.width):
            if im.getpixel((x, y)) % 16:
                out.putpixel((x, y), cols[im.getpixel((x, y)) % 16] + (255,))
    return out.crop(out.getbbox())


def icons():
    out = {}
    for n, (p, f) in DRAW.items():
        a = Icon(p)
        try:
            f(a); out[n] = a.image()
        except (AssertionError, KeyError) as e:
            raise SystemExit("%s: %r" % (n, e))
    out["strawberry_jam"], out["berry_jam"], out["pickles"] = jar(JAM), jar(BLUKBERRY), jar(PICKLES, PICKLES_VEG, PICKLES_MORE)
    out["kaya_toast"] = bag_picture("kaya_toast")
    return out


if __name__ == "__main__":
    got = icons(); print("%d icons, %d palettes" % (len(got), len(PALS)), {n: len({q for q in i.get_flattened_data() if q[3]}) for n, i in got.items()})
