"""Story interiors (part C): Matt's ship, deck and inside; the Juran casino; Marlin Co.'s units in the Industrial
Park; the punks' den on Five Island; and Resort Gorgeous. Each drawn from its finished map.

The rooms share fork A's camera (CAM_H 2.4, horizon 16, back wall WZ 13.5): it stands at the challenger's end of the
room, looking north at the back wall, and both pads sit on open floor. Props against the back wall and down the left side give the
depth; nothing tall stands between the pads and the wall.

  in_ship_deck        the cargo deck, planks and rail, the sea beyond, containers, crane and bridge tower (MattShip_Deck)
  in_ship             inside the ship: the steel passage and engine-room look of the Passage, Engine Room, Pump Room
                      and Hold (MattShip_*: grey panels, portholes, lifebuoy, pipes, gratings, copper engine housing)
  in_casino           the casino floor: red carpet, gold-trimmed rug, slot machines, suit plaques, velvet ropes (JuranCasino*)
  in_units            a Marlin Co. unit: corrugated wall with its orange stripe, roller door, crates, blue drums
  in_punk_den         the punks' den: cream walls with graffiti, tiled floor, boxes, the red sofa (FiveIsland_RocketWarehouse)
  in_resort_gorgeous  the resort's cellar: blue-grey tiles, stone wall, crates on shelves (FiveIsland_ResortGorgeous_*)

The deck is outdoors and has a night; the rest are indoors and have none. Writing is in the invented script
(dev_scripts/gateways/sign_font.txt).
"""
import math
import os

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
from scenes_tosa_more import clearance
from scenes_tosa_towns import autofit

# Fork A's camera, shared by every story interior (scenes_interiors_a/b/c): a little above a person's head, the back
# wall about 13.5 squares off, so props read at their map size.
S = 1.6                                                           # one map square in world units
WZ = 13.5                                                         # the back wall
HZ = 16
CAM_H = 2.4
F = 150.0
WALL_H = 3.6                                                      # the back wall's height: its top just shows
FONT_PATH = os.path.join(B.ROOT, "dev_scripts", "gateways", "sign_font.txt")


def ground_at(c, X, Y):
    d = c.ray(X, Y)
    t = (0 - c.pos[1]) / d[1]
    return c.pos[0] + d[0] * t, c.pos[2] + d[2] * t


# ------------------------------------------------------------------ the invented script
_FONT = None


def font():
    global _FONT
    if _FONT is None:
        _FONT, cur = {}, None
        for line in open(FONT_PATH):
            line = line.rstrip("\n")
            if line.startswith("//") or not line:
                continue
            if line.startswith(":"):
                cur = line[1:]
                _FONT[cur] = []
            elif cur is not None:
                _FONT[cur].append(line)
    return _FONT


def write(a, x, y, text, col, gap=1):
    """Screen-space letters on a wall that faces the camera (canvas x, y = top left). Returns the width."""
    f = font()
    cx = x
    for ch in text:
        if ch == " ":
            cx += 3
            continue
        g = f.get(ch) or f["a"]
        for j, row in enumerate(g):
            for i, k in enumerate(row):
                if k == "#":
                    a.set(cx + i, y + j, col)
        cx += len(g[0]) + gap
    return cx - x


def text_w(text, gap=1):
    f = font()
    return sum(3 if ch == " " else len((f.get(ch) or f["a"])[0]) + gap for ch in text) - gap


def setup(pal, cam_h=CAM_H, hz=HZ):
    a = BArt(pal)
    c = B.cam(a, cam_h, hz, F)
    a.cam = c
    return a, c


def fin(a, c, ramp, side, key, floor_names, must=()):
    B.draw_pads(a, c, ramp)
    B.pad_rims(a, side, side)
    a.floor_names = set(floor_names)
    print("  floor above pads:", clearance(a))
    autofit(a, key, must=must)
    return a


def ring(c, x, y, z, r0, r1, paint):
    """A flat ring (or disc, r0 = 0) on a wall facing the camera, painted by angle and radius."""
    def p(s_, t, px):
        dx, dy = s_ - r1, t - r1
        r = math.hypot(dx, dy)
        if r0 <= r <= r1:
            return paint(math.atan2(dy, dx), r, px)
        return None
    c.quad((x - r1, y - r1, z), (2 * r1, 0, 0), (0, 2 * r1, 0), p, bias=-.02)


def crate(c, x0, z0, w, d, h, y0=0.0, cols=("cr0", "cr1", "cr2", "cr3"), label=None):
    """A wooden crate: slatted front, darker side, lit top; label = colour of a small sticker on the front."""
    k0, k1, k2, k3 = cols

    def front(s_, t, px):
        e = min(s_, w - s_, t, h - t)
        if e < max(.07, px):
            return k0
        if label and abs(s_ - w / 2) < .26 and abs(t - h * .45) < .2:
            return label
        return k1 if (t / h * 3) % 1 < .16 else k2

    def side(s_, t, px):
        return k0 if (t / h * 3) % 1 < .16 or min(s_, d - s_) < max(.07, px) else k1

    def top(s_, t, px):
        return k1 if min(s_, w - s_, t, d - t) < max(.07, px) else k3
    c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, None, side, top)


# ------------------------------------------------------------------ Matt's ship: the deck
def ship_deck():
    """The cargo deck, looking across it to the rail: pink-brown planks running across, the navy rail with its grey
    top, the sea and sky beyond; a stack of containers and the yellow lattice crane on the left, the white bridge tower
    with its portholes and the blue funnel on the right. Map: MattShip_Deck."""
    a, c = setup(dict(sky="84b4ec", sk2="b4d4f4", cl="eef2f8",
                      se0="425ac4", se1="526ad5", se2="6a83d5", se3="94b0e6",
                      pk0="845a5a", pk1="9c7373", pk2="bd948c", pk3="deb5a5",
                      rl0="424a6b", rl1="63637b", rl2="a5a5a5", rl3="d5d5d5",
                      cb0="394a94", cb1="526bb5", cg0="317b5a", cg1="429c73", cg2="6bbd8c",
                      cr0="b44a39", cr1="ef7b52", cy0="b48429", cy1="dea531", cy2="f7ce5a",
                      tw0="9c9ca4", tw1="d6d6d6", tw2="f4f4f4", win="94b4de", fu0="294a94", fu1="5a84c4", fu2="1c2c5a"))
    for y in range(H):
        for x in range(W):
            a.set(x, y, "sky" if y < 7 else "sk2")
    for cx_, cy_, r in ((40, 6, 5), (60, 4, 3), (196, 7, 5), (222, 5, 4), (250, 8, 3)):
        for y in range(cy_ - r, cy_ + 2):
            for x in range(cx_ - 3 * r, cx_ + 3 * r):
                if ((x - cx_) / (3 * r)) ** 2 + ((y - cy_) / r) ** 2 < 1 and 0 <= x < W and 0 <= y < H:
                    a.set(x, y, "cl" if y < cy_ else "sk2")

    def sea(x, z, px):
        u = noise(x / 3.0, z / 1.2, 7)
        if px > .6:
            return "se3" if (int(x * 2) + int(z)) % 9 == 0 else "se2"
        if u > .72 and (int(x * 3) % 3):
            return "se3"
        return "se2" if u > .45 else "se1" if u > .2 else "se0"
    c.ground(-2.2, sea, 900)
    # the deck: planks running across, a seam every quarter square, the butt joints staggered
    def deck(x, z, px):
        if z > WZ:
            return None
        row = math.floor(z / .4)
        u = (x + 100 + (row % 4) * 1.3) % 5.2
        if (z % .4) < max(.06, px * .9):
            return "pk1"
        if u < max(.05, px * .8) and px < .08:
            return "pk1"
        return "pk2" if (row % 7) == 3 and u < 2.6 else "pk3"
    c.ground(0, deck, WZ + .01)
    # the deck's edge: a lip, then the rail (posts every square, two bars, a grey top)
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, .25, 0), lambda s_, t, px: "rl1" if t > .15 else "rl0")

    def rail(s_, t, px):
        u = (s_ + 100) % S
        if t > 1.15:
            return "rl3" if t > 1.24 else "rl2"
        if u < max(.12, px * 1.2):
            return "rl0" if u > .06 else "rl1"
        if abs(t - .4) < max(.05, px * .6) or abs(t - .8) < max(.05, px * .6):
            return "rl1"
        return None
    c.quad((-60.0, .25, WZ - .02), (120.0, 0, 0), (0, 1.3, 0), rail)

    # the containers on the left: two stacks of two, ribbed fronts, end doors with bars
    def container(x0, z0, w, h, d, y0, cols):
        k0, k1, k2 = cols

        def front(s_, t, px):
            if min(s_, w - s_, t, h - t) < max(.08, px):
                return k0
            return k0 if (s_ % .45) < max(.08, px * .9) else k1

        def side(s_, t, px):
            if min(s_, d - s_, t, h - t) < max(.08, px):
                return k0
            if abs(s_ - d / 2) < max(.05, px * .6):
                return k0
            return k1 if (s_ % .45) > .1 else k0
        c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, None, side,
              lambda s_, t, px: k0 if min(s_, w - s_, t, d - t) < max(.08, px) else k2)
    container(-13.0, 9.6, 7.5, 2.4, 2.6, 0, ("cb0", "cb1", "cb1"))
    container(-13.0, 9.6, 7.5, 2.4, 2.6, 2.4, ("cg0", "cg1", "cg2"))
    container(-14.0, 6.6, 7.5, 2.4, 2.6, 0, ("cr0", "cr1", "cr1"))
    container(-14.0, 6.6, 7.5, 2.4, 2.6, 2.4, ("cy0", "cy1", "cy2"))
    # the crane: a yellow lattice tower beside the stacks, its cab on top
    cx0, cz0, cw = -4.2, 11.6, 1.2

    def lattice(s_, t, px):
        if s_ < max(.12, px) or cw - s_ < max(.12, px):
            return "cy0"
        u = t % cw
        if abs(u - s_) < max(.07, px * .8) or abs(u - (cw - s_)) < max(.07, px * .8) or u < max(.07, px * .8):
            return "cy1"
        return None
    c.box(cx0, 0, cz0, cx0 + cw, 8.5, cz0 + cw, lattice, None, lattice, None)
    c.box(cx0 - .4, 8.5, cz0 - .4, cx0 + cw + .4, 9.6, cz0 + cw + .4,
          lambda s_, t, px: "sk2" if .3 < t < .8 and .3 < s_ < cw + .4 else "tw1", None,
          lambda *_: "tw0", lambda *_: "tw2")
    # the bridge tower on the right, standing on the deck: its white side runs back to the rail, rows of portholes,
    # a dark band at the foot; we see the side that faces the deck
    tx0, tx1, tz0, tz1, th = 8.6, 16.0, 6.0, 13.3, 9.0

    def tower(s_, t, px, d=tz1 - tz0):
        if t < .3:
            return "rl0" if t < .12 else "rl1"
        if s_ < max(.1, px):
            return "tw1"
        for row in (1.35, 2.55, 3.75):
            for k in range(1, 8):
                dd = math.hypot(s_ - k * d / 8, t - row)
                if dd < .3:
                    return "win" if dd < .2 else "rl1"
        return "tw2"
    c.box(tx0, 0, tz0, tx1, th, tz1, None, tower, None, None)
    c.quad((tx0 - .02, 0, tz1), (tx1 - tx0 + 8, 0, 0), (0, th, 0), lambda *_: "tw1")
    a.glow |= {"win"}
    a.night["win"] = "f0d890"
    return fin(a, c, ("pk0", "pk1", "pk2", "pk3", "tw2"), "pk0", "in_ship_deck",
               ("pk0", "pk1", "pk2", "pk3"), must=("rl0",))


# ------------------------------------------------------------------ Matt's ship: inside
def ship_inside():
    """Inside the ship, as the Passage, Engine Room, Pump Room and Hold are: grey steel wall panels with portholes and
    a red-and-white lifebuoy, navy pipes along the top with a red valve wheel, steel floor plates with their rivets, a
    navy grating and hazard stripes along the wall's foot; a copper engine housing on its plinth on the left.
    Maps: MattShip_*."""
    a, c = setup(dict(wd="414a6a", wm="63637b", wl="83838b", w2="a5a5a5", w3="bdbdbd", wt="d5d5d5", wh="f4f4f4",
                      gl="9cadd6", g2="c6cee7", p0="414a6a", p1="636b84", p2="8494bd",
                      lr="d0483a", lw="ece8e0",
                      f0="6b6b73", f1="8c8c94", f2="a5a5ad", f3="bdbdc5", fr="d5d5dd",
                      cu0="835a5a", cu1="9c7373", cu2="bd948b", cu3="deb4a4", cu4="f0d4c4",
                      yw="e8c040", yk="5a5a62"))
    wall_h = WALL_H

    def wall(s_, t, px):
        x = s_ - 60.0
        u = (x + 100 * S) % (2 * S)
        if t > wall_h - .3:
            return "wt" if t > wall_h - .12 else "w2"
        if t < .35:
            return "wd" if t < .1 else "wm"
        if u < max(.1, px):
            return "wm"
        if u < max(.18, px * 1.6):
            return "w3"
        if (abs(t - .9) < max(.05, px * .6) or abs(t - 2.75) < max(.05, px * .6)) and px < .12:
            return "wm"
        return "wl"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), lambda s_, t, px: "w2" if (t % 3.2) > .12 else "wm")
    # portholes: a pale ring, lit top-left, with blue glass
    for k in range(-5, 5):
        x = k * 3.2 + .8
        if abs(x - 5.0) < 1.5 or abs(x + 1.6) < 1.5:
            continue

        def port(ang, r, px):
            if r > .48:
                return "wd" if r > .55 else ("wh" if math.sin(ang) > .2 and math.cos(ang) < .3 else "w3")
            if r > .36:
                return "wt"
            return "g2" if (-.6 < ang - 1.9 < .6 and r > .12) else "gl"
        ring(c, x, 1.95, WZ - .03, 0, .55, port)
    # the lifebuoy, on a little board, right of the enemy
    c.box(4.2, 1.2, WZ - .15, 5.8, 2.7, WZ - .03,
          lambda s_, t, px: "w3" if min(s_, 1.6 - s_, t, 1.5 - t) > .1 else "wm", None, None, None)
    ring(c, 5.0, 1.95, WZ - .2, .28, .65,
         lambda ang, r, px: ("wd" if r > .64 or r < .35 else
                             "lr" if (int((ang + math.pi) / (math.pi / 2) + .5) % 2) else "lw"))
    # the pipes along the top of the wall, their brackets, and a red valve wheel
    for y_, r_ in ((3.22, .14), (2.92, .11)):
        c.tube((-30.0, y_, WZ - .35), (30.0, y_, WZ - .35), r_, r_, ("p0", "p1", "p2"))
    for x_ in (-6.4, 3.2, 9.6):
        c.box(x_ - .1, 2.7, WZ - .5, x_ + .1, 3.5, WZ - .2, lambda *_: "wd", None, None, None)
    ring(c, 2.4, 3.1, WZ - .6, .16, .42, lambda ang, r, px: "lr" if r > .28 or abs(math.sin(2 * ang)) < .25 else None)

    # the floor: steel plates two squares wide, seams and rivets; a navy grating along the wall's foot; hazard stripes
    def floor(x, z, px):
        if z > WZ:
            return None
        if z > WZ - 1.0:
            return "p0" if (x * 3) % 1 < .45 else "p1"
        if z > WZ - 1.3:
            return "yw" if ((x - z) % .8) < .4 else "yk"
        u, v = (x + 100) % (2 * S), z % (2 * S)
        if (u < max(.06, px) or v < max(.06, px)) and px < .12:
            return "f0"
        if px < .05 and min(math.hypot(u - .3, v - .3), math.hypot(u - 2 * S + .3, v - .3)) < .07:
            return "fr"
        return "f2" if (int((x + 100) / (2 * S)) + int(z / (2 * S))) % 2 else "f1"
    c.ground(0, floor, WZ + .01)
    # a watertight hatch in the wall, left of centre: rounded corners, a lit frame, a wheel
    hx, hw, hh = -2.6, 2.0, 2.6

    def hatch(s_, t, px):
        cx_, cy_ = min(max(s_, .5), hw - .5), min(max(t, .5), hh - .5)
        d = math.hypot(s_ - cx_, t - cy_)
        if d > .5:
            return None
        if d > .36:
            return "wt" if (s_ < hw / 2 and t > hh / 2) else "wm"
        if math.hypot(s_ - hw / 2, t - hh * .55) < .32 and math.hypot(s_ - hw / 2, t - hh * .55) > .22:
            return "lr"
        return "w3" if s_ < hw * .3 else "w2"
    c.quad((hx, .05, WZ - .04), (hw, 0, 0), (0, hh, 0), hatch, bias=-.03)
    # a stack of white supply boxes against the wall, right of the lifebuoy
    for x0, y0 in ((6.6, 0), (8.1, 0), (7.3, 1.0)):
        c.box(x0, y0, WZ - 1.5, x0 + 1.4, y0 + 1.0, WZ - .1,
              lambda s_, t, px: "gl" if abs(s_ - .7) < .3 and abs(t - .5) < .22 else
              ("w3" if min(s_, 1.4 - s_, t, 1.0 - t) < max(.06, px) else "wh"), None,
              lambda *_: "w3", lambda *_: "wt")
    # the copper engine housing on the left, on a pale plinth: a squat drum ringed with bands, a domed top
    ex, ez = -6.2, 10.4
    c.box(ex - 2.2, 0, ez - 2.2, ex + 2.2, .35, ez + 2.2, lambda s_, t, px: "f3" if t > .1 else "f1", None,
          lambda *_: "f1", lambda s_, t, px: "fr" if min(s_, 4.4 - s_, t, 4.4 - t) < .18 else "f3")

    def drum(s_, y, px):
        if (y - .35) % .55 < max(.08, px):
            return "cu0" if s_ > -.3 else "cu1"
        return "cu4" if s_ < -.6 else "cu3" if s_ < -.15 else "cu2" if s_ < .45 else "cu1"
    c.cyl(ex, ez, 1.8, .35, 2.0, drum)
    for i in range(6):                                            # the dome, in steps
        r = 1.8 * math.cos((i + 1) / 7 * math.pi / 2) ** .7
        y0 = 2.0 + i * .18
        c.cyl(ex, ez, r, y0, y0 + .19, lambda s_, y, px: "cu4" if s_ < -.3 else "cu3" if s_ < .35 else "cu2",
              "cu3" if i == 5 else None)
    c.cyl(ex, ez, .3, 3.0, 3.5, lambda s_, y, px: "w3" if s_ < 0 else "wm", "wt")
    return fin(a, c, ("f0", "f1", "f2", "f3", "fr"), "f0", "in_ship",
               ("f0", "f1", "f2", "f3", "fr", "p0", "p1", "yw", "yk"), must=("wd",))


# ------------------------------------------------------------------ the Juran casino
def casino():
    """The casino floor: deep red carpet with a fine diamond weave; the purple wall with its gold-edged sign in the
    invented script between the card-suit plaques; a row of slot machines along the wall; a gold-framed rug studded
    with diamonds under the enemy; gold posts and red velvet ropes on the left. Maps: JuranCasino, _Machines, _Stores,
    _CountingRoom, _Office."""
    a, c = setup(dict(c0="5a1831", c1="832039", c2="8b2041", c3="a4394a", c4="b4314a",
                      pu0="312952", pu1="393162", pu2="524a8b", pu3="7a70b0",
                      g0="9c5a39", g1="ac7320", g2="e6b439", g3="ffee8b",
                      sm0="7b7b8b", sm1="9c948b", sm2="decdee", sm3="ffffff", sr="d04a6a", sb="5a84c4"))
    wall_h = WALL_H

    def wall(s_, t, px):
        x = s_ - 60.0
        if t > wall_h - .35:
            return "g2" if t < wall_h - .25 else "pu1"
        if t < .3:
            return "g1" if t > .22 else "pu0"
        u = (x + 100) % 3.2
        if 1.8 < t < 3.2 and (u < .08 or abs(u - 1.6) < .05) and px < .1:
            return "pu0"
        return "pu2" if t > 1.65 else "pu1"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), lambda s_, t, px: "pu0" if (t % 3.2) < .1 else "pu1")
    # the sign: a gold-edged dark panel with the casino's name, and the suit plaques either side
    sx0, sx1, sy0, sy1 = -2.8, 2.8, 2.0, 3.1
    c.quad((sx0, sy0, WZ - .05), (sx1 - sx0, 0, 0), (0, sy1 - sy0, 0),
           lambda s_, t, px: "g2" if min(s_, sx1 - sx0 - s_, t, sy1 - sy0 - t) < max(.1, px) else
           ("g1" if min(s_, sx1 - sx0 - s_, t, sy1 - sy0 - t) < .16 else "pu0"))
    X0, Y0, _ = c.to((sx0, sy1, WZ))
    X1, Y1, _ = c.to((sx1, sy0, WZ))
    txt = "kRsn dL"
    write(a, int((X0 + X1) / 2 - text_w(txt) / 2), int((Y0 + Y1) / 2 - 3), txt, "g3")

    def plaque(x, sym):
        def p(s_, t, px):
            dx, dy = s_ - .45, t - .45
            if max(abs(dx), abs(dy)) > .38:
                return "g2" if max(abs(dx), abs(dy)) > .42 else "pu0"
            if sym == "h":
                on = (dy < .05 and dy > -.28 + abs(dx) * 1.1) or \
                     (dy >= .05 and min(math.hypot(dx - .11, dy - .08), math.hypot(dx + .11, dy - .08)) < .13)
                return "sr" if on else "pu0"
            if sym == "d":
                return "sr" if abs(dx) + abs(dy) * .8 < .26 else "pu0"
            if sym == "s":
                on = (dy > -.05 and dy < .28 - abs(dx) * 1.1) or \
                     (dy <= -.05 and min(math.hypot(dx - .11, dy + .06), math.hypot(dx + .11, dy + .06)) < .13) or \
                     (abs(dx) < .04 and -.3 < dy < -.1)
                return "sm3" if on else "pu0"
            on = min(math.hypot(dx, dy - .12), math.hypot(dx - .13, dy - .05), math.hypot(dx + .13, dy - .05)) < .1 or \
                (abs(dx) < .04 and -.3 < dy < 0)
            return "sm3" if on else "pu0"
        c.quad((x - .45, 2.15, WZ - .05), (.9, 0, 0), (0, .9, 0), p)
    for x, sym in ((-4.45, "s"), (-3.4, "h"), (3.4, "d"), (4.45, "c")):
        plaque(x, sym)

    # slot machines along the wall: grey cabinets with a lit screen of three reels and a gold top
    def slot(x0):
        w, h, d, z0 = 1.4, 2.7, 1.0, WZ - 1.1

        def front(s_, t, px):
            if min(s_, w - s_) < max(.08, px):
                return "sm0"
            if t > h - .3:
                return "g2" if t > h - .15 else "g1"
            if 1.35 < t < 1.9 and .14 < s_ < w - .14:
                k = int((s_ - .14) / ((w - .28) / 3))
                if ((s_ - .14) % ((w - .28) / 3)) < max(.05, px * .7):
                    return "sm0"
                return ("sr", "g3", "sb")[min(2, k)] if abs(t - 1.62) < .12 else "sm3"
            if .9 < t < 1.1:
                return "sr" if s_ < w / 2 else "sb"
            if t < .25:
                return "sm0"
            return "sm2" if s_ < w * .55 else "sm1"
        c.box(x0, 0, z0, x0 + w, h, z0 + d, front, lambda *_: "sm2", lambda *_: "sm1", lambda *_: "g2")
    for k in range(5):
        slot(-12.8 + k * 1.55)
    for k in range(5):
        slot(5.4 + k * 1.55)
    # the carpet: a fine weave of diamonds; a gold-framed rug with diamond studs under the enemy
    ex, ez = ground_at(c, sx(176), 63)
    rx0, rx1, rz0, rz1 = ex - 4.4, ex + 7.8, ez - 3.4, ez + 2.4

    def carpet(x, z, px):
        if z > WZ:
            return None
        if rx0 < x < rx1 and rz0 < z < rz1:
            e = min(x - rx0, rx1 - x, z - rz0, rz1 - z)
            if e < max(.12, px * 1.2):
                return "g2"
            if e < .3:
                return "c3"
            u, v = (x - rx0) % 1.6 - .8, (z - rz0) % 1.6 - .8
            if px < .08 and abs(u) + abs(v) * 1.1 < .22:
                return "g2" if u + v < 0 else "g1"
            return "c1"
        u, v = (x * 1.25) % 1, (z * 1.25) % 1
        if px < .07 and abs(u - .5) + abs(v - .5) < .16:
            return "c3"
        return "c2"
    c.ground(0, carpet, WZ + .01)
    # gold posts and velvet ropes on the left, in a line towards us
    posts = [(-4.7, 6.0), (-4.5, 8.4), (-4.3, 10.8)]
    for x_, z_ in posts:
        c.cyl(x_, z_, .32, 0, .12, lambda *_: "g1", "g2")
        c.cyl(x_, z_, .1, .12, 1.25, lambda s_, y, px: "g3" if s_ < -.2 else "g2" if s_ < .4 else "g1")
        c.sphere((x_, 1.32, z_), .16, ("g1", "g2", "g3"))
    for (x0, z0), (x1, z1) in zip(posts, posts[1:]):
        pts = [(x0 + (x1 - x0) * t, 1.1 - .45 * math.sin(t * math.pi), z0 + (z1 - z0) * t)
               for t in (i / 12 for i in range(13))]
        for p, q in zip(pts, pts[1:]):
            c.tube(p, q, .07, .07, ("c0", "c4", "c3"))
    return fin(a, c, ("c0", "c1", "c3", "c4", "g2"), "c0", "in_casino", ("c0", "c1", "c2", "c3", "g1", "g2"),
               must=("pu0",))


# ------------------------------------------------------------------ the Industrial Park units
def units():
    """A Marlin Co. unit: the grey corrugated wall with its orange stripe low down, a dark roller door, two air
    conditioners on the wall; the speckled blue-grey concrete floor with yellow-and-black hazard stripes; rows of crates
    on the left with green stickers, and blue drums against the wall on the right. Maps: IndustrialPark_Unit1 to 4."""
    a, c = setup(dict(f0="52526b", f1="636b84", f2="7b849c", f3="9494ad",
                      w0="414a6a", w1="9494ad", w2="bdbdce", w3="dedee7", st="ef8439", st2="b55a52",
                      rd0="31314a", rd1="42425a", rd2="62627b",
                      cr0="6b4239", cr1="a56b42", cr2="d6a56b", cr3="e8c08a", gs="4aa86a",
                      dr0="2c5a94", dr1="4a84c4", dr2="7ab4e6", dr3="b4dcf6",
                      yw="ffd65a", yk="42425a", ac="f7f7f7"))
    wall_h = WALL_H

    def wall(s_, t, px):
        x = s_ - 60.0
        if t > wall_h - .3:
            return "w0" if t > wall_h - .1 else "w1"
        if t < .25:
            return "w0"
        if .55 < t < .8:
            return "st" if t > .6 else "st2"
        u = (x * 2.2) % 1
        if px < .1:
            return "w1" if u < .2 else "w3" if u < .35 else "w2"
        return "w2"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), lambda s_, t, px: "w0" if (t % 3.2) < .15 else "w1")
    # the roller door, left of centre, with its frame and slats
    dx0, dw, dh = -3.0, 4.8, 2.7
    c.quad((dx0 - .25, 0, WZ - .04), (dw + .5, 0, 0), (0, dh + .3, 0),
           lambda s_, t, px: "w0" if t > dh + .15 else "rd2")
    c.quad((dx0, 0, WZ - .06), (dw, 0, 0), (0, dh, 0),
           lambda s_, t, px: "rd0" if (t % .3) < max(.05, px * .7) else "rd1" if t > .1 else "rd0")
    # two air conditioners on the wall: white boxes with a dark grille
    for x_ in (5.2, 8.4):
        c.box(x_, 2.6, WZ - .55, x_ + 1.7, 3.25, WZ - .02,
              lambda s_, t, px: "w1" if (s_ % .2) < .06 and .1 < t < .55 and s_ < 1.1 else "ac", None,
              lambda *_: "w2", lambda *_: "ac")

    # the floor: speckled concrete, hazard stripes along the wall's foot in front of the door
    def floor(x, z, px):
        if z > WZ:
            return None
        if dx0 - .5 < x < dx0 + dw + .5 and WZ - 1.6 < z < WZ - .3:
            return "yw" if ((x + z) % 1.0) < .5 else "yk"
        sp = _h(int(x * 9), int(z * 9), 3) % 23
        if px < .06 and sp == 0:
            return "f3"
        if px < .06 and sp == 1:
            return "f1"
        return "f2"
    c.ground(0, floor, WZ + .01)
    # crates on the left: two rows, two high, some with green stickers
    for row, z0 in enumerate((10.6, 7.6)):
        for k in range(3):
            x0 = -9.8 + k * 1.7 + row * 1.0
            crate(c, x0, z0, 1.6, 1.6, 1.3, 0, label="gs" if (k + row) % 2 == 0 else None)
            if k < 2:
                crate(c, x0 + .1, z0 + .1, 1.4, 1.4, 1.2, 1.3, label=None if k else "gs")
    # blue drums against the wall on the right
    for x_, z_ in ((6.4, 12.6), (7.8, 12.7), (9.2, 12.6), (10.6, 12.7), (7.1, 11.4), (9.9, 11.5)):
        c.cyl(x_, z_, .66, 0, 1.5, lambda s_, y, px: ("dr0" if abs(y - .45) < .07 or abs(y - 1.0) < .07 else
                                                    "dr3" if s_ < -.55 else "dr2" if s_ < -.1 else
                                                    "dr1" if s_ < .55 else "dr0"), "dr2")
    return fin(a, c, ("f0", "f1", "f2", "f3", "w3"), "f0", "in_units", ("f0", "f1", "f2", "f3", "yw", "yk"),
               must=("w0",))


# ------------------------------------------------------------------ the punks' den
# The den's own Koffing tag, cut pixel for pixel from gTileset_PunkDen (14x11): k outline, p body, s shade, w eyes
# and teeth, g the teal gas puffs at its corners. Never redrawn or rescaled.
KOFFING = (
    "...kkkkkkk....",
    "..kppppppsk.g.",
    ".kppsppppssk.g",
    "kpppppppppssk.",
    "kpwwppppwwpsk.",
    "kpwkppppwkpsk.",
    "kppppspppppsk.",
    "kpkwkwkwkwksk.",
    ".kpkwkwkwkssk.",
    "g.kpppsppssk..",
    ".g.kkkkkkkk...",
)
KOFFING_COLS = dict(k="kf0", p="tg4", s="kf1", w="kfw", g="tg2")


def punk_den():
    """The punks' den: the cream wall with its dark skirting, sprayed tags in the invented script in pink, teal and
    yellow, and the den's own Koffing tag twice, high on the left and low by the boxes on the right; the pale grey
    tiled floor with its green-grey grout; cardboard boxes scattered, a stack by the wall; the red sofa and an old TV on
    the left. Map: FiveIsland_RocketWarehouse."""
    a, c = setup(dict(w0="83948b", w1="cdcdb4", w2="eeeede", sk="414a6a",
                      f0="acbdac", f1="cdcdcd", f2="d5ded5", f3="e6eee6", f4="bdc5bd", pd0="7b8b83", pd1="94a49c",
                      b1="d5a44a", b2="f6c55a", b3="f6e67b", tp="9c735a",
                      tg1="d85098", tg2="58b8c0", tg3="e6c84a", tg4="785898",
                      kf0="404868", kf1="903868", kfw="f8f8f8",
                      so0="7b2c2c", so1="b44a42", so2="d87060", tv0="404868", tv1="6a7098", tv2="a8c8e0"))
    wall_h = WALL_H

    def wall(s_, t, px):
        if t > wall_h - .3:
            return "w0" if t > wall_h - .12 else "w1"
        if t < .35:
            return "sk" if t < .25 else "w0"
        x = s_ - 60.0
        if (x + 100) % 4.8 < max(.08, px) and px < .1:
            return "w1"
        return "w2"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), lambda s_, t, px: "w1" if (t % 3.2) < .12 else "w2")

    # the tags: chunky letters with a dark outline, a dribble or two (letters chosen so none reads as a digit)
    def tag(x, y, text, col, out):
        X, Y, _ = c.to((x, y, WZ))
        X, Y = int(X), int(Y)
        w = write(a, X, Y, text, col)
        for j in range(Y - 1, Y + 9):
            for i in range(X - 1, X + w + 1):
                if a.get(i, j) not in (col, out) and any(a.get(i + di, j + dj) == col
                                                         for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                    a.set(i, j, out)
        for i in range(X + 2, X + w, 7):
            if a.get(i, Y + 6) == col:
                for j in range(Y + 7, Y + 9 + (i % 3)):
                    a.set(i, j, col)
    tag(-9.6, 2.55, "mkh", "tg1", "tg4")
    tag(-2.6, 2.75, "nv", "tg2", "sk")
    tag(1.3, 2.5, "dut", "tg3", "tg4")
    tag(7.4, 2.35, "km", "tg1", "sk")

    # the Koffing, pasted flat on the wall as it is in the tileset
    rows = KOFFING

    def koffing(x, y):
        X, Y, _ = c.to((x, y, WZ))
        for j, row in enumerate(rows):
            for i, k in enumerate(row):
                if k in KOFFING_COLS:
                    a.set(int(X) + i, int(Y) + j, KOFFING_COLS[k])
    koffing(-5.0, 2.95)
    koffing(3.9, 1.3)

    # the floor: pale tiles a square wide, green-grey grout, every other tile a shade darker so the floor has depth
    def floor(x, z, px):
        if z > WZ:
            return None
        u, v = (x + 100) % S, z % S
        if (u < max(.06, px) or v < max(.06, px)) and px < .12:
            return "f0"
        if u < .3 and v > S - .3:
            return "f3"
        return "f4" if (int((x + 100) / S) + int(z / S)) % 2 else "f1"
    c.ground(0, floor, WZ + .01)

    # cardboard boxes: a stack against the wall, more scattered
    def box_(x0, z0, w, d, h, y0=0.0):
        def front(s_, t, px):
            if abs(s_ - w / 2) < max(.06, px * .7) and t > h - .45:
                return "tp"
            return "b1" if min(s_, w - s_, t, h - t) < max(.05, px) else "b2"

        def top(s_, t, px):
            if abs(s_ - w / 2) < max(.06, px * .7):
                return "tp"
            return "b2" if min(s_, w - s_, t, d - t) < max(.05, px) else "b3"
        c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, None, lambda *_: "b1", top)
    for x0, z0, y0 in ((5.4, 12.2, 0), (6.6, 12.3, 0), (6.0, 12.25, .95), (-1.6, 12.3, 0), (-7.2, 10.2, 0),
                       (-6.1, 10.4, 0), (-6.7, 10.3, .95), (-3.4, 8.4, 0), (8.0, 11.2, 0)):
        box_(x0, z0, 1.1, 1.1, .95, y0)
    # the red sofa and an old TV on the left
    sx0, sz0 = -8.4, 7.4
    c.box(sx0, 0, sz0, sx0 + 3.6, .7, sz0 + 1.4, lambda s_, t, px: "so0" if t < .12 else "so1", None,
          lambda *_: "so0", lambda *_: "so2")
    c.box(sx0, .7, sz0 + 1.0, sx0 + 3.6, 1.5, sz0 + 1.4, lambda *_: "so1", None, lambda *_: "so0", lambda *_: "so2")
    for xx in (sx0 - .05, sx0 + 3.2):
        c.box(xx, .7, sz0, xx + .45, 1.15, sz0 + 1.4, lambda *_: "so1", None, lambda *_: "so0", lambda *_: "so2")
    tx, tz = -4.9, 11.2
    c.box(tx, 0, tz, tx + 1.5, .5, tz + 1.0, lambda *_: "tv0", None, lambda *_: "tv0", lambda *_: "tv1")
    c.box(tx + .1, .5, tz + .1, tx + 1.4, 1.5, tz + .9,
          lambda s_, t, px: "tv2" if .15 < s_ < 1.0 and .15 < t < .85 else "tv1", None, lambda *_: "tv0",
          lambda *_: "tv1")
    # the pads in a deeper green-grey than the floor, so they stand off it
    return fin(a, c, ("pd0", "pd1", "f0", "f4", "f3"), "pd0", "in_punk_den", ("f0", "f1", "f2", "f3", "f4"),
               must=("sk",))


# ------------------------------------------------------------------ Resort Gorgeous
def resort_gorgeous():
    """Resort Gorgeous's cellar, as the map is: blue-grey stone floor tiles with dark grout, the grey stone wall in big
    blocks with a long shelf of crates along it, and wooden crates with green stickers in pairs down the left.
    Maps: FiveIsland_ResortGorgeous_Cellar and _Suite."""
    a, c = setup(dict(f0="3c3c54", f1="52526a", f2="626a83", f3="737b94",
                      w0="52526a", w1="737b94", w2="949cac", w3="c5cdd5",
                      cr0="6a4139", cr1="a46a41", cr2="d5a46a", cr3="e6c08c", gs="73b46a"))
    wall_h = WALL_H

    def wall(s_, t, px):
        x = s_ - 60.0
        if t > wall_h - .3:
            return "w0" if t > wall_h - .12 else "w1"
        if t < .25:
            return "w0"
        row = int(t / 1.0)
        u = (x + 100 + (row % 2) * 1.6) % 3.2
        if ((t % 1.0) < max(.07, px * .9) or u < max(.07, px * .9)) and px < .12:
            return "w1"
        return "w2" if (t % 1.0) > .2 else "w3"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), lambda s_, t, px: "w0" if (t % 3.2) < .12 else "w1")
    # the shelf along the wall, with a row of small crates on it (the map's top row)
    for x0 in (-11.0, 2.6):
        c.box(x0, 2.1, WZ - .7, x0 + 8.4, 2.25, WZ - .02, lambda *_: "cr0", None, lambda *_: "cr0", lambda *_: "cr1")
        for k in range(5):
            crate(c, x0 + .3 + k * 1.6, WZ - .6, 1.3, .55, .7, 2.25)

    # the floor: big blue-grey tiles with dark grout, a dot at each tile's middle
    def floor(x, z, px):
        if z > WZ:
            return None
        u, v = (x + 100) % S, z % S
        if (u < max(.06, px) or v < max(.06, px)) and px < .12:
            return "f1"
        if px < .05 and math.hypot(u - S / 2, v - S / 2) < .09:
            return "f1"
        return "f3" if u < .3 and v > S - .3 else "f2"
    c.ground(0, floor, WZ + .01)
    # crates in pairs down the left, with green stickers; a pair against the wall right of the enemy
    for z0, x0 in ((10.6, -8.8), (7.6, -7.6)):
        for k in range(2):
            crate(c, x0 + k * 1.7, z0, 1.6, 1.6, 1.4, 0, label="gs")
        crate(c, x0 + .1, z0 + .1, 1.5, 1.4, 1.1, 1.4)
    for k in range(3):
        crate(c, 6.4 + k * 1.7, 11.6, 1.6, 1.6, 1.4, 0, label="gs" if k != 1 else None)
    return fin(a, c, ("f0", "f1", "f2", "f3", "w3"), "f0", "in_resort_gorgeous", ("f0", "f1", "f2", "f3"),
               must=("w0",))


def _indoor(fn):
    def g():
        a = fn()
        a.no_night = True
        return a
    g.__doc__ = fn.__doc__
    return g


PLACES = [
    ("in_ship_deck", "Matt's ship: the deck", ship_deck),
    ("in_ship", "Matt's ship: inside", _indoor(ship_inside)),
    ("in_casino", "Juran casino", _indoor(casino)),
    ("in_units", "Industrial Park: Marlin Co. units", _indoor(units)),
    ("in_punk_den", "Five Island: the punks' den", _indoor(punk_den)),
    ("in_resort_gorgeous", "Resort Gorgeous", _indoor(resort_gorgeous)),
]

SAT = dict(in_ship_deck=.26, in_ship=.18, in_casino=.52, in_units=.20, in_punk_den=.24, in_resort_gorgeous=.18)

# Indoor maps only take map entries (src/battle_bg.c checks them before the indoor fallback). The deck is a route map
# in Route 312's area, but its map entry is checked first, and its planks are MB_NORMAL (PLAIN), so the water early
# return doesn't take it.
WHERE = dict(
    # in_ship_deck: not installed. The deck already has tx_matt_ship_deck (scenes_tosa_extra), drawn in the map's rain.
    in_ship=["MAP_MATT_SHIP_PASSAGE", "MAP_MATT_SHIP_CANTEEN", "MAP_MATT_SHIP_ENGINE_ROOM", "MAP_MATT_SHIP_PUMP_ROOM",
             "MAP_MATT_SHIP_BRIDGE", "MAP_MATT_SHIP_CABINS", "MAP_MATT_SHIP_HOLD"],
    in_casino=["MAP_JURAN_CASINO", "MAP_JURAN_CASINO_MACHINES", "MAP_JURAN_CASINO_STORES",
               "MAP_JURAN_CASINO_COUNTING_ROOM", "MAP_JURAN_CASINO_OFFICE"],
    in_units=["MAP_INDUSTRIAL_PARK_UNIT1", "MAP_INDUSTRIAL_PARK_UNIT2", "MAP_INDUSTRIAL_PARK_UNIT3",
              "MAP_INDUSTRIAL_PARK_UNIT4", "MAP_INDUSTRIAL_PARK_UNIT1_OFFICE"],
    in_punk_den=["MAP_FIVE_ISLAND_ROCKET_WAREHOUSE"],
    in_resort_gorgeous=["MAP_FIVE_ISLAND_RESORT_GORGEOUS_CELLAR", "MAP_FIVE_ISLAND_RESORT_GORGEOUS_SUITE"],
)
