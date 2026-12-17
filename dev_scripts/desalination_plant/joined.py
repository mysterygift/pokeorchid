"""Look A with its wings drawn as one building with the middle. Two versions: "one" (a flat grey roof right across) and "blue" (the two blue roofs kept).
Both share the front: the middle's ground floor, glass, piers, white bands and parapet, carried on from end to end."""
import art
import art_game
import art_gen3
import exterior as ex
import front
import kit
import rebuild as R
import rebuild_art as ra
from front import AP, TP, L0, C0, R0, END, FOOT, halves, quad
from PIL import Image

UP, DN = (0x3F0, 0x3F1, 0x3F2, 0x3F3, 0x3F4, 0x3F5, 0x3F6), (0x3F8, 0x3F9, 0x3FA, 0x3FB, 0x3FC, 0x3FD, 0x3FE)
F = FOOT - 1                                                        # the wings' bottom row: they stand one row behind the middle
BLUE = (104, 160, 208), (64, 112, 160)                               # the airport's own blues, for the stripe


def plain(m, x8, y):
    """half a square of ground floor with no window in it, both rows: the wall beside the corner, repeated"""
    for j, n in ((y - 1, UP[0]), (y, DN[0])):
        col = kit.meta(AP, n).crop((10, 0, 11, 16)).resize((8, 16), 0)
        ex.put(m, col, x8 * 8, j * 16, ("ground floor", n))
        m.count(AP, n)


def ground_floor(m, x0, x1, left):
    """the middle's own ground floor. left: the end wall's corner is on the left"""
    w = x1 - x0 + 1
    for j, s in ((F - 1, UP), (F, DN)):
        for i in range(w):
            x = x0 + i if left else x1 - i
            if i == 0:
                m.block(x, j, s[0 if left else 6], True, AP)
            elif left:
                m.block(x, j, s[1], True, AP) if i % 2 else halves(m, x, j, AP, s[2], s[0])
            else:
                m.block(x, j, s[5], True, AP) if i % 2 else halves(m, x, j, AP, s[6], s[4])
            m.solid[j][x] = True


def stripe(m, x0, x1, y):
    """a blue line along the parapet, the old plant's colour"""
    for x in range(x0, x1 + 1):
        a = art.Art(16, 16)
        l, r = 3 if x == x0 else 0, 12 if x == x1 else 15
        art.rect(a, l, 10, r, 10, BLUE[0]), art.rect(a, l, 11, r, 12, BLUE[1])
        ex.put(m, a.image(), x * 16, y * 16, ("stripe", x == x0, x == x1))


def roof(m, x0, x1, y1, blue, left=False, right=False):
    """down to the parapet on row y1. left, right: the building ends here"""
    for y in range(y1 + 1):
        for x in range(x0, x1 + 1):
            e = 0 if left and x == x0 else 2 if right and x == x1 else 1
            if blue:
                m.block(x, y, (0x399, 0x39A, 0x39B)[e], True, TP)
            else:
                m.block(x, y, (0x308, 0x309, 0x30E)[e], True, AP)
            if y == y1:
                for q in (2, 3) if blue else range(4):
                    quad(m, x * 2 + q % 2, y * 2 + q // 2, AP, (0x310, 0x315, 0x316)[e], q)


def glass(m, x0, x1, piers):
    """three floors of the middle's windows. piers: (square, which half)"""
    for y in range(F - 4, F - 1):
        for x in range(x0, x1 + 1):
            m.block(x, y, 0x253, True, AP)
        pier(m, piers, y)


def pier(m, piers, y):
    for x, right in piers:
        for q in (0, 2):
            quad(m, x * 2 + right, y * 2 + q // 2, AP, 0x30E if right else 0x308, q + right)


def wings(m, blue, old=False):
    """both sides of the building, before the middle is put in front of them"""
    roof(m, L0, C0 - 1, F - 5, blue, left=True), roof(m, R0, END - 1, F - 5, blue, right=True)
    # left: the membranes, behind the same glass line
    glass(m, L0, C0 - 1, ((L0, 0), (L0 + 5, 0), (C0 - 1, 1)))
    for x8, w in ((L0 * 2 + 1, 72), (L0 * 2 + 11, 80)):
        ex.put(m, art_gen3.bay(w), x8 * 8, (F - 4) * 16, ("bay", w))
    ground_floor(m, L0, C0 - 1, True), plain(m, C0 * 2 - 1, F)
    # right: offices above, the loading doors below
    glass(m, R0, END - 1, ((R0, 0), (R0 + 6, 0), (END - 1, 1)))
    ground_floor(m, R0, END - 1, False)
    for x8 in (R0 * 2, R0 * 2 + 1, R0 * 2 + 2, R0 * 2 + 3):
        plain(m, x8, F)
    for x in (32, 34):
        for i in (0, 1):
            m.block(x + i, F - 1, (0x3AB, 0x3AC)[i], True, TP), m.block(x + i, F, (0x3AD, 0x3AE)[i], True, TP)
    for x8 in (36 * 2, 36 * 2 + 1, 37 * 2):
        plain(m, x8, F)
    stripe(m, L0, C0 - 1, F - 5), stripe(m, R0, END - 1, F - 5)
    for y in range(F + 1):
        for x in (*range(L0, C0), *range(R0, END)):
            m.solid[y][x] = True


def middle(m, a, blue):
    front.middle(m, a)
    stripe(m, C0, R0 - 1, FOOT - 5)
    if not blue:                                                      # one roof: no edges down the middle of it
        for y in range(FOOT - 5):
            m.block(C0, y, 0x309, True, AP), m.block(R0 - 1, y, 0x309, True, AP)
        for x, n in ((C0, 0x308), (R0 - 1, 0x30E)):                   # the parapet turns the corner where the middle steps forward
            ex.put(m, kit.meta(AP, n).crop((0, 14, 16, 16)), x * 16, (FOOT - 6) * 16 + 14, ("parapet corner", n))


def look(blue, people=True):
    a = art_game
    m = R.base()
    wings(m, blue), middle(m, a, blue)
    ex.regrass(m, (L0, END - 1), F)
    ex.pipeline(m, a, [(14, 20), (39, 20), (39, 0)], foot=6)
    for x in (5, 10):
        ex.put(m, ra.pick(True).tank(), x * 16, 17 * 16, ("tank",), dark=R.ROOF)
    if blue:
        for x, n in ((6, 0x3A6), (12, 0x3A6), (33, 0x3A6), (36, 0x3A5)):
            m.block(x, F - 6, n, True, TP)
    else:
        for x in (31, 35):
            ex.put(m, ra.pick(True).skylight(), x * 16, 21 * 16 + 8, ("skylight",), dark=R.ROOF)
        for x, y in ((6, 4), (10, 4), (18, 6), (25, 6), (18, 12), (25, 12), (6, 10), (10, 10), (31, 6), (35, 6), (31, 12), (35, 12)):
            ex.put(m, ra.pick(True).skylight(), x * 16, y * 16 + 8, ("skylight",), dark=R.ROOF)
    R.finish(m, True, people), R.power(m, True)
    return m


def look_one(deep=True, people=True):
    return look(False, people)


def look_blue(deep=True, people=True):
    return look(True, people)


def site_one(people=True):
    return R.site(True, people, lambda m: (wings(m, False), middle(m, art_game, False)))


def site_blue(people=True, flat=False):
    return R.site(True, people, lambda m: (wings(m, True), middle(m, art_game, True)), flat)


def check():
    ok = True
    R.DOORS.update({"look_one": [front.DOOR], "look_blue": [front.DOOR]})
    for name, f in (("look_a", R.look_a), ("one", look_one), ("blue", look_blue), ("site one", site_one), ("site blue", site_blue)):
        m = f()
        got = m.reach((22, ex.H - 1))
        door = name.startswith("site") or front.DOOR in got
        behind = [q for q in got if q[1] < FOOT and 2 < q[0] < 43]
        out = [(x, y) for x, y in got if x < 2 or x > 43 or y < 4]
        bad = ex.misfits(f(people=False), R.general(m))
        print("%-9s reachable %d, door %s, behind the wall %s, other ways out %s, tiles %s, squares over two palettes %d %s" % (name, len(got), door, behind, out, ex.count(m), len(bad), sorted(bad)[:20]))
        ok &= door and not behind and not out and not bad
    m = R.membrane_hall(True, False)
    pals = [frozenset(tuple(c) for c in kit.pair("facility").pal(n)[1:]) for n in range(13)] + [R.general(m)[-1], frozenset(art.TO_FRESH.values()) | frozenset(art.FRESH) | frozenset(art.SEA)]
    p, bad = m.im.convert("RGB").load(), set()
    for y in range(0, m.im.height, 8):
        for x in range(0, m.im.width, 8):
            c = {p[x + i, y + j] for i in range(8) for j in range(8)}
            if not any(c <= q | r for q in pals for r in pals):
                bad.add((x // 16, y // 16))
    print("membrane hall: squares over two palettes", sorted(bad), "tiles", m.budget()[:2])
    print("PASS" if ok else "FAIL")



def main():
    """the sheets. 36's "before" and 37's "as it was" need no old code: V2 is still rebuild_art's"""
    two = ra.pick(2)
    import compare as co
    on = lambda im, g: co.on(im, g)
    floor, con = co.FLOOR, co.CON
    kit.sheet("36_tubes.png", "The membrane tubes, before and after", [
        ("V2: the bodies and the ends don't meet", on(two.rack(), floor)), ("V3: each body runs into its own end", on(art_gen3.rack(), floor)),
        ("V2, behind glass", on(two.hall_glass(), con)), ("V3, behind glass", on(art_gen3.hall_glass(), con)),
        ("Vanilla: the hideout's machine", on(co.MACHINE, floor)), ("New: one cut open, for the visitors", on(art_gen3.cutaway_flat(), floor))], 5, 2, (
        "A quarter as many tubes, each twice as wide. Only the top row shows its whole length; the row below tucks in under it.",
        "The blue band goes round each tube. Same outline and shading on the body and the rim."))
    hall = (2 * 16, 3 * 16, 29 * 16, 17 * 16)
    kit.sheet("37_tubes_hall.png", "The membrane hall, before and after", [("V2", R.membrane_hall(2).render().crop(hall)), ("V3", R.membrane_hall(True).render().crop(hall))], 2, 2)
    front_ = (3 * 16, 15 * 16, 43 * 16, 36 * 16)
    looks = (("A as you picked it, with the new tubes", R.look_a), ("A1. One building: one flat roof, one front", look_one), ("A2. The blue roofs stay, the front is shared", look_blue))
    n = [ex.count(f()) for _, f in looks]
    kit.sheet("38_one_building.png", "Look A, with the sides joined to the middle", [("A before, with the old tubes", R.look_a(2).render().crop(front_))] + [(t, f().render().crop(front_)) for t, f in looks], 2, 2, (
        "Mockups. The wings take the middle's ground floor, windows, piers, white bands and parapet, with a blue line along the top.",
        "New tiles, with the Power Plant's: A %d, A1 %d, A2 %d." % tuple(c["new"] for c in n)))
    stops = (("a few steps left", 11, 31, True), ("at the door", 22, 31, True), ("a few steps right", 33, 31, True))
    kit.sheet("39_one_building_screens.png", "The same three at the game's own screen size", [(t.split(".")[0].split(" as")[0] + ", " + w, im) for t, f in looks for w, im in R.screens(f, stops)], 2, 3)
    kit.sheet("40_one_building_site.png", "The building work, to match each one", [("A1", site_one().render().crop((2 * 16, 11 * 16, 44 * 16, 36 * 16))), ("A2", site_blue().render().crop((2 * 16, 11 * 16, 44 * 16, 36 * 16)))], 2, 2)

if __name__ == "__main__":
    import sys
    if "--check" in sys.argv:
        check()
    else:
        main()
