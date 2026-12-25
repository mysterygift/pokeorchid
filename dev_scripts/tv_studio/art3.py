"""Round 3 drawings: the two big dishes and the wrap-around marquee canopy, each as a first pass (V1) and a perspective,
colour and shading pass (V2). Everything is drawn as indices of General palette 5 (the Bura Gym's tan, blue-greys and
navy, which outside A already uses), so it needs no palette slot of its own.

General palette 5: 1 white, 2 pale, 3 light blue-grey, 4 blue-grey, 5 grey, 6 slate, 7 navy, 8 deep navy,
9-10 sky blues, 11-14 the tan / gold ramp (pale to deep), 15 grass.

  dish facing you   the Mossdeep Space Center's big dish, cut out and moved onto palette 5 index for index (its
                    indices 1-8 are the same greys and navies), roof and shadow knocked out
  dish facing east  new: drawn as a solid (a paraboloid sampled in 3D and seen through depth.Stage), feed arm and
                    horn on its axis, pedestal, yoke and base plate from depth.turned / depth.tube
  marquee canopy    new: an 80 x 16 overhang over the door with an LED band that runs across its front and round its
                    45 degree corners (the returns), scrolling 2 px a frame
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402
from camera import Art  # noqa: E402

WHITE, PALE, LBG, BG, GREY, SLATE, NAVY, DEEP, SKY, SKY2, TAN1, TAN2, TAN3, TAN4 = range(1, 15)
DARKER = {WHITE: PALE, PALE: LBG, LBG: BG, BG: GREY, GREY: SLATE, SLATE: NAVY, NAVY: DEEP, SKY: SKY2, SKY2: SLATE,
          TAN1: TAN2, TAN2: TAN3, TAN3: TAN4, TAN4: GREY}


def copy(a):
    b = Art(a.w, a.h)
    b.px = [r[:] for r in a.px]
    return b


# ------------------------------------------------------------------ the invented script, 5 rows for a 1-tile band
def glyphs():
    """dev_scripts/gateways/sign_font.txt is 7 rows a letter; a band one tile high takes 5. Rows 2-4 are merged (any
    lit pixel stays lit), which keeps each letter's top, bottom and stems"""
    g, k = {}, None
    for line in open(os.path.join(HERE, "..", "gateways", "sign_font.txt")).read().split("\n"):
        if line.startswith("//") or not line.strip():
            continue
        if line.startswith(":"):
            k = line[1:]
            g[k] = []
        else:
            g[k].append(line)
    out = {}
    for k, rows in g.items():
        grp = [(0,), (1,), (2, 3, 4), (5,), (6,)]
        out[k] = ["".join("#" if any(rows[r][i] == "#" for r in rr) else "." for i in range(len(rows[0]))) for rr in grp]
    return out


TV = [".#...#.",          # the station's little television, between the words: antenna, set, screen dim-lit
      "..#.#..",
      "#######",
      "#sssss#",
      "#######"]
WORD = "tivi"             # spoken "tee-vee"; the letters only stand for sounds
PERIOD = 32               # px: the message repeats every 32 px, so the front's 8 tiles are 4 distinct ones
STEP = 2                  # px a frame
FRAMES = PERIOD // STEP   # 16


def message():
    """one period of the ticker: rows of None / LIT / DIM, 5 high, PERIOD wide"""
    g = glyphs()
    cols = []
    for i, ch in enumerate(WORD):
        if i:
            cols.append("." * 5)
        rows = g[ch]
        cols += ["".join(r[c] for r in rows) for c in range(len(rows[0]))]
    cols += ["." * 5] * 3
    cols += ["".join(r[c] for r in TV) for c in range(len(TV[0]))]
    cols += ["." * 5] * (PERIOD - len(cols))
    assert len(cols) == PERIOD, len(cols)
    return cols


LED_ON, LED_DIM, LED_BG = TAN1, TAN3, DEEP


def led(u, r, frame):
    """colour of the band's LED field at column u (along the band), glyph row r (0-4), in this frame"""
    col = MSG[(u + frame * STEP) % PERIOD]
    ch = col[r]
    return LED_ON if ch == "#" else LED_DIM if ch == "s" else LED_BG


MSG = message()

# ------------------------------------------------------------------ the marquee canopy, 80 x 16 (5 cells by 1)
CW, CH = 80, 16
BEVEL = 8


def canopy_v1(frame=0):
    """first pass: a flat box over the door, a 4 px top and the band below it, one dark outline round everything, the
    corners just capped (no return)"""
    a = Art(CW, CH)
    for x in range(CW):
        for y in range(2, 6):
            a.put(x, y, LBG)
        a.put(x, 6, PALE)
        for r in range(5):
            a.put(x, 7 + r, led(x, r, frame))
        a.put(x, 12, LED_BG)
        a.put(x, 13, SLATE)
    for y in range(2, 14):
        a.put(0, y, DEEP), a.put(CW - 1, y, DEEP)
    for x in range(CW):
        a.put(x, 2, DEEP), a.put(x, 13, DEEP)
    return a


def canopy_v2(frame=0):
    """second pass, built as a solid. The plan is a trapezoid: 8 px deep in front of the wall, its two front corners cut
    at 45 degrees back to the wall, so the band turns each corner and a short return shows on both sides, climbing 1 px
    a pixel as Gen 3 bevels do. Top face seen from above (lit left, a crease where it meets the wall), a pale lip where
    it turns over, the LED field (5 px glyphs), a dark rim. The text is laid out along the band, so it carries on round
    the corners. Coloured outline: deep navy right and below, the top lip one step softer"""
    a = Art(CW, CH)
    for x in range(CW):
        d = min(BEVEL, x + 1, CW - x)                          # plan depth here: 1 at the outer corners, 8 in front
        face = "l" if x < BEVEL - 1 else "r" if x > CW - BEVEL else "f"
        for y in range(d):                                     # top face, row 0 against the wall
            c = BG if y == 0 else PALE if face == "l" else LBG if face == "f" else BG
            if x == 0 or x == CW - 1:
                c = BG
            a.put(x, y, c)
        top = d                                                # the band hangs from the top face's front edge
        a.put(x, top, WHITE if face == "l" else PALE if face == "f" else LBG)
        for r in range(5):
            a.put(x, top + 1 + r, led(x, r, frame))
        a.put(x, top + 6, LED_BG)
        a.put(x, top + 7, SLATE if face != "r" else NAVY)
    # coloured outline: the outer ends and the foot deep navy, nothing black
    for y in range(0, 9):
        if a.px[y][0] is not None:
            a.put(0, y, NAVY)
        if a.px[y][CW - 1] is not None:
            a.put(CW - 1, y, DEEP)
    return a


def canopy_shadow():
    """the wall pixels the canopy shades: 2 px under its foot, moved 1 px right (light from the top left), as (x, y) in
    the canopy's own frame, so y 16-17 are the top of the door row"""
    out = set()
    for x in range(1, CW):
        d = min(BEVEL, x, CW - x + 1)
        foot = d + 7
        for k in (1, 2):
            if foot + k >= 0:
                out.add((x, foot + k))
    return out


# ------------------------------------------------------------------ the vanilla big dish (facing you)
def vanilla_dish():
    """48 x 48 indices: the Space Center dish (Mossdeep metatiles 0x3A5-0x3B7) with the olive roof, its shading and the
    dish's own olive shadow knocked out (every pixel equal to the plain roof behind it in the Space Center, as round 1's
    dish_on, and the olive indices 9-15). Mossdeep palette 8's indices 1-8 are palette 5's 1-8 (whites, greys, navies), so
    the drawing keeps its indices"""
    from kit import Source
    import outside
    M = Source("general", "mossdeep", "Mossdeep")
    a = Art(48, 48)
    rows = (((0x3A5, 0x3A6, 0x3A7), outside.TOP), ((0x3AD, 0x3AE, 0x3AF), outside.MID), ((0x3B5, 0x3B6, 0x3B7), outside.LIP))
    for j, (row, plain) in enumerate(rows):
        for i, m in enumerate(row):
            for q in range(4):
                t, bg = outside.flat(M, m, q), outside.flat(M, *plain[q])
                for k in range(64):
                    v = t[k]
                    x, y = i * 16 + (q & 1) * 8 + k % 8, j * 16 + (q >> 1) * 8 + k // 8
                    if v and v <= 8 and v != bg[k]:
                        a.put(x, y, v)
    for y in range(48):                       # what is left of the roof's back edge (a full-width line) and its front lip
        if y >= 44 or sum(v is not None for v in a.px[y]) > 40:
            a.px[y] = [None] * 48
    # in the Space Center the bowl's top touches the roof's back edge, which stands in for its outline there: close the
    # top with the bowl's own soft grey (the lit-top step of its outline) where the roof showed through
    span = [x for x in range(48) if a.px[1][x] is not None]
    for x in range(span[0], span[-1] + 1):
        if a.px[1][x] is None:
            a.put(x, 1, GREY)
    return a


def trim(a):
    """crop to what is drawn; returns (art, dx, dy)"""
    xs = [x for y in range(a.h) for x in range(a.w) if a.px[y][x] is not None]
    ys = [y for y in range(a.h) for x in range(a.w) if a.px[y][x] is not None]
    x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
    b = Art(x1 - x0 + 1, y1 - y0 + 1)
    b.px = [r[x0:x1 + 1] for r in a.px[y0:y1 + 1]]
    return b, x0, y0


# ------------------------------------------------------------------ dishes drawn as solids
SQ = 0.62                                   # plan depth is foreshortened like depth.turned's ovals
CAM = (0, 1 / math.hypot(1, SQ), SQ / math.hypot(1, SQ))     # rays collapse along (0, 1, .62): a face sees us if n . CAM > 0


def norm(v):
    n = math.sqrt(sum(c * c for c in v))
    return tuple(c / n for c in v)


SUN = norm((-0.35, -0.25, 0.9))             # top left, high
SKY_SUN = norm((-0.15, -0.1, 1.0))          # what lights the inside of a bowl: from nearly overhead, as the vanilla dish is lit


def dot3(a, b):
    return sum(x * y for x, y in zip(a, b))


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def pt(st, wx, wy, wz, c, ox, oy):
    """a world point (isotropic px; y towards the camera, z up) through Stage's z-buffer, keeping its depth exact"""
    py = oy + wy * SQ
    k = (int(round(ox + wx)), int(round(st.g + py - wz)))
    if c and py >= st.near.get(k, -10 ** 6):
        st.near[k] = py
        st.a.put(k[0], k[1], c)


def axis(az, el):
    """az: degrees from east towards the camera (90 = facing you), el: degrees up"""
    az, el = math.radians(az), math.radians(el)
    return (math.cos(el) * math.cos(az), math.cos(el) * math.sin(az), math.sin(el))


def frame3(a):
    u = norm((-a[1], a[0], 0))                                   # level, across the dish
    v = cross(a, u)
    if v[2] < 0:
        v = tuple(-c for c in v)
    return u, v


def bowl(st, ox, oy, C, a, R, D, ring=True):
    """a paraboloid dish, vertex C, axis a, rim radius R, depth D. Inside: white where the sun reaches, grey where the
    rim shades it (the hard line the vanilla dish has); back: blue-greys lit from the left; a white rim"""
    u, v = frame3(a)
    k = D / R ** 2
    rr = 0.0
    while rr <= R:
        n = max(8, int(2 * math.pi * rr / 0.3))
        for i in range(n):
            t = 2 * math.pi * i / n
            radial = tuple(math.cos(t) * u[j] + math.sin(t) * v[j] for j in range(3))
            P = tuple(C[j] + rr * radial[j] + k * rr * rr * a[j] for j in range(3))
            n_in = norm(tuple(a[j] - 2 * k * rr * radial[j] for j in range(3)))
            if rr > R - 2.6:
                c = WHITE
            elif dot3(n_in, CAM) > 0:                             # we look into the bowl
                la = dot3(SKY_SUN, a)
                lit = False
                if la > 0.05:                                     # follow the sun's ray up to the rim's plane
                    h = k * rr * rr
                    s = (D - h) / la
                    Q = tuple(rr * radial[j] + s * SKY_SUN[j] for j in range(3))
                    ax = dot3(Q, a)
                    lit = math.sqrt(max(0, dot3(Q, Q) - ax * ax)) < R
                b = dot3(n_in, SKY_SUN)
                c = (WHITE if b > 0.55 else PALE) if lit else (LBG if b > 0.3 else GREY)
                if ring and abs(rr - 0.62 * R) < 0.45:
                    c = DARKER[c]
            else:                                                 # the back of the bowl
                b = -dot3(n_in, SUN)
                c = LBG if b > 0.45 else BG if b > 0.0 else GREY
            pt(st, P[0], P[1], P[2], c, ox, oy)
        rr += 0.25


def rod(st, ox, oy, A, B, r, cols, cap=None):
    """a round bar between two world points, lit along its top left"""
    L = math.dist(A, B)
    d = norm(tuple(B[j] - A[j] for j in range(3)))
    u = norm(cross(d, (0, 0, 1))) if abs(d[2]) < 0.95 else (1, 0, 0)
    w = cross(d, u)
    n = int(L / 0.25) + 1
    for i in range(n + 1):
        s = i / n * L
        for ti in range(16):
            t = 2 * math.pi * ti / 16
            for rr in (r * 0.5, r):
                nrm = tuple(math.cos(t) * u[j] + math.sin(t) * w[j] for j in range(3))
                P = tuple(A[j] + s * d[j] + rr * nrm[j] for j in range(3))
                b = dot3(nrm, SUN)
                c = cols[0] if b > 0.35 else cols[1] if b > -0.2 else cols[2]
                if cap and i == n:
                    c = cap
                pt(st, P[0], P[1], P[2], c, ox, oy)


def mount(st, ox, oy, hub, base_r=6.0):
    """the dish's pedestal: a round base plate on the roof, a column up to the hub (depth.turned, squashed like the
    dish's own plan)"""
    hx, hy, hz = hub
    cx, cy = ox + hx, oy + hy * SQ
    depth.turned(st, cx, cy, [base_r, base_r - 0.4], 0, [LBG, BG, GREY, SLATE], squash=SQ)
    depth.turned(st, cx, cy, [2.6] * int(hz - 1), 2, [BG, GREY, SLATE, NAVY], squash=SQ)


def dish_solid(az, el, R=16.0, D=6.0, F=19.0, H=21.0, struts=True):
    """the big dish facing az / el, drawn in 3D. 56 x 64 art, pedestal foot at (28, 58)"""
    a3 = Art(56, 64)
    st = depth.Stage(a3, 58)
    ox, oy = 28, 0
    a = axis(az, el)
    u, v = frame3(a)
    hub = (0.0, 0.0, H)
    C = tuple(hub[j] + 3.0 * a[j] for j in range(3))           # the bowl's vertex sits just in front of the hub
    mount(st, ox, oy, hub)
    # yoke: a block on the column's head and the elevation axle across the back of the bowl
    rod(st, ox, oy, tuple(hub[j] - 7 * u[j] for j in range(3)), tuple(hub[j] + 7 * u[j] for j in range(3)), 1.3,
        [BG, GREY, SLATE])
    bowl(st, ox, oy, C, a, R, D)
    feed = tuple(C[j] + F * a[j] for j in range(3))
    rod(st, ox, oy, C, feed, 0.9, [LBG, GREY, SLATE])          # feed arm along the axis
    if struts:                                                  # two stays from the rim to the feed
        k = D / R ** 2
        for s in (1, -1):
            rim = tuple(C[j] + (R - 1) * s * v[j] + k * (R - 1) ** 2 * a[j] for j in range(3))
            rod(st, ox, oy, rim, feed, 0.45, [GREY, SLATE, SLATE])
    horn_end = tuple(feed[j] + 3.2 * a[j] for j in range(3))
    rod(st, ox, oy, tuple(feed[j] - 1.0 * a[j] for j in range(3)), horn_end, 2.0, [BG, GREY, SLATE], cap=NAVY)
    depth.sel_out(a3, {WHITE: SLATE, PALE: SLATE, LBG: SLATE, BG: NAVY, GREY: NAVY, SLATE: NAVY, NAVY: DEEP},
                  {WHITE: GREY, PALE: GREY, LBG: GREY, BG: GREY}, thin=1)
    return a3


def dish_east_v2():
    return dish_solid(25, 30)


def dish_east_v1():
    """first pass: drawn front on. A tall white ellipse for the bowl with a grey crescent inside, a straight feed arm and
    a square horn to the right, a box for the pedestal, one deep navy outline round every part"""
    a = Art(56, 64)
    cx, cy, rx, ry = 22, 26, 7, 17
    for y in range(64):
        for x in range(56):
            e = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            if e <= 1:
                a.put(x, y, WHITE if x < cx + 2 else LBG)
    for y in range(cy - 12, cy + 13):
        a.put(cx + 3, y, GREY)
    for x in range(cx + 2, cx + 20):
        a.put(x, cy, GREY)
    for x in range(cx + 19, cx + 23):
        for y in range(cy - 2, cy + 3):
            a.put(x, y, SLATE)
    for y in range(cy + ry, 58):
        for x in range(cx - 2, cx + 3):
            a.put(x, y, GREY)
    for x in range(cx - 7, cx + 8):
        for y in range(55, 59):
            a.put(x, y, BG)
    full = {(x, y) for y in range(64) for x in range(56) if a.px[y][x] is not None}
    for x, y in full:
        if any((x + i, y + j) not in full for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))):
            a.put(x, y, DEEP)
    return a


def dish_fwd_v1():
    """first pass: the vanilla dish as it is, on its own two feet"""
    return vanilla_dish()


def dish_fwd_v2():
    """second pass: the vanilla bowl kept as drawn, lifted onto the same mount as the east dish (base plate and column),
    so the pair read as one installation and both rise clear of the parapet"""
    v, dx, dy = trim(vanilla_dish())
    a = Art(56, 64)
    st = depth.Stage(a, 58)
    mount(st, 28, 0, (0, 0, 13))
    top = 58 - 13 - v.h + 4                    # the feet stand on the column's head
    for y in range(v.h):
        for x in range(v.w):
            if v.px[y][x] is not None:
                a.put(28 - v.w // 2 + x, top + y, v.px[y][x])
    return a


def cast_mask(a, dx=2, dy=2):
    """pixels a dish throws a short shadow onto (right and below its base), in its own frame: only the bottom 8 rows of
    what is drawn throw it, so the shadow is the base plate's and the bowl's lowest edge, not a long silhouette"""
    full = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x] is not None}
    low = max(y for _, y in full)
    src = {(x, y) for x, y in full if y > low - 6}
    return {(x + dx, y + dy) for x, y in src} - full
