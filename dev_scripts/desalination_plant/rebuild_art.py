"""The rebuilt plant's new pieces. Each one takes deep=False for the first pass (flat) and deep=True for the second (perspective, shading, colour).
The third pass, against vanilla's own tiles, is in art_gen3.py: pick() is what the maps draw with.
Tanks, turbines and the transformer are the Power Plant's own, brought over as they are."""
import importlib
import os
import sys

import art
import depth
import kit
from art import Art, rect
from art_depth import SHADOW

WHITE, PALE, MIST, HAZE = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222)
GREY, SLATE, STEEL, NAVY = (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)
SKY, SKY_D, SEA = (115, 189, 246), (98, 172, 238), (57, 115, 189)
CORAL, BRICK, RED = (238, 148, 115), (222, 106, 98), (205, 65, 82)
_got = {}


def borrow():
    """the Power Plant's drawing code. Its modules are called art and kit too, so this folder's step aside while they load"""
    if not _got:
        names = ("art", "kit", "turbines", "turbines2")
        keep, path = {n: sys.modules.pop(n, None) for n in names}, list(sys.path)
        sys.path[:0] = [os.path.join(kit.ROOT, "dev_scripts", d) for d in ("power_plant", "senoko_gym")]
        _got["art"], _got["t"] = importlib.import_module("art"), importlib.import_module("turbines2")
        for n in names:
            sys.modules.pop(n, None)
        sys.modules.update({n: m for n, m in keep.items() if m})
        sys.path[:] = path
    return _got["art"], _got["t"]


def shaded(a):
    im = a.image()
    for x, y in a.shadow:
        if 0 <= x < im.width and 0 <= y < im.height and not im.getpixel((x, y))[3]:
            im.putpixel((x, y), SHADOW + (255,))
    return im


def borrowed_tank():
    return shaded(borrow()[0].tank_v2())


def borrowed_transformer():
    return shaded(borrow()[0].transformer_v2())


def turbine(size="medium", frame=0):
    t = borrow()[1]
    im = t.ground_shadow(size).copy()
    for y in range(im.height):
        for x in range(im.width):
            if im.getpixel((x, y))[3]:
                im.putpixel((x, y), SHADOW + (255,))
    im.alpha_composite(t.v1.snapped(t.draw(size, frame, False)))
    return im


CAP = ("..1111..", ".1wwwp2.", "1wwppph3", "1wpbbph3", "1ppbcph3", "2pphhhh3", ".2hhhh3.", "..3333..")


def cap(a, x, y, deep, dim=False):
    """the round end of one pressure vessel, one 8 x 8 tile: a whole rack costs no more than a few"""
    key = {"1": HAZE, "2": GREY, "3": SLATE, "w": WHITE, "p": PALE, "h": MIST, "b": SKY_D, "c": SEA}
    if not deep:
        key = {"1": GREY, "2": GREY, "3": GREY, "w": WHITE, "p": WHITE, "h": WHITE, "b": SKY, "c": SKY}
    if dim:
        key.update(w=PALE, p=MIST, h=HAZE, b=SEA)
        key["1"] = GREY
    for j, r in enumerate(CAP):
        for i, c in enumerate(r):
            if c != ".":
                a.put(x + i, y + j, key[c])


def hall_glass(h=48, w=48, deep=True):
    """a bay of the membrane hall: a rack of vessels end on, behind glass. Bays join up sideways"""
    a = Art(w, h)
    rect(a, 0, 0, w - 1, h - 1, STEEL)
    if deep:
        rect(a, 0, 0, w - 1, 7, NAVY)
    n, x0 = (w - 16) // 8, 8
    for y in range(8, h - 15, 8):
        for k in range(n):
            cap(a, x0 + k * 8, y, deep, dim=y == 8)
    for x in (4, w - 7):                                              # the rack's two posts
        rect(a, x, 6, x + 2, h - 8, GREY)
        if deep:
            rect(a, x, 6, x, h - 8, PALE), rect(a, x + 1, 6, x + 1, h - 8, HAZE), rect(a, x + 2, 6, x + 2, h - 8, SLATE)
    rect(a, 4, 6, w - 5, 6, PALE if deep else GREY), rect(a, 4, 7, w - 5, 7, SLATE)
    rect(a, 2, h - 8, w - 2, h - 4, SLATE if deep else GREY)            # the hall's floor
    if deep:
        rect(a, 2, h - 8, w - 2, h - 8, GREY)
        up = {NAVY: STEEL, STEEL: SLATE, SLATE: GREY, GREY: HAZE, HAZE: MIST, MIST: PALE, PALE: WHITE, SKY_D: SKY, SEA: SKY_D}
        for y in range(2, h - 3):                                     # the sky in the glass: a slanting band, one step lighter
            for x in range(w):
                if (x + y) % 64 in (22, 23, 24, 25, 26, 29):
                    a.px[y][x] = up.get(a.px[y][x], a.px[y][x])
    rect(a, 0, 0, w - 1, 0, WHITE), rect(a, 0, 1, w - 1, 1, MIST)       # the frame: a pale head and sill, and a post each side
    rect(a, 0, h - 3, w - 1, h - 3, WHITE), rect(a, 0, h - 2, w - 1, h - 2, MIST), rect(a, 0, h - 1, w - 1, h - 1, SLATE)
    rect(a, 0, 0, 0, h - 2, WHITE), rect(a, 1, 1, 1, h - 2, PALE), rect(a, w - 1, 1, w - 1, h - 2, HAZE)
    if deep:
        rect(a, 2, 2, 2, h - 4, NAVY)
    return a.image()


def planter(deep=True):
    """one square of the trough along the front of the roof garden: a shrub in it, and leaves hanging over the edge. Joins up sideways"""
    a = Art(16, 16)
    L1, L2, L3, L4 = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)
    if not deep:
        rect(a, 0, 2, 15, 8, L2), rect(a, 0, 9, 15, 13, PALE)
        return a.image()
    rect(a, 0, 8, 15, 8, WHITE), rect(a, 0, 9, 15, 10, PALE), rect(a, 0, 11, 15, 13, MIST), rect(a, 0, 14, 15, 14, HAZE), rect(a, 0, 15, 15, 15, SLATE)
    top = (3, 2, 1, 1, 2, 3, 2, 1, 0, 0, 1, 2, 3, 2, 2, 3)
    drop = (9, 10, 12, 10, 9, 9, 11, 13, 12, 10, 9, 9, 10, 11, 10, 9)
    for x in range(16):
        for y in range(top[x], drop[x] + 1):
            k = (x * 5 + y * 3) % 7
            a.put(x, y, L4 if y == drop[x] else L1 if y < top[x] + 2 and x % 8 < 5 else L2 if y < 6 or k < 2 else L3)
        a.put(x, top[x], L3 if x % 8 > 4 else L1)
    return a.image()


def skylight(deep=True):
    """a long roof light, 3 x 2: lets daylight down to the racks"""
    a = Art(48, 32)
    if not deep:
        rect(a, 2, 8, 45, 27, WHITE), rect(a, 4, 10, 43, 25, SKY)
        return a.image()
    depth.extrude(a, 3, 5, depth.slab(42, 18, 2), 4, [WHITE, PALE], [PALE, MIST, HAZE], HAZE, SLATE, lip=WHITE)
    for y in range(8, 21):
        for x in range(6, 42):
            k = (x + y) % 24
            a.put(x, y, SEA if y == 8 or x == 6 else PALE if k in (4, 5, 6, 9) else SKY if k < 16 else SKY_D)
    for x in (17, 18, 29, 30):
        rect(a, x, 8, x, 20, WHITE if x % 2 else HAZE)
    for x in range(8, 48):
        for y in range(24, 31):
            if a.px[y][x] is None and (x - 6) + (y - 24) > 2 and y < 29:
                a.px[y][x] = SHADOW
    return a.image()


def crane(deep=True):
    """a tower crane, 7 x 10: a lattice mast on a concrete foot, its arm out to the right with a hook"""
    a = Art(112, 160)
    mx, top, foot = 30, 34, 146
    R1, R2, R3 = (CORAL, BRICK, RED) if deep else (BRICK, BRICK, BRICK)
    # foot
    if deep:
        depth.extrude(a, mx - 13, foot - 10, depth.slab(27, 14, 3), 5, [WHITE, PALE], [PALE, MIST, HAZE], HAZE, SLATE, lip=WHITE)
    else:
        rect(a, mx - 12, foot - 4, mx + 12, foot + 6, MIST)
    # mast: two posts in front, the far pair a little above and to the right, and braces
    for y in range(top, foot):
        for x, c in ((mx - 5, R1), (mx - 4, R2), (mx + 4, R2), (mx + 5, R3)):
            a.put(x, y, c)
        k = (y - top) % 12
        if k < 10:
            x = mx - 3 + round(k * 7 / 9)
            a.put(x, y, R2), a.put(mx + 1 - (x - mx), y, R3 if deep else R2)
        if k in (10, 11):
            rect(a, mx - 5, y, mx + 5, y, R1 if k == 10 else R3)
    # cab, under the arm
    rect(a, mx + 7, top - 2, mx + 18, top + 10, WHITE), rect(a, mx + 8, top + 1, mx + 17, top + 6, SKY)
    if deep:
        rect(a, mx + 7, top + 8, mx + 18, top + 10, MIST), rect(a, mx + 18, top - 2, mx + 18, top + 10, HAZE), rect(a, mx + 8, top + 1, mx + 17, top + 1, SKY_D)
        for k in range(5):
            a.put(mx + 11 + k, top + 6 - k, WHITE)
        rect(a, mx + 7, top + 11, mx + 18, top + 11, SLATE)
    # the arm: a long lattice, seen a little from above, and the short one behind with its weight
    y0 = top - 9
    for x in range(2, 109):
        a.put(x, y0, R1), a.put(x, y0 + 1, R2), a.put(x, y0 + 7, R2), a.put(x, y0 + 8, R3)
        k = x % 10
        y = y0 + 2 + (k if k < 5 else 9 - k)
        a.put(x, y, R2)
    rect(a, 108, y0, 109, y0 + 8, R3)
    rect(a, 4, y0 + 5, 15, y0 + 18, HAZE)
    if deep:
        rect(a, 4, y0 + 5, 15, y0 + 6, WHITE), rect(a, 4, y0 + 7, 6, y0 + 18, PALE), rect(a, 13, y0 + 7, 15, y0 + 18, GREY), rect(a, 4, y0 + 19, 15, y0 + 19, SLATE)
        rect(a, 9, y0 + 8, 9, y0 + 18, GREY)
    # the peak and its two stays
    for k in range(16):
        w = max(0, 4 - k // 4)
        a.put(mx - w, y0 - k, R1), a.put(mx + w, y0 - k, R3)
        if k % 4 == 3:
            rect(a, mx - w, y0 - k, mx + w, y0 - k, R2)
    for x in range(mx, 92):
        a.put(x, y0 - 15 + (x - mx) * 15 // 61, SLATE)
    for x in range(8, mx):
        a.put(x, y0 - 15 + (mx - x) * 15 // 22, SLATE)
    # trolley, cable, hook
    rect(a, 78, y0 + 9, 88, y0 + 11, PALE), rect(a, 78, y0 + 11, 88, y0 + 11, GREY)
    for y in range(y0 + 12, y0 + 50):
        a.put(81, y, SLATE), a.put(85, y, SLATE)
    rect(a, 80, y0 + 50, 86, y0 + 54, PALE), rect(a, 80, y0 + 53, 86, y0 + 54, GREY)
    for x, y in ((83, 55), (83, 56), (84, 57), (85, 58), (84, 59), (83, 59), (82, 58)):
        a.put(x, y0 + y, STEEL)
    if deep:
        for x in range(mx + 10, mx + 24):
            for y in range(foot - 4, foot + 8):
                if a.px[y][x] is None and (x - mx - 10) + abs(y - foot - 1) < 12:
                    a.px[y][x] = SHADOW
    return a.image()


def scaffold(deep=True):
    """2 x 2 of scaffolding in front of a wall: poles, boards and a rail. Joins up sideways and upwards"""
    a = Art(32, 32)
    for y in (0, 16):
        if deep:
            rect(a, 0, y + 11, 31, y + 12, (238, 230, 164)), rect(a, 0, y + 13, 31, y + 13, (205, 156, 82)), rect(a, 0, y + 14, 31, y + 14, SLATE)
            for x in (10, 26):
                a.put(x, y + 11, (205, 156, 82)), a.put(x, y + 12, (205, 156, 82))
        else:
            rect(a, 0, y + 11, 31, y + 14, (238, 230, 164))
        rect(a, 0, y + 4, 31, y + 4, HAZE if deep else GREY)
        if deep:
            rect(a, 0, y + 5, 31, y + 5, SLATE)
    for x in (2, 18):
        rect(a, x, 0, x, 31, PALE if deep else GREY), rect(a, x + 1, 0, x + 1, 31, GREY)
        if deep:
            rect(a, x + 2, 0, x + 2, 31, STEEL)
    return a.image()


def frame(deep=True):
    """2 x 2 of the bare steel frame: a post and a beam, nothing behind them yet"""
    a = Art(32, 32)
    rect(a, 0, 0, 31, 5, HAZE), rect(a, 12, 0, 19, 31, HAZE)
    if deep:
        for y, c in enumerate((WHITE, PALE, HAZE, HAZE, GREY, SLATE)):
            rect(a, 0, y, 31, y, c)
        for x, c in zip(range(12, 20), (WHITE, PALE, MIST, HAZE, HAZE, GREY, GREY, SLATE)):
            rect(a, x, 6, x, 31, c)
        rect(a, 10, 4, 21, 9, HAZE), rect(a, 10, 4, 21, 4, WHITE), rect(a, 10, 9, 21, 9, SLATE), rect(a, 12, 6, 12, 6, STEEL), rect(a, 18, 6, 18, 6, STEEL)
    return a.image()


def rack(deep=True, w=80):
    """indoors, 5 x 4: a free-standing rack of vessels, end on as they are behind the glass outside. You look down along the top layer, then at the ends"""
    a = Art(w, 64)
    n, x0 = (w - 16) // 8, 8
    if not deep:
        rect(a, 2, 12, w - 3, 59, GREY)
        for y in range(16, 56, 8):
            for k in range(n):
                cap(a, x0 + k * 8, y, False)
        return a.image()
    rect(a, 3, 6, w - 4, 59, NAVY)
    for k in range(n):                                               # the top layer, running away from you: lit down the left
        for i, c in enumerate((GREY, WHITE, WHITE, PALE, MIST, MIST, HAZE, SLATE)):
            rect(a, x0 + k * 8 + i, 7, x0 + k * 8 + i, 23, c)
        rect(a, x0 + k * 8 + 1, 12, x0 + k * 8 + 6, 12, SKY), rect(a, x0 + k * 8 + 1, 13, x0 + k * 8 + 6, 13, SKY_D)
        for y in range(24, 56, 8):
            cap(a, x0 + k * 8, y, True)
    for x in (2, w - 8):                                              # posts, with their tops showing
        for i, c in enumerate((WHITE, PALE, MIST, HAZE, GREY, SLATE)):
            rect(a, x + i, 6, x + i, 59, c)
        rect(a, x, 4, x + 5, 5, WHITE), rect(a, x, 6, x + 5, 6, HAZE)
    rect(a, 2, 56, w - 3, 56, WHITE), rect(a, 2, 57, w - 3, 58, HAZE), rect(a, 2, 59, w - 3, 60, SLATE)
    for x in range(4, w):
        for y in range(58, 63):
            if a.px[y][x] is None and y < 63:
                a.px[y][x] = SHADOW
    return a.image()


def pump(deep=True):
    """indoors, 2 x 2: a high-pressure pump, a blue motor on a grey bed"""
    a = Art(32, 32)
    if not deep:
        rect(a, 2, 22, 29, 28, GREY), rect(a, 4, 9, 20, 22, SKY), rect(a, 21, 6, 28, 22, MIST)
        return a.image()
    depth.extrude(a, 1, 14, depth.slab(30, 11, 2), 4, [PALE, MIST], [MIST, HAZE, GREY], GREY, STEEL, lip=WHITE)
    for j, c in enumerate((SEA, SKY, PALE, SKY, SKY, SKY_D, SKY_D, SKY_D, SEA, SEA, SEA, NAVY)):      # the motor: a barrel on its side, with fins
        rect(a, 3 if 0 < j < 11 else 4, 8 + j, 18, 8 + j, c)
    for x in range(6, 18, 3):
        rect(a, x, 9, x, 18, SEA)
    for j, c in enumerate((GREY, WHITE, WHITE, PALE, PALE, MIST, MIST, HAZE, HAZE, HAZE, GREY, GREY, SLATE, SLATE, STEEL, STEEL)):
        e = 2 if j in (0, 15) else 1 if j in (1, 14) else 0
        rect(a, 19 + e, 5 + j, 27 - e, 5 + j, c)
    rect(a, 22, 0, 25, 6, PALE), rect(a, 22, 0, 22, 6, WHITE), rect(a, 25, 0, 25, 6, GREY), rect(a, 21, 4, 26, 5, MIST)
    for x in range(4, 32):
        for y in range(26, 31):
            if a.px[y][x] is None and x > 4:
                a.px[y][x] = SHADOW
    return a.image()


def pick(deep):
    """the drawing code for a pass: False, 2, or True for the owner's mix (17 December 2026): the third pass, with the second's scaffolding, steel frame, roof light and
    pump"""
    import types
    old = globals()
    if deep is True:
        import art_gen3
        return types.SimpleNamespace(**{**vars(art_gen3), **{n: old[n] for n in ("scaffold", "frame", "skylight", "pump")}})
    fix = {n: (lambda f: lambda *k: f(*k, deep=bool(deep)))(old[n]) for n in ("hall_glass", "planter", "skylight", "crane", "scaffold", "frame", "rack", "pump")}
    return types.SimpleNamespace(tank=borrowed_tank, transformer=borrowed_transformer, pipe=(__import__("art_depth") if deep else art).pipe, **fix)
