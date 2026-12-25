"""08: round 3 of the inside. The owner: "make the interior map bigger and have multiple floors for different rooms etc.
Definitely just have the ground floor be a reception." So the studio becomes three maps joined by a lift, as vanilla does
it (the Battle Tower's lift door on every floor, the same spot each time, and a lift car map between them):

  1F  16 x 11  reception only: the way in at the foot, a U-shaped desk under the station's emblem, a screen on the wall
               with the live programme, a seating corner, the lift
  2F  29 x 12  the studio: three sets in a row on the back wall, each in its own bay with a light either side and its
               camera in front (weather and green screen, news desk and video wall, interview chairs); a lift landing
               behind a full wall; a walkway along the front
  3F  24 x 12  the gallery (monitor bank, vision mixer) and the newsroom (four desks under the wall screens), full walls
               between landing, gallery and newsroom; the same walkway along the front
  car  5 x 7   the lift car (vanilla Battle Tower car), walls recoloured onto the Dome's wall palette

Every floor: the same back wall (lamp strip, two rows of wall, red skirting), the lift at x1-3, mint floor where people
walk and blue-grey in the rooms. New pieces (V1 first pass, V2 depth pass): the lobby's wall screen, a floor plaque by the
lift (one per floor, invented script) and the on-air light by the studio. Run: .venv/bin/python inside3.py
"""
import os
import sys

from kit import *
import inside
import inside2 as I
import new_tiles as N
from camera import camera_tiles2

sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402

V = 2
D, RC, LAB = I.D, I.RC, I.LAB
BF = Source("building", "battle_frontier", "Battle Frontier")
P7, P10, PB2 = D.p.pal(7), D.p.pal(10), D.p.pal(2)
blue, mint = I.blue, I.mint

# Battle Dome palette 7 roles (walls, floors, skirting reds, lamp)
W_INK, W_GREY, W_SHADE, W_WHITE, W_WALL, M_DARK, M_MID, M_LIGHT, B_DARK, B_MID, B_LIGHT = 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
R_DARK, R_MID, R_LIGHT, LAMP = 12, 13, 14, 15


# ------------------------------------------------------------------ glyphs (dev_scripts/gateways/sign_font.txt)
def glyphs():
    out, cur = {}, None
    for line in open(os.path.join(ROOT, "dev_scripts", "gateways", "sign_font.txt")).read().split("\n"):
        if line.startswith("//") or not line.strip():
            continue
        if line.startswith(":"):
            cur = line[1:].strip()
            out[cur] = []
        elif cur:
            out[cur].append(line.strip())
    return out


FONT = glyphs()


def write(a, x, y, word, c):
    """invented letters, 7 rows tall, one column apart; returns the width"""
    x0 = x
    for ch in word:
        rows = FONT[ch]
        for j, r in enumerate(rows):
            for i, v in enumerate(r):
                if v == "#":
                    a.put(x + i, y + j, c)
        x += len(rows[0]) + 1
    return x - x0 - 1


def word_w(word):
    return sum(len(FONT[ch][0]) for ch in word) + len(word) - 1


FLOOR_WORD = {1: "mh", 2: "mf", 3: "md"}     # not meant to be read: one shape a floor
ONAIR = "on"


# ------------------------------------------------------------------ new pieces
def screen_v1():
    """lobby wall screen, first pass: a flat panel, one dark frame, the programme pasted in"""
    a = N.Art(32, 32)
    N.rect(a, 1, 5, 30, 26, N.INK)
    N.show(a, 2, 6, 28, 20, "news")
    return a


def screen_v2():
    """second pass: a thin panel hung on the wall. Its top edge seen from above (1 px, lit), lit left edge, ink only on the
    right and below, the picture set back under a dark strip with one glint, a red tally dot, 2 px of wall shadow right and
    below in the wall's own shade"""
    a = N.Art(32, 32)
    N.rect(a, 3, 8, 31, 28, N.PALE)                          # wall shadow first (Dome 10's 3 is the wall shade)
    N.rect(a, 1, 5, 29, 26, N.GREY)                          # bezel
    N.rect(a, 1, 5, 29, 5, N.WHITE)                          # top edge, seen from above
    N.rect(a, 1, 6, 1, 26, N.PALE)                           # lit left
    N.rect(a, 29, 6, 29, 26, N.INK), N.rect(a, 1, 26, 29, 26, N.INK)
    N.rect(a, 3, 7, 27, 7, N.INK)                            # screen set back under the bezel
    N.show(a, 3, 8, 25, 16, "news")
    a.put(4, 9, N.WHITE)
    a.put(26, 25, N.RED)                                     # live
    return a


def plaque_v1(n):
    """floor plaque beside the lift, first pass: a white card with a dark frame and the floor's letters"""
    a = N.Art(16, 16)
    N.rect(a, 1, 2, 14, 13, W_WHITE)
    N.frame(a, 1, 2, 14, 13, W_INK)
    w = FLOOR_WORD[n]
    write(a, 8 - (word_w(w) + 1) // 2, 4, w, W_INK)
    return a


def plaque_v2(n):
    """second pass: a plate standing 1 px off the wall: lit top and left, grey right and below (no ink frame), letters in the
    wall's deep tone, 1 px of shadow on the wall right and below"""
    a = N.Art(16, 16)
    N.rect(a, 3, 4, 15, 15, W_SHADE)                         # shadow
    N.rect(a, 1, 2, 14, 14, W_WHITE)
    N.rect(a, 14, 3, 14, 14, W_GREY), N.rect(a, 2, 14, 14, 14, W_GREY)
    N.rect(a, 1, 2, 14, 2, W_WHITE)
    N.rect(a, 2, 3, 13, 13, W_WALL)                          # face, a step in from the lit rim
    w = FLOOR_WORD[n]
    write(a, 8 - (word_w(w) + 1) // 2, 5, w, W_INK)
    return a


def onair_v1():
    """on-air light on the wall by the studio, first pass: a red box, the letters in white"""
    a = N.Art(16, 16)
    N.rect(a, 1, 3, 14, 12, R_MID)
    N.frame(a, 1, 3, 14, 12, W_INK)
    write(a, 8 - (word_w(ONAIR) + 1) // 2, 4, ONAIR, W_WHITE)
    return a


def onair_v2():
    """second pass: a lit box seen from above: 2 px top face, red front with the letters glowing (lamp yellow, white
    core), maroon right and below (the red's own dark, no black), 1 px wall shadow"""
    a = N.Art(16, 16)
    N.rect(a, 2, 4, 15, 15, W_SHADE)
    N.rect(a, 1, 1, 14, 2, R_LIGHT)                          # top face
    N.rect(a, 1, 1, 14, 1, LAMP)
    N.rect(a, 1, 3, 14, 13, R_MID)                           # front
    N.rect(a, 1, 3, 1, 13, R_LIGHT)
    N.rect(a, 14, 2, 14, 13, R_DARK), N.rect(a, 1, 13, 14, 13, R_DARK)
    x = 8 - (word_w(ONAIR) + 1) // 2
    write(a, x, 5, ONAIR, LAMP)
    write(a, x, 5, ONAIR, LAMP)
    for j in range(7):                                       # white core down the left of each stroke
        for i in range(word_w(ONAIR)):
            if a.px[5 + j][x + i] == LAMP and a.px[5 + j][x + i - 1] != LAMP:
                a.put(x + i, 5 + j, W_WHITE)
    return a


# ------------------------------------------------------------------ building blocks
def tidy(b):
    """a clear bottom layer under a wall drawn in the top layer is just an empty slot: let the wall take it, so a picture
    hung on the wall is the second layer, not the third"""
    for k, st in b.q.items():
        if len(st) > 2 and st[0].t == CLEAR:
            b.q[k] = st[1:]


def stamp(b, art, x, y, pal, name):
    """name: what the owner sees in the counts; pieces drawn this round say so"""
    I.stamp(b, art, x, y, pal, name)


def floor(b, x0, x1, y0, y1, kind):
    f = blue if kind == "blue" else mint
    for y in range(y0, y1):
        for x in range(x0, x1):
            b.put(D, f(x, y), x, y)


def back_wall(b, x0, x1, top_kind):
    """lamp strip, two rows of wall, red skirting (rows 0-3); the floor's shaded first row under it (row 4)"""
    for x in range(x0, x1):
        b.put(D, 0x350, x, 0), b.put(D, 0x20C, x, 1), b.put(D, 0x20C, x, 2), b.put(D, 0x214, x, 3)
        if top_kind == "blue":
            b.put(D, 0x34C if x % 2 == 0 else 0x34D, x, 4)
        else:
            b.put(D, 0x343 if x % 2 == 0 else 0x342, x, 4)


def lift(b, x, n):
    """the Battle Tower's lift door (frame either side), recoloured onto the Dome's wall palette, in wall rows 2-3, door at
    x + 1; the floor plaque on the wall to its right"""
    for i, (t, f) in enumerate(((0x21E, 0x226), (0x206, 0x20E), (0x21F, 0x227))):
        I.put_rc(b, BF, t, x + i, 2)
        I.put_rc(b, BF, f, x + i, 3)
    a = plaque_v2(n) if V == 2 else plaque_v1(n)
    stamp(b, a, x + 3, 2, P7, "floor plaque (round 3)")


def partition(b, x, end, floor_at):
    """a full wall running from the back wall down to row `end`: its top seen as a strip, then its south face, four rows
    tall like the back wall (the Weather Institute's, recoloured onto the Dome's wall palette)"""
    for y in range(0, end - 3):
        I.put_rc(b, LAB, 0x26B, x, y)
    for y, m in zip(range(end - 3, end + 1), (0x270, 0x278, 0x278, 0x280)):
        I.put_rc(b, LAB, m, x, y, under=(D, floor_at(x, y)))


def wall_shadow(b, x, end, floor_at):
    """V2: a partition shades the floor along its right side and below its foot (Dome floor shades, as the mixer does)"""
    if V != 2:
        return
    mask = set()
    for y in range(4, end + 1):
        for px in range(0, 3):
            for py in range(16):
                mask.add((16 + px, (y - 4) * 16 + py))
    for px in range(0, 16 + 3):
        for py in range(0, 2):
            mask.add((px, (end + 1 - 4) * 16 + py))
    I.shade(b, x, 4, mask)


def desk_plain(b, x, y, fl):
    """a plain middle for the laptop counter: its desk top and front with no laptop (same tiles, laptop layer left off)"""
    b.put(D, 0x375, x, y, under=(D, fl(x, y)), layers=(0,))
    b.put(D, 0x37D, x, y + 1)
    for q in (0, 1):
        b.q[x, y + 1, q] = b.q[x, y + 1, q][:1]
    for q in (2, 3):
        b.q[x, y + 1, q][0] = D.quad(fl(x, y + 1), 0, q)


def laptop_desk(b, x, y, fl, middles):
    """the Dome lobby's laptop counter, ends and middles: 'L' a laptop, '-' plain"""
    b.put(D, 0x374, x, y, under=(D, fl(x, y))), b.put(D, 0x37C, x, y + 1, under=(D, fl(x, y + 1)))
    for i, m in enumerate(middles):
        if m == "L":
            b.put(D, 0x375, x + 1 + i, y, under=(D, fl(x + 1 + i, y)))
            b.put(D, 0x37D, x + 1 + i, y + 1, under=(D, fl(x + 1 + i, y + 1)))
        else:
            desk_plain(b, x + 1 + i, y, fl)
    e = x + 1 + len(middles)
    b.put(D, 0x376, e, y, under=(D, fl(e, y))), b.put(D, 0x37E, e, y + 1, under=(D, fl(e, y + 1)))


def emblem(b, x, y, half=False):
    """the station's emblem (the Dome lobby's plaque) on the wall; half=True moves it 8 px right, so it centres on a cell"""
    if not half:
        b.put(D, 0x23D, x, y), b.put(D, 0x23E, x + 1, y)
        return
    qs = [D.quad(0x23D, 0, q) for q in range(4)] + [D.quad(0x23E, 0, q) for q in range(4)]
    cols = [(qs[0], qs[2]), (qs[1], qs[3]), (qs[4], qs[6]), (qs[5], qs[7])]
    for i, (top, bot) in enumerate(cols):
        cx, side = x + (i + 1) // 2, (i + 1) % 2
        b.q[cx, y, side] = [top]
        b.q[cx, y, 2 + side] = [bot]


def green_screen(b, x):
    """the Record Corner's framed green screen, three wide, rows 1-2, its foot over the Dome's skirting on row 3"""
    for i, (t, m, f) in enumerate(zip((0x294, 0x295, 0x296), (0x29C, 0x29D, 0x29E), (0x2A4, 0x2A5, 0x2A6))):
        b.put(RC, t, x + i, 1), b.put(RC, m, x + i, 2)
        b.put(RC, f, x + i, 3, quads=(0, 1)), b.put(D, 0x214, x + i, 3, quads=(2, 3))


def video_wall(b, x, n):
    for i in range(n):
        b.put(RC, 0x297, x + i, 1), b.put(RC, 0x29F, x + i, 2)
        b.put(RC, 0x2A7, x + i, 3, quads=(0, 1)), b.put(D, 0x214, x + i, 3, quads=(2, 3))


def light(b, x, y, face):
    a = N.light_v2(face) if V == 2 else N.light_v1()
    stamp(b, a, x, y, PB2, "studio light (round 2)")


def cam(b, x, y, flip=False):
    I.cam(b, x, y, flip)


def plant(b, x, y, fl):
    I.plant(b, x, y, fl)


def bay(b, x0, w, cam_x):
    """lights either side of a set (rows 5-6, facing in) and its camera in front (rows 7-8)"""
    light(b, x0 - 1, 5, 1)
    light(b, x0 + w, 5, -1)
    cam(b, cam_x, 7)


# ------------------------------------------------------------------ the floors
CORR = 10            # first row of the walkway along the front on 2F and 3F


def f1():
    """reception: 16 x 11"""
    W, H = 16, 11
    b = Board(W, H)
    floor(b, 0, W, 4, H, "mint")
    back_wall(b, 0, W, "mint")
    lift(b, 1, 1)
    emblem(b, 7, 1)
    # the U-shaped desk: the Dome lobby's two L counters, joined at their arms
    U = lambda x, y: (D, mint(x, y))
    for dx, dy, m in ((0, 0, 0x390), (1, 0, 0x391), (0, 1, 0x398), (1, 1, 0x399), (0, 2, 0x3A0), (1, 2, 0x3A1),
                      (2, 2, 0x392), (0, 3, 0x3A8), (1, 3, 0x3A9), (2, 3, 0x39A)):
        b.put(D, m, 5 + dx, 5 + dy, under=U(5 + dx, 5 + dy))
    for dx, dy, m in ((1, 0, 0x371), (2, 0, 0x372), (1, 1, 0x379), (2, 1, 0x37A), (0, 2, 0x393), (1, 2, 0x381),
                      (2, 2, 0x382), (0, 3, 0x39B), (1, 3, 0x389), (2, 3, 0x38A)):
        b.put(D, m, 8 + dx, 5 + dy, under=U(8 + dx, 5 + dy))
    # the live programme on the wall over the seating corner
    stamp(b, screen_v2() if V == 2 else screen_v1(), 12, 1, P10, "wall screen (round 3)")
    # seating: an armchair facing the table and the sofa (the pre-battle room's set)
    b.put(D, 0x364, 11, 6, under=U(11, 6))
    for i, (t, c) in enumerate(((0x35F, 0x35D), (0x367, 0x365), (0x36F, 0x36D))):
        b.put(D, t, 12, 5 + i, under=U(12, 5 + i))
        b.put(D, c, 13, 5 + i, under=U(13, 5 + i))
    plant(b, 15, 4, mint)
    plant(b, 0, 9, mint), plant(b, 15, 9, mint)
    emblem(b, 7, 10)                                        # the Dome lobby's own exit mat: warps at (7, 10) and (8, 10)
    b.who("cable_club_receptionist", 7, 6, 0)               # receptionist, inside the desk
    b.who("rich_boy", 13, 6, 2)                             # guest waiting, on the sofa
    b.who("brendan/walking", 7, 9, 1)
    return b


def f2():
    """the studio: 29 x 12"""
    W, H = 29, 12
    b = Board(W, H)
    floor(b, 0, W, 4, CORR, "blue")
    floor(b, 0, 5, 4, CORR, "mint")
    floor(b, 0, W, CORR, H, "mint")
    back_wall(b, 0, W, "blue")
    back_wall(b, 0, 5, "mint")
    lift(b, 1, 2)
    partition(b, 5, CORR - 1, lambda x, y: mint(x, y))
    stamp(b, onair_v2() if V == 2 else onair_v1(), 5, CORR - 3, P7, "on-air light (round 3)")
    # weather: green screen x8-10, the weather map x11-12; presenter at the green screen's middle
    green_screen(b, 8)
    inside.wall_map(b, 11, 1)
    bay(b, 8, 5, 9)
    # news: video wall x16-20 over a five-wide desk, a laptop for each presenter
    video_wall(b, 16, 5)
    laptop_desk(b, 16, 5, blue, "L-L")
    bay(b, 16, 5, 18)
    # interview: the emblem centred on the set, two armchairs facing each other, a little plant between
    emblem(b, 24, 1, half=True)
    b.put(D, 0x364, 24, 5, under=(D, blue(24, 5)))
    b.put(D, 0x364, 26, 5, under=(D, blue(26, 5)), flip=True)
    b.put(D, 0x356, 25, 5, under=(D, blue(25, 5)))
    bay(b, 24, 3, 25)
    wall_shadow(b, 5, CORR - 1, None)
    for args in (("reporter_f", 9, 4, 0),                                    # weather presenter
                 ("reporter_m", 17, 4, 0), ("teachy_tv_host", 19, 4, 0),     # news presenters
                 ("singer", 24, 5, 2, True), ("gentleman", 26, 5, 2),        # chat show host and guest
                 ("cameraman", 9, 9, 1), ("cameraman", 18, 9, 1),            # camera one (weather), camera two (news)
                 ("man_2", 22, 7, 1),                                        # floor manager, between news and interview
                 ("brendan/walking", 2, 4, 0)):
        b.who(*args)
    return b


def f3():
    """gallery and newsroom: 24 x 12"""
    W, H = 24, 12
    b = Board(W, H)
    floor(b, 0, W, 4, CORR, "blue")
    floor(b, 0, 5, 4, CORR, "mint")
    floor(b, 0, W, CORR, H, "mint")
    back_wall(b, 0, W, "blue")
    back_wall(b, 0, 5, "mint")
    lift(b, 1, 3)
    # gallery x6-13: the monitor bank on the wall, the vision mixer in front, the crew behind it facing the screens
    a = N.monitors_v2() if V == 2 else N.monitors_v1()
    stamp(b, a, 8, 1, P10, "monitor bank (round 2)")
    a = N.mixer_v2() if V == 2 else N.mixer_v1()
    stamp(b, a, 8, 5, P10, "vision mixer (round 2)")
    if V == 2:
        I.shade(b, 8, 5, N.mixer_shadow())
    # newsroom x15-23: four desks in two rows under the wall screens, an aisle down the middle
    video_wall(b, 16, 3)
    video_wall(b, 20, 3)
    for x in (16, 20):
        laptop_desk(b, x, 5, blue, "L")
        laptop_desk(b, x, 8, blue, "L")
    for x in (5, 14):
        partition(b, x, CORR - 1, lambda x, y: mint(x, y) if x == 5 else blue(x, y))
    for x in (5, 14):
        wall_shadow(b, x, CORR - 1, None)
    for args in (("scientist_1", 9, 7, 1), ("woman_2", 10, 7, 1),              # director and vision mixer
                 ("devon_employee", 21, 4, 0),                                 # producer, at a desk
                 ("mg_deliveryman", 19, 8, 1),                                 # runner, in the aisle
                 ("brendan/walking", 2, 4, 0)):
        b.who(*args)
    return b


def car():
    """the lift car: the Battle Tower's, walls recoloured onto the Dome's wall palette, the studio's blue-grey floor"""
    b = Board(5, 7)
    rows = ((0x328, 0x32A, 0x32A, 0x32A, 0x32C), (0x330, 0x331, 0x331, 0x331, 0x334), (0x338, 0x339, 0x339, 0x339, 0x33C))
    for y, r in enumerate(rows):
        for x, m in enumerate(r):
            I.put_rc(b, BF, m, x, y)
    floor(b, 0, 5, 3, 7, "blue")
    for x in range(5):
        b.put(D, 0x34C if x % 2 == 0 else 0x34D, x, 3)
    b.put(D, 0x3A4, 1, 6), b.put(D, 0x3A5, 2, 6), b.put(D, 0x3A6, 3, 6)
    b.who("brendan/walking", 2, 4, 0)
    return b


def row_sheet(path, title, cells, scale, note="", cols=None):
    """floors side by side, each at its own width, labelled; all at the same scale"""
    pad = 30
    ims = [(l, i.resize((i.width * scale, i.height * scale), Image.NEAREST)) for l, i in cells]
    W = sum(i.width for _, i in ims) + pad * (len(ims) + 1)
    H = 110 + max(i.height for _, i in ims) + pad
    o = Image.new("RGB", (W, H), (245, 243, 238))
    d = ImageDraw.Draw(o)
    d.text((pad, 14), title, font=font(30), fill=(40, 40, 48))
    d.text((pad, 52), note, font=font(18), fill=(90, 90, 100))
    x = pad
    for l, i in ims:
        d.text((x, 80), l, font=font(24), fill=(40, 40, 48))
        o.paste(i, (x, 110))
        x += i.width + pad
    o.save(os.path.join(OUT, path))
    print(path, o.size)


FLOORS = (("1F  reception", f1), ("2F  studio", f2), ("3F  gallery and newsroom", f3), ("lift car", car))


def build(f):
    b = f()
    tidy(b)
    b.settle()
    return b


def secondary_tiles(boards):
    """tiles the interior's own secondary would hold (Building primary tiles used as they are don't count)"""
    sec, pals = set(), set()
    for b in boards:
        for st in b.q.values():
            for l in st:
                if l.t == CLEAR:
                    continue
                if l.src != "building":
                    sec.add(canon(l.t))
                pals.add(tuple(l.pal))
    return sec, pals


def per_map(b):
    c = b.count()
    pals = {}
    for st in b.q.values():
        for l in st:
            if l.t != CLEAR:
                pals.setdefault(tuple(l.pal), set()).add(l.src)
    clash = sum(1 for st in b.q.values() if len(st) > 2)
    return c, pals, clash


# ------------------------------------------------------------------ counts and sheets
def pal_names():
    names = {}
    for n in range(6):
        names.setdefault(tuple(D.p.pal(n)), "Building primary %d" % n)
    for src in (D, RC, Source("building", "pokemon_center", "Pokemon Center"), BF, LAB):
        for n in range(6, 13):
            names.setdefault(tuple(src.p.pal(n)), "%s %d" % (src.name, n))
    return names


PALN = pal_names()
OBJECTS = {"1F  reception": 2, "2F  studio": 8, "3F  gallery and newsroom": 4, "lift car": 0}


def report(boards):
    """per map: size, tiles, palettes, clashes; then the interior's own secondary across all of them"""
    rows, sec, secpal, by = [], set(), set(), {}
    for (name, _), b in zip(FLOORS, boards):
        c, pals, clash = per_map(b)
        names = sorted(PALN.get(k, "?") for k in pals)
        rows.append((name, "%d x %d" % (b.w, b.h), c["tiles"], names, c["clashes"], OBJECTS[name]))
        for st in b.q.values():
            for l in st:
                if l.t == CLEAR:
                    continue
                if l.src != "building":
                    k = canon(l.t)
                    if k not in sec:
                        sec.add(k)
                        by[l.how, l.src] = by.get((l.how, l.src), 0) + 1
                    secpal.add(PALN.get(tuple(l.pal), "?"))
                elif PALN.get(tuple(l.pal), "?").startswith("Building"):
                    secpal.add(PALN.get(tuple(l.pal), "?"))
    return rows, sec, sorted(secpal), by


def in_context(art, pal, x, y, who=None, w=5, extra=None):
    b = Board(w, 6)
    floor(b, 0, w, 4, 6, "mint")
    back_wall(b, 0, w, "mint")
    if extra:
        extra(b)
    if art is not None:
        stamp(b, art, x, y, pal, "round 3")
    if who:
        b.who(who, w - 1, 5, 0)
    tidy(b)
    b.settle()
    return b.render()


def lift_strip(recolour, n):
    def f(b):
        for i, (t, fr) in enumerate(((0x21E, 0x226), (0x206, 0x20E), (0x21F, 0x227))):
            if recolour:
                I.put_rc(b, BF, t, 1 + i, 2), I.put_rc(b, BF, fr, 1 + i, 3)
            else:
                b.put(BF, t, 1 + i, 2), b.put(BF, fr, 1 + i, 3)
    return f


def new_sheet():
    global V
    rows = []
    rows.append(("lift door: the Battle Tower's own colours / recoloured onto the Dome wall (its perspective is vanilla's)",
                 [in_context(None, P7, 0, 0, "brendan/walking", 5, lift_strip(False, 1)),
                  in_context(None, P7, 0, 0, "brendan/walking", 5, lift_strip(True, 1))]))
    rows.append(("wall screen (1F): the live programme, 2 x 2 cells, Battle Dome palette 10",
                 [in_context(screen_v1(), P10, 1, 1, "rich_boy", 4), in_context(screen_v2(), P10, 1, 1, "rich_boy", 4)]))
    for n in (1, 2, 3):
        rows.append(("floor plaque %dF beside the lift: 1 cell, Dome palette 7, invented letters" % n,
                     [in_context(plaque_v1(n), P7, 4, 2, None, 6, lift_strip(True, n)),
                      in_context(plaque_v2(n), P7, 4, 2, None, 6, lift_strip(True, n))]))

    def post(b):
        partition(b, 1, 3, lambda x, y: mint(x, y))
    rows.append(("on-air light (2F) on the end of the wall by the studio: 1 cell, Dome palette 7",
                 [in_context(onair_v1(), P7, 1, 1, "cameraman", 4, post), in_context(onair_v2(), P7, 1, 1, "cameraman", 4, post)]))
    im = depth.sheet("Round 3: new and changed pieces",
                     "V2 = perspective, colour and shading pass. Dome palettes 7 and 10 only; "
                     "lit top and left, no black, flat, 1-2 px wall shadow.", rows, 4, ("V1", "V2"))
    im.save(os.path.join(OUT, "08_new_pieces_v1_v2.png"))
    print("08_new_pieces_v1_v2.png", im.size)


def checks_sheet(rows, sec, secpal, by, sec1):
    W = 2100
    lines = [("Round 3 counts. 8 x 8 tiles, flips merged. A clash is a quarter needing a third layer or a colour outside",
              24, (40, 40, 48)), ("its palette; every layer is one 8 x 8 tile in one palette by construction.", 24, (40, 40, 48)),
             ("", 10, None)]
    head = "%-28s %-9s %-7s %-8s %-9s %s" % ("map", "size", "tiles", "clashes", "people", "palettes")
    lines.append((head, 18, (40, 40, 48)))
    for name, size, tiles, names, clashes, objs in rows:
        lines.append(("%-28s %-9s %-7d %-8d %-9s %s" % (name, size, tiles, clashes, "%d + 2" % objs if objs else "-",
                                                         ", ".join(names)), 18, (60, 60, 70)))
    lines.append(("", 10, None))
    lines.append(("Interior's own secondary tileset, all four maps together: %d tiles of 512 (V1: %d), %d palettes of 7:"
                  % (len(sec), sec1, len([p for p in secpal if not p.startswith("Building")])), 20, (40, 40, 48)))
    lines.append(("   " + ", ".join(p for p in secpal if not p.startswith("Building")) +
                  "  (Battle Frontier and Weather Institute pieces recoloured onto Dome 7: no palette of their own)",
                  18, (60, 60, 70)))
    lines.append(("Building primary palettes used as they are: " +
                  ", ".join(p for p in secpal if p.startswith("Building")) +
                  "  (the camera and lights are secondary tiles drawn in primary palette 2;",
                  18, (60, 60, 70)))
    lines.append(("   primary tiles used as they are are not counted)", 18, (60, 60, 70)))
    lines.append(("", 10, None))
    lines.append(("Where the secondary's tiles come from:", 20, (40, 40, 48)))
    for (how, src), n in sorted(by.items(), key=lambda kv: -kv[1]):
        lines.append(("   %4d  %-10s %s" % (n, how, src), 18, (60, 60, 70)))
    lines.append(("", 10, None))
    lines.append(("People: a map holds 16 objects with the player and a follower; the most on any floor is 8 + 2 (2F).",
                  18, (60, 60, 70)))
    H = 30 + sum(sz + 12 for _, sz, _ in lines)
    o = Image.new("RGB", (W, H), (245, 243, 238))
    d = ImageDraw.Draw(o)
    y = 20
    for t, sz, col in lines:
        if t:
            d.text((24, y), t, font=mono(sz), fill=col)
        y += sz + 12
    o.save(os.path.join(OUT, "08_checks.png"))
    print("08_checks.png", o.size)


def mono(n):
    for f in ("/System/Library/Fonts/Menlo.ttc", "/System/Library/Fonts/Monaco.ttf"):
        if os.path.exists(f):
            return ImageFont.truetype(f, n)
    return font(n)


if __name__ == "__main__":
    for V in (1, 2):
        boards = []
        cells = []
        for name, f in FLOORS:
            b = build(f)
            boards.append(b)
            c, pals, clash = per_map(b)
            print("V%d %-26s %2d x %2d  tiles %3d  palettes %d  clashes %d" % (V, name, b.w, b.h, c["tiles"], len(pals),
                                                                           c["clashes"]))
            cells.append(("%s  (%d x %d)" % (name, b.w, b.h), b.render()))
        rows, sec, secpal, by = report(boards)
        print("V%d secondary tiles across all floors: %d of 512, palettes %s" % (V, len(sec), secpal))
        if V == 1:
            sec1 = len(sec)
        row_sheet("08_floors_v%d.png" % V, "TV studio inside, round 3 (%s)" % ("V1: new pieces, first pass" if V == 1 else
                                                                          "V2: after the perspective, colour and shading pass"),
              cells, 3, "Three floors and the lift car, each its own map. The lift door is at x1-3 on every floor.", cols=2)
    for r in rows:
        print(r)
    for k, v in sorted(by.items(), key=lambda kv: -kv[1]):
        print(v, k)
    checks_sheet(rows, sec, secpal, by, sec1)
    new_sheet()
