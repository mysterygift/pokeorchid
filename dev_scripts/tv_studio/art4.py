"""Round 4 drawings, both in Building primary palette 2 (the camera's greys and amber), so they take no palette slot.

  studio light  16 x 32   V1 = round 2's light as it is in round 3 (the fresnel on a stand);
                          V2 = rebuilt as solids through depth.Stage: a tripod whose three feet sit on the floor at three
                          depths (one towards you, two behind), a round column (depth.turned) with a collar and a clamp
                          knob, a yoke round the lamp, the lamp housing (depth.tube) turned towards its set, its round back
                          cap facing you, the lens rim glowing round its front edge, a barn door above and below (the lower one lit warm)
  boom stand    32 x 80   new, for the sound engineer: a column on a three-wheeled base, a counterweight, and a long arm
                          reaching over the weather presenter's shoulder to a furry microphone. V1 a flat first pass,
                          V2 the same as solids (depth.turned, depth.tube and art3.rod for the sloping arm and legs)

Run nothing here: inside4.py stamps them and draws the sheets.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402
from camera import Art  # noqa: E402
import new_tiles as N  # noqa: E402
from art3 import pt, rod, norm, dot3, cross, SQ  # noqa: E402

# Building primary palette 2: 2 ink (slate, not black), 3 dark, 4 mid-dark, 5 mid, 6 light, 7 pale, 14 amber, 15 cream
K, DK, MD, MID, LT, PALE, AMBER, CREAM = 2, 3, 4, 5, 6, 7, 14, 15
METAL = [PALE, LT, MID, MD, DK]
SUN = norm((-0.45, 0.35, 0.82))           # top left and a little in front, as the room's other props are lit


def lit(nrm, cols=METAL):
    """matte metal: one tone per band of light, no highlight streaks"""
    b = dot3(nrm, SUN)
    i = 0 if b > .75 else 1 if b > .45 else 2 if b > .1 else 3 if b > -.3 else 4
    return cols[min(i, len(cols) - 1)]


def flip(a):
    a.px = [r[::-1] for r in a.px]
    return a


# ------------------------------------------------------------------ studio light
def light_v1(face=1):
    """as it is now (round 2's second pass, used in round 3)"""
    return N.light_v2(face)


def plate(st, ox, oy, P0, U, V, colour, step=.25):
    """a thin flat plate P0 + s U + t V, s and t in 0..1, through the Stage's depth test"""
    lu, lv = math.sqrt(dot3(U, U)), math.sqrt(dot3(V, V))
    for i in range(int(lu / step) + 1):
        for j in range(int(lv / step) + 1):
            s, t = i * step / lu, j * step / lv
            P = tuple(P0[k] + s * U[k] + t * V[k] for k in range(3))
            pt(st, P[0], P[1], P[2], colour(s, t), ox, oy)


def line3(st, ox, A, B, colour):
    """a 1 px bar between two world points (thin legs stay one pixel, as vanilla's stands are)"""
    n = int(max(abs(B[0] - A[0]), abs((B[1] - A[1]) * SQ - (B[2] - A[2]))) * 2) + 1
    for i in range(n + 1):
        t = i / n
        P = tuple(A[k] + t * (B[k] - A[k]) for k in range(3))
        pt(st, P[0], P[1], P[2], colour(t) if callable(colour) else colour, ox, 0)


def can(st, ox, A, B, r, side, cap_a=None, cap_b=None):
    """a closed cylinder between world points A and B, seen through the Stage's depth test: its side lit by SUN (side:
    colours lit .. dark), and flat discs on its ends (cap_a(rr, t) / cap_b(rr, t) give a colour, rr 0..1 out from the
    middle, t the angle). Unlike tube() its ends are true slanted ellipses, so a lamp reads as a can, not a sausage"""
    L = math.dist(A, B)
    d = norm(tuple(B[k] - A[k] for k in range(3)))
    u = norm(cross(d, (0, 0, 1)))
    w = cross(u, d)
    na = max(24, int(2 * math.pi * r / .3))
    for i in range(int(L / .2) + 1):
        s = i * .2
        for j in range(na):
            t = 2 * math.pi * j / na
            nrm = tuple(math.cos(t) * u[k] + math.sin(t) * w[k] for k in range(3))
            P = tuple(A[k] + s * d[k] + r * nrm[k] for k in range(3))
            pt(st, P[0], P[1], P[2], lit(nrm, side), ox, 0)
    for C, f in ((A, cap_a), (B, cap_b)):
        if not f:
            continue
        rr = 0.0
        while rr <= r:
            for j in range(na):
                t = 2 * math.pi * j / na
                P = tuple(C[k] + rr * (math.cos(t) * u[k] + math.sin(t) * w[k]) for k in range(3))
                pt(st, P[0], P[1], P[2], f(rr / r, t), ox, 0)
            rr += .2
    return d, u, w


def light_v2(face=1, az=-18, flap=2.2, r=3.0, side=(PALE, PALE, LT, MID, MD)):
    """second pass, as solids. face 1: the light on the left of its set, turned east and a little away, at the set;
    face -1 is the same drawing mirrored"""
    a = Art(16, 32)
    st = depth.Stage(a, 28)
    cx = 7.5
    # tripod: three 1 px legs from a collar down to three feet at three depths (front right, back left, back right)
    hub = (0, 0, 7.5)
    for t in (75, 195, 315):
        F = (6.2 * math.cos(math.radians(t)), 6.2 * math.sin(math.radians(t)), 0.4)
        line3(st, cx, hub, F, MID if F[0] < 0 else MD)
        pt(st, F[0], F[1], 0, K, cx, 0), pt(st, F[0] + .9, F[1], 0, K, cx, 0)          # rubber foot
    depth.turned(st, cx, 0, [1.6, 1.6], 6, [LT, MID, MD, DK], squash=SQ)              # collar
    depth.turned(st, cx, 0, [1.1] * 9, 8, [LT, MID, MD, DK], squash=SQ)               # column
    depth.turned(st, cx, 0, [1.5, 1.5], 12, [PALE, MID, MD, DK], squash=SQ)           # clamp ring
    pt(st, 1.6, 0.3, 12.5, MD, cx, 0), pt(st, 2.5, 0.3, 12.5, DK, cx, 0)               # its knob, sticking out right
    # the lamp: level, pointing at the set (east and away), its pivot over the column
    d = (math.cos(math.radians(az)), math.sin(math.radians(az)), 0)
    p = (-d[1], d[0], 0)                                     # level, across the lamp
    P = (0, 0, 20.5)
    half = 3.9
    B, F = tuple(P[k] - half * d[k] for k in range(3)), tuple(P[k] + half * d[k] for k in range(3))
    zz = (0, 0, 1)
    # yoke: a U under the lamp, its arms up to the pivot on each side
    for s in (-1, 1):
        Y = tuple(P[k] + s * (r + .8) * p[k] for k in range(3))
        line3(st, cx, (Y[0], Y[1], 16.8), (Y[0], Y[1], 20.5), MID if s < 0 else MD)
    line3(st, cx, tuple(P[k] - (r + .8) * p[k] for k in range(2)) + (16.8,),
          tuple(P[k] + (r + .8) * p[k] for k in range(2)) + (16.8,), MD)
    line3(st, cx, (0, 0, 16.0), (0, 0, 16.8), MD)

    def back(rr, t):                                         # the back cap: a lit rim top left, dark inside, two vent slits
        if rr > .74:
            return MID if math.sin(t) > .3 or math.cos(t) < -.5 else DK
        return K if abs(abs(rr * math.cos(t)) - .32) < .11 and abs(rr * math.sin(t)) < .45 else MD

    def lens(rr, t):
        return CREAM if rr < .45 else AMBER
    can(st, cx, B, F, r, list(side), cap_a=back, cap_b=lens)
    # the lens rim round the front edge, glowing where it shows past the housing
    u2 = norm(cross(d, (0, 0, 1)))
    for j in range(64):
        t = 2 * math.pi * j / 64
        Q = tuple(F[k] + .4 * d[k] + (r + .3) * (math.cos(t) * u2[k] + math.sin(t) * zz[k]) for k in range(3))
        pt(st, Q[0], Q[1], Q[2], CREAM if math.sin(t) > .3 else AMBER, cx, 0)
    # barn doors: a flap above and below the front, opened out; the lower one's inside faces up and catches the light
    for sgn in (1, -1):
        out = (0, 0, sgn)
        H0 = tuple(F[k] + .4 * d[k] + (r + .3) * out[k] - .6 * r * u2[k] for k in range(3))
        W = tuple(1.2 * r * u2[k] for k in range(3))
        L = tuple((flap if sgn < 0 else .6 * flap) * (math.cos(math.radians(55)) * d[k] + math.sin(math.radians(55)) * out[k]) for k in range(3))
        plate(st, cx, 0, H0, W, L, (lambda s, t: LT) if sgn > 0 else (lambda s, t: CREAM if t < .5 else AMBER))
    depth.sel_out(a, {PALE: MID, LT: MID, MID: MD, MD: DK}, {MID: LT}, thin=1)
    return flip(a) if face < 0 else a


def light_shadow(face=1):
    """pixels of floor shaded by the stand, in its own 16 x 32 frame: a short strip right of each foot and of the column's
    foot, one step darker (building-style: along the foot and up the right, never under it)"""
    m = set()
    for t in (75, 195, 315):
        fx, fy = 6.2 * math.cos(math.radians(t)), 6.2 * math.sin(math.radians(t)) * SQ
        X, Y = int(round(7.5 + fx)), int(round(28 + fy))
        for dx in (2, 3):
            m.add((X + dx, Y))
    m |= {(9, 28), (10, 28), (9, 29)}
    if face < 0:
        m = {(15 - x, y) for x, y in m}
    return m


# ------------------------------------------------------------------ the boom for the sound engineer
BOOM_W, BOOM_H, BOOM_G, BOOM_X = 32, 80, 72, 24          # 2 x 5 cells; column foot at (24, 72) in the frame
TIP = (5.5, 11)                                          # where the microphone hangs, in the frame


def boom_v1():
    """first pass: a pole, a stick, a grey box for the microphone, a T-shaped foot"""
    a = Art(BOOM_W, BOOM_H)
    N.rect(a, BOOM_X - 1, 36, BOOM_X, BOOM_G, MID)
    x0, y0, x1, y1 = BOOM_X + 5, 40, int(TIP[0]) + 2, int(TIP[1])
    for i in range(41):
        a.put(round(x0 + (x1 - x0) * i / 40), round(y0 + (y1 - y0) * i / 40), DK)
    N.rect(a, x1 - 4, y1, x1 + 1, y1 + 3, LT)
    N.rect(a, BOOM_X - 6, BOOM_G, BOOM_X + 5, BOOM_G + 1, DK)
    return a


def boom_v2():
    """second pass, as solids: three short legs on castors, a column (depth.turned) with a head, a counterweight
    (depth.tube) behind the pivot, a thin arm rising to the microphone, the microphone in its furry windshield on a short
    hanger, pointing down at the presenter"""
    a = Art(BOOM_W, BOOM_H)
    st = depth.Stage(a, BOOM_G)
    cx = BOOM_X
    for t in (100, 220, 330):
        fx, fy = 6.5 * math.cos(math.radians(t)), 6.5 * math.sin(math.radians(t))
        rod(st, cx, 0, (0, 0, 4), (fx, fy, 1.6), .7, [MID, MD, DK])
        depth.turned(st, cx + fx, fy * SQ, [1.3, 1.3], 0, [MD, DK, K, K], squash=SQ)    # castor
    depth.turned(st, cx, 0, [2.2, 2.2, 2.0], 2, [LT, MID, MD, DK], squash=SQ)            # hub
    depth.turned(st, cx, 0, [1.3] * 30, 5, [LT, MID, MD, DK], squash=SQ)                # column
    depth.turned(st, cx, 0, [2.3, 2.3, 2.3, 2.0], 34, [PALE, LT, MID, DK], squash=SQ)   # head
    # the arm: from the head to the tip, which sits over the presenter's shoulder
    hz = 37.0
    wx = TIP[0] - cx
    tz = 39.0
    wy = (TIP[1] - BOOM_G + tz) / SQ
    A, T = (0, 0, hz), (wx, wy, tz)
    rod(st, cx, 0, A, T, .75, [LT, MID, DK])
    # counterweight behind the pivot, on the arm's line
    dvec = norm(tuple(T[k] - A[k] for k in range(3)))
    back = tuple(A[k] - 5.5 * dvec[k] for k in range(3))
    rod(st, cx, 0, A, back, .75, [LT, MID, DK])
    azr = math.degrees(math.atan2(dvec[1], dvec[0]))
    depth.tube(st, cx + back[0] - 1.5 * math.cos(math.radians(azr)), back[1] * SQ, back[2], azr + 180, 3.5, 2.1,
               [LT, MID, MD, DK])
    # hanger, then the windshield: a fat furry tube pointing away at the presenter, lit top left
    rod(st, cx, 0, T, (T[0], T[1], T[2] - 3.2), .5, [MID, MD, DK])
    M = (T[0] + .5, T[1] + 1.5, T[2] - 5.2)
    depth.tube(st, cx + M[0], M[1] * SQ, M[2], -100, 5.0, 2.2, [PALE, LT, LT, MID, MD])
    depth.sel_out(a, {PALE: MID, LT: MID, MID: MD, MD: DK}, {MID: LT}, thin=1)
    return a


def boom_shadow():
    """floor shaded by the boom's foot (castors and hub), right of each, in its own frame"""
    m = set()
    for t in (100, 220, 330):
        X, Y = int(round(BOOM_X + 6.5 * math.cos(math.radians(t)))), int(round(BOOM_G + 6.5 * math.sin(math.radians(t)) * SQ))
        for dx in (2, 3):
            m.add((X + dx, Y)), m.add((X + dx, Y + 1))
    m |= {(BOOM_X + 3, BOOM_G), (BOOM_X + 4, BOOM_G), (BOOM_X + 3, BOOM_G + 1)}
    return m
