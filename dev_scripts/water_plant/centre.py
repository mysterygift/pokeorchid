"""The visitor centre's room, and Courtney in plain clothes (docs/orchid/water_plant.md, W6c). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/centre.py

Emerald's own museum pieces: the Lilycove Museum's sage walls, the Oceanic Museum's tables and desk, the Pretty Petal shop's plants and boards.
The five models on the tables are new, and the Pokémon on them are the game's own."""
import falls as F
import wart_gen3 as W
import depth
import art_gen3 as g3
from art import Art, rect
from art_depth import SHADOW
from falls import kit
from PIL import Image
import tsio

OC, LC, PP = "oceanic_museum", "lilycove_museum", "pretty_petal_flower_shop"
for s in (OC, LC, PP):
    kit._pairs[s] = tsio.Pair("primary/building", "secondary/" + s)
INK = (65, 74, 106)
G1, G2, G3, G4 = (205, 238, 172), (131, 197, 115), (74, 148, 90), (41, 98, 74)               # the centre's greens
WOOD = {(238, 238, 255): (246, 222, 180), (222, 222, 238): (238, 205, 156), (205, 205, 222): (222, 180, 131)}


def ramp(sec, n, to):
    import ice_gen3 as I
    return I.by_light(kit.meta(sec, n), to)


BOARDS = ramp(PP, 0x201, ((222, 189, 139), (230, 205, 156), (238, 213, 172)))
SHADE = ramp(PP, 0x202, ((189, 156, 115), (197, 164, 123), (205, 172, 131)))
RUG = ramp(OC, 0x201, (G3, (98, 172, 106), G2, (164, 213, 139)))


def greener(im):
    """the museum's gold and peach trim in timber, its tables left cream"""
    return kit.recolour(im, TRIM)


TRIM = {}
for n in (0x232, 0x233, 0x234, 0x248, 0x249, 0x24A, 0x260):
    for c in set(p[:3] for p in kit.meta(OC, n).get_flattened_data()):
        r, g, b = c
        if r > 180 and b < 140 and r - b > 60:
            TRIM[c] = (189, 131, 82) if r < 225 else (222, 164, 106)
_mat = sorted({p[:3] for p in kit.meta(OC, 0x20A).get_flattened_data()}, key=lambda c: c[1])
MAT = dict(zip(_mat, (G3, G2, G1) if len(_mat) == 3 else (G3, G2)))
FLOOR = [kit.meta(OC, n) for n in (0x201, 0x202, 0x203, 0x222, 0x223, 0x241, 0x243, 0x245)]


def piece(sec, n, colours=None):
    """a museum piece with its floor taken out from round the outside only, so white tops and panes stay"""
    im = kit.meta(sec, n).copy()
    floor = {p[:3] for k in (0x201, 0x202) for p in kit.meta(sec, k).get_flattened_data()} if sec != LC else {p[:3] for k in (0x268, 0x269, 0x270, 0x271) for p in kit.meta(sec, k).get_flattened_data()}
    p, st, seen = im.load(), [(x, y) for x in range(16) for y in range(16) if x in (0, 15) or y in (0, 15)], set()
    while st:
        x, y = st.pop()
        if (x, y) in seen or not (0 <= x < 16 and 0 <= y < 16) or p[x, y][3] == 0 or p[x, y][:3] not in floor:
            continue
        seen.add((x, y))
        p[x, y] = (0, 0, 0, 0)
        st += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return kit.recolour(im, colours) if colours else im


class Hall(kit.Room):
    def __init__(self, w, h):
        super().__init__(w, h, PP, 0x201)
        for y in range(h):
            for x in range(w):
                self.lay(x, y, PP, 0x201, BOARDS)

    def lay(self, x, y, sec, n, colours=None, solid=False):
        im = kit.meta(sec, n)
        self.im.paste(kit.recolour(im, colours) if colours else im, (x * 16, y * 16))
        self.count(sec, n)
        self.solid[y][x] = solid

    def put(self, x, y, sec, n, colours=None, solid=True):
        self.im.alpha_composite(piece(sec, n, colours), (x * 16, y * 16))
        self.count(sec, n)
        self.solid[y][x] = solid

    def shadow(self, x0, y0, x1, y1):
        """the floor's own darker shades, in pixels"""
        p = self.im.load()
        dark = {**dict(zip(BOARDS.values(), SHADE.values())), **{G2: (98, 172, 106), (164, 213, 139): G2, (98, 172, 106): G3, G3: G4}}
        for y in range(y0, min(y1 + 1, self.im.height)):
            for x in range(x0, min(x1 + 1, self.im.width)):
                c = p[x, y][:3]
                if c in dark:
                    p[x, y] = dark[c] + (255,)


def table(m, x, y, w, h):
    """the Oceanic Museum's table, any size"""
    m.shadow(x * 16 + 6, y * 16 + 10, (x + w) * 16 + 5, (y + h) * 16 + 3)
    for j in range(h):
        for i in range(w):
            e = 0 if i == 0 else 2 if i == w - 1 else 1
            if 0 < j < h - 1:                                       # the top goes on: the last line of its first row, repeated
                line = piece(OC, (0x22A, 0x22B, 0x22C)[e]).crop((0, 15, 16, 16)).resize((16, 16))
                m.im.alpha_composite(line, ((x + i) * 16, (y + j) * 16))
                m.new.setdefault(("table", e), (line, 0, 0))
                m.solid[y + j][x + i] = True
            else:
                m.put(x + i, y + j, OC, ((0x22A, 0x22B, 0x22C) if j == 0 else (0x232, 0x233, 0x234))[e], TRIM)


# ------------------------------------------------------------------ the models
GR, GR2, GR3 = (148, 213, 123), (115, 189, 98), (74, 148, 82)
WA, WA2, WA3 = (115, 189, 246), (74, 131, 205), (205, 238, 255)
RK, RK2, RK3, RK4 = (222, 180, 164), (172, 131, 123), (131, 90, 90), (98, 65, 82)
SA, SA2 = (238, 213, 148), (213, 172, 98)


def tree(a, x, y):
    for i, j in depth.oval(11, 10):
        a.put(x + i, y + j, GR if i + j < 8 else GR3)
    rect(a, x + 4, y + 9, x + 6, y + 12, RK4)
    for i, j in depth.ring(depth.oval(11, 10)):
        a.put(x + i, y + j, (41, 98, 65))


def pool(a, x, y, w, h, c=(WA, WA2, WA3)):
    m = depth.oval(w, h)
    for i, j in m:
        a.put(x + i, y + j, c[1] if (i, j - 2) not in m else c[0])
    rect(a, x + w // 2 - 3, y + h * 2 // 3, x + w // 2 + 2, y + h * 2 // 3, c[2])


def tuft(a, x, y, c, d):
    rect(a, x, y + 2, x + 1, y + 6, d), rect(a, x + 2, y, x + 3, y + 6, c), rect(a, x + 4, y + 2, x + 5, y + 6, d)


def ground(W_, H, c, d, edge=INK):
    """the model's own base: a shallow tray with a timber rim, its top showing"""
    a = Art(W_, H)
    depth.extrude(a, 0, 0, depth.slab(W_, H - 5, 2), 4, [c], [(222, 164, 106), (189, 131, 82)], edge, edge)
    for x, y in depth.slab(W_ - 2, 3, 0):
        a.put(x + 1, y + 1, (246, 205, 148)) if 1 < x < W_ - 4 else None
    for k in range(0, (W_ - 16) * (H - 16) // 70):
        x, y = 6 + (k * 37) % (W_ - 14), 8 + (k * 23) % max(1, H - 20)
        rect(a, x, y, x + 2, y + 1, d)
    return a


def cliff(a, x0, y0, x1, h, cols=(RK, RK2, RK3)):
    """a ledge: its top, then its face in broad ribs"""
    rect(a, x0, y0, x1, y0 + 4, cols[0]), rect(a, x0, y0 + 5, x1, y0 + 4 + h, cols[1])
    for x in range(x0, x1 + 1):
        if (x - x0) % 8 in (5, 6, 7):
            rect(a, x, y0 + 6 + (x - x0) // 8 % 2, x, y0 + 4 + h, cols[2])
    rect(a, x0, y0 - 1, x1, y0 - 1, RK4), rect(a, x0, y0 + 5 + h, x1, y0 + 5 + h, RK4)
    rect(a, x0, y0, x0, y0 + 4 + h, RK4), rect(a, x1, y0, x1, y0 + 4 + h, RK4)


def model(kind, w, h):
    if kind == "falls":
        a = ground(w, h, GR, GR2)
        cliff(a, 4, 4, w - 5, 13)
        c = w // 2
        pool(a, c - 24, 18, 48, 22)
        rect(a, c - 9, 3, c + 8, 24, WA2)
        for x in range(c - 8, c + 8, 4):
            rect(a, x, 4, x + 1, 24, WA), rect(a, x + 2, 8, x + 2, 24, WA3)
        for x in range(c - 10, c + 9, 5):
            for i, j in depth.oval(6, 3):
                a.put(x + i, 23 + j, (255, 255, 255))
        rect(a, c - 5, 38, c + 6, h - 6, WA), rect(a, c - 6, 38, c - 5, h - 6, WA2)
        for x, y in ((6, 22), (16, 27), (w - 17, 22), (w - 27, 28), (w - 14, 36)):
            tree(a, x, y)
    elif kind == "marsh":
        a = ground(w, h, (123, 164, 90), (98, 139, 74))
        for q in ((5, 6, 24, 11), (32, 14, 20, 12), (8, 21, 18, 10)):
            pool(a, *q, (((82, 148, 148), (57, 106, 123), (164, 213, 197))))
        for x, y in ((4, 13), (28, 5), (48, 6), (27, 24), (46, 26), (22, 15)):
            tuft(a, x, y, GR, GR3)
    elif kind == "plain":
        a = ground(w, h, (213, 205, 115), (189, 172, 82))
        pool(a, 20, 18, 22, 11)
        for x, y in ((5, 7), (13, 4), (46, 5), (50, 13), (5, 22), (47, 24)):
            tuft(a, x, y, (238, 230, 156), (172, 148, 65))
        tree(a, 26, 3)
    elif kind == "reef":
        a = ground(w, h, WA, (148, 213, 255))
        rect(a, 1, h - 12, w - 2, h - 6, SA), rect(a, 1, h - 13, w - 2, h - 13, (255, 255, 255))
        rect(a, 2, 4, w - 3, 7, WA2)
        for x, y, c, d in ((7, 12, (246, 131, 148), (189, 74, 98)), (44, 9, (246, 180, 98), (197, 115, 57)), (26, 8, (205, 148, 222), (139, 82, 164))):
            rect(a, x + 3, y + 2, x + 5, y + 11, c), rect(a, x, y, x + 1, y + 6, c), rect(a, x, y + 6, x + 8, y + 7, c), rect(a, x + 7, y + 1, x + 8, y + 6, c)
            rect(a, x + 5, y + 2, x + 5, y + 11, d), rect(a, x, y + 8, x + 2, y + 8, d), rect(a, x + 8, y + 1, x + 8, y + 7, d)
    else:
        a = ground(w, h, RK2, RK3)
        cliff(a, 3, 5, w - 4, 11, (RK2, RK3, RK4))
        for i, j in depth.oval(18, 14):
            a.put(22 + i, 9 + j, (49, 32, 49)) if j < 12 else None
        for x, y in ((8, 22), (46, 20), (16, 27)):
            rect(a, x + 2, y, x + 3, y + 8, RK), rect(a, x + 4, y + 2, x + 5, y + 8, RK2), rect(a, x, y + 4, x + 1, y + 8, RK)
            rect(a, x + 6, y + 4, x + 6, y + 8, RK4), rect(a, x, y + 9, x + 6, y + 9, RK4)
        rect(a, 34, 26, 37, 28, (115, 189, 246)), rect(a, 38, 24, 41, 28, (164, 213, 255)), rect(a, 34, 29, 41, 29, WA2)
    return a.image()


SETS = {"falls": ("lotad", "marill", "psyduck"), "marsh": ("wooper", "croagunk"), "plain": ("phanpy", "doduo"), "reef": ("corsola", "luvdisc"), "cave": ("aron", "geodude")}


def small(name, f=0):
    im = kit.pokemon(name, f)
    b = im.getbbox()
    return im.crop(b)


def display(m, kind, x, y, w, h, at):
    table(m, x, y, w, h)
    im = model(kind, w * 16 - 8, h * 16 - 11)
    m.art(im, x * 16 + 4, y * 16 + 1, ("model", kind))
    for n, (u, v) in zip(SETS[kind], at):
        p = small(n)
        m.im.alpha_composite(p, (x * 16 + 4 + u, y * 16 + 1 + v - p.height))
    m.im.alpha_composite(label(), (x * 16 + w * 8 - 12, (y + h) * 16 - 9))


def label():
    """a card on the table's edge, in the region's own letters"""
    a = Art(24, 8)
    rect(a, 0, 0, 23, 7, INK), rect(a, 1, 1, 22, 6, (255, 255, 255))
    for x in (3, 8, 13, 18):
        rect(a, x, 2, x + 2, 2, G4), rect(a, x + (x // 5) % 3, 3, x + (x // 5) % 3, 5, G4)
    return a.image()


# ------------------------------------------------------------------ Courtney, out of uniform
HAIR, COAT = ((82, 65, 123), (131, 106, 180), (180, 148, 222), (222, 197, 246)), ((41, 74, 82), (74, 123, 115), (123, 172, 148))


def courtney(frame):
    """woman_5's nine frames, so it can walk: Courtney's lilac hair, a sea-green cardigan, a white shirt and brown shoes"""
    im = Image.open("graphics/object_events/pics/people/woman_5.png")
    pal = im.getpalette()
    out = Image.new("RGBA", (16, 32))
    for y in range(32):
        for x in range(16):
            v = im.getpixel((frame * 16 + x, y))
            if v:
                out.putpixel((x, y), PLAIN.get(v, tuple(pal[v * 3:v * 3 + 3])) + (255,))
    return out


PLAIN = {13: HAIR[0], 12: HAIR[1], 11: HAIR[2], 7: HAIR[0], 10: COAT[0], 9: COAT[1], 8: COAT[2], 5: (189, 131, 82), 6: (123, 82, 57)}


def wall(m):
    """the Lilycove Museum's sage wall: cornice, face, skirting with the shade under it"""
    for x in range(m.w):
        for y, n in ((0, 0x281), (1, 0x289), (2, 0x27D)):
            m.lay(x, y, LC, n, None, True)
    p = m.im.load()
    for x in range(m.w * 16):                                      # the tile floor under the skirting becomes boards in shade
        for y in range(32, 48):
            if y > 39:
                p[x, y] = kit.recolour(kit.meta(PP, 0x202), SHADE).getpixel((x % 16, y % 16))


def room(people=True, windows=(3, 14)):
    """windows: where they go on the back wall. The game has only the left one, and keeps the right half of the wall bare for Professor Palm's findings"""
    m = Hall(21, 16)
    wall(m)
    for x, y in [(x, y) for y in range(5, 15) for x in range(6, 15) if y in (5, 10) or x in (6, 14) and y < 11 or 9 <= x <= 11 and y > 10]:
        m.lay(x, y, OC, 0x201, RUG)
    for x in (9, 10, 11):
        m.lay(x, 15, OC, 0x20A, MAT)
    display(m, "falls", 7, 6, 7, 4, ((16, 47), (68, 46), (32, 34)))
    display(m, "marsh", 1, 4, 4, 3, ((8, 30), (34, 27)))
    display(m, "plain", 16, 4, 4, 3, ((4, 31), (37, 29)))
    display(m, "cave", 1, 8, 4, 3, ((34, 33), (6, 24)))
    display(m, "reef", 16, 9, 4, 3, ((16, 27), (38, 24)))
    m.art(names(), 9 * 16, 10, ("names",))                        # the petition, framed, over the model it's about
    for x in windows:
        m.art(window(), x * 16 + 8, 8, ("window",))
    for x in (0, 7, 13, 20):
        pot(m, x, 2)
    for x, y in ((0, 14), (20, 14), (6, 4), (14, 4)):
        pot(m, x, y)
    for x in (17, 18):
        m.put(x, 13, PP, 0x22E), m.put(x, 14, PP, 0x236)
    for x, y in ((15, 13), (15, 14)):
        m.put(x, y, PP, 0x245, None, False)
    desk(m, 2, 13)
    if people:
        crowd(m)
    return m


def window():
    """2 x 2 squares: a wide pane with the valley in it"""
    a = Art(32, 26)
    rect(a, 0, 0, 31, 25, INK), rect(a, 1, 1, 30, 23, (222, 164, 106)), rect(a, 1, 24, 30, 24, (189, 131, 82))
    rect(a, 3, 3, 28, 21, (205, 238, 255)), rect(a, 3, 12, 28, 21, GR2), rect(a, 3, 12, 28, 13, GR)
    for x, y in ((4, 8), (19, 6), (11, 10)):
        for i, j in depth.oval(9, 10):
            if 3 <= x + i <= 28 and y + j < 22:
                a.put(x + i, y + j, GR3)
    rect(a, 15, 3, 16, 21, (222, 164, 106))
    return a.image()


def names():
    """the petition, both sides of it, framed: two long columns of names"""
    a = Art(48, 26)
    rect(a, 0, 0, 47, 25, INK), rect(a, 1, 1, 46, 24, (222, 164, 106)), rect(a, 1, 23, 46, 24, (189, 131, 82)), rect(a, 3, 3, 44, 22, (255, 255, 246))
    rect(a, 23, 3, 24, 22, (222, 164, 106))
    for c in (5, 26):
        for r in range(5):
            rect(a, c, 5 + r * 3, c + (12, 15, 9, 14, 11)[(r + c) % 5], 5 + r * 3, G4 if c < 20 else (172, 74, 74))
    return a.image()


def pot(m, x, y):
    """the flower shop's potted plant"""
    m.shadow(x * 16 + 4, y * 16 + 12, x * 16 + 19, y * 16 + 17)
    im = piece(PP, 0x225).crop((3, 0, 13, 16))
    m.im.alpha_composite(im, (x * 16 + 3, y * 16)), m.count(PP, 0x225)
    m.solid[y][x] = True


def desk(m, x, y):
    """the front desk, with leaflets: the museum's table"""
    m.shadow(x * 16 + 6, y * 16 + 10, (x + 4) * 16 + 5, (y + 2) * 16 + 3)
    for j, r in enumerate(((0x22A, 0x22B, 0x22B, 0x22C), (0x232, 0x248, 0x249, 0x234))):
        for i, n in enumerate(r):
            m.put(x + i, y + j, OC, n, TRIM)


CROWD = (("pokemon_ranger_m", 5, 5, "left"), ("little_boy", 3, 7, "up"), ("girl_1", 2, 7, "up"), ("woman_2", 5, 7, "left"),
         ("pokemon_ranger_f", 15, 7, "left"), ("boy_1", 8, 10, "up"), ("little_girl", 9, 10, "up"), ("twin", 12, 10, "up"), ("man_3", 13, 10, "left"),
         ("camper", 17, 7, "up"), ("girl_2", 18, 7, "up"), ("pokemon_ranger_m", 15, 10, "right"), ("little_boy", 17, 12, "up"), ("boy_2", 19, 12, "up"),
         ("mom", 16, 12, "right"), ("cooltrainer_f", 2, 11, "up"), ("pokemon_ranger_f", 5, 9, "left"), ("expert_m", 10, 3, "up"), ("teala", 3, 12, "down"))


def crowd(m):
    for n, x, y, f in CROWD:
        m.who(clerk() if n == "teala" else kit.person(n, f), x, y)
    m.who(courtney(0), 10, 10), m.who(kit.person("brendan/walking", "up"), 10, 11)


def clerk():
    """the petition's own clerk, in the same colours as at the table"""
    return kit.person("clerk", "down", pal="npc_1")


def peoplesheet():
    """in uniform, then every frame of the plain clothes"""
    im = Image.new("RGBA", (13 * 20, 36), (115, 197, 164, 255))
    for i, f in enumerate(("down", "up", "left")):
        im.alpha_composite(kit.person("courtney", f), (i * 20 + 2, 2))
    for i in range(9):
        im.alpha_composite(courtney(i), ((i + 4) * 20 + 2, 2))
    return im


def old(name):
    g, _, sec = kit.grid(name, True)
    im = Image.new("RGBA", (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, n in enumerate(r):
            im.paste(kit.meta(sec, n), (x * 16, y * 16))
    return im


if __name__ == "__main__":
    m = room()
    got = room(False).reach((10, 14))
    print("walkable from the door:", len(got), "new:", m.budget())
    wide = Image.new("RGBA", (336, 9 * 16 + 14 * 16 + 8))
    wide.paste(old("SlateportCity_OceanicMuseum_1F"), (0, 0)), wide.paste(old("LilycoveCity_LilycoveMuseum_2F").crop((0, 0, 336, 208)), (0, 152))
    kit.sheet("14_visitor_centre.png", "The visitor centre, inside", [("The centre, with its crowd. Courtney is in front of the model of the falls", m.render()),
              ("Where the tables, desk and walls come from: Emerald's Oceanic Museum and Lilycove Museum", wide), ("Courtney: the uniform, and every step in plain clothes", peoplesheet())], 2, 2, (
        "Five models: Moongrove Marsh, the East Reserve, Mt. Batok, the sea by Corral City and, in the middle, Kantu Falls. Every species on them lives there in the game.",
        "The framed pages are the petition, with both sides' names. Nothing here is in the game."))
