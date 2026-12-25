"""09: round 3b. The owner on round 3: "we'd need dividers between each studio on 2F and maybe make the rooms deeper on
all three floors?"

  1F  16 x 14  the same reception with three more rows of open floor in front of the desk
  2F  29 x 15  full walls (the Weather Institute's, recoloured, as at the landing) between weather, news and interview, so
               each set is its own studio; every wall stops short of the front walkway; cameras pulled back to rows 9-10
  3F  24 x 15  gallery and newsroom three rows deeper: the mixer and the second row of desks move back from the screens

Nothing new is drawn: the dividers are the landing's partition, and the wall screen, plaques and on-air light are round 3's.
Run: .venv/bin/python inside3b.py (writes 09_floors_v1.png and 09_floors_v2.png and prints the counts).
"""
import os

from kit import *
import inside2 as I
import new_tiles as N
import inside3 as T

D = T.D
blue, mint = T.blue, T.mint
CORR = 13            # first row of the front walkway on 2F and 3F; every wall ends on the row above it


def f1():
    """reception: 16 x 14"""
    W, H = 16, 14
    b = Board(W, H)
    T.floor(b, 0, W, 4, H, "mint")
    T.back_wall(b, 0, W, "mint")
    T.lift(b, 1, 1)
    T.emblem(b, 7, 1)
    U = lambda x, y: (D, mint(x, y))
    for dx, dy, m in ((0, 0, 0x390), (1, 0, 0x391), (0, 1, 0x398), (1, 1, 0x399), (0, 2, 0x3A0), (1, 2, 0x3A1),
                      (2, 2, 0x392), (0, 3, 0x3A8), (1, 3, 0x3A9), (2, 3, 0x39A)):
        b.put(D, m, 5 + dx, 5 + dy, under=U(5 + dx, 5 + dy))
    for dx, dy, m in ((1, 0, 0x371), (2, 0, 0x372), (1, 1, 0x379), (2, 1, 0x37A), (0, 2, 0x393), (1, 2, 0x381),
                      (2, 2, 0x382), (0, 3, 0x39B), (1, 3, 0x389), (2, 3, 0x38A)):
        b.put(D, m, 8 + dx, 5 + dy, under=U(8 + dx, 5 + dy))
    T.stamp(b, T.screen_v2() if T.V == 2 else T.screen_v1(), 12, 1, T.P10, "wall screen (round 3)")
    b.put(D, 0x364, 11, 6, under=U(11, 6))
    for i, (t, c) in enumerate(((0x35F, 0x35D), (0x367, 0x365), (0x36F, 0x36D))):
        b.put(D, t, 12, 5 + i, under=U(12, 5 + i))
        b.put(D, c, 13, 5 + i, under=U(13, 5 + i))
    T.plant(b, 15, 4, mint)
    T.plant(b, 0, 12, mint), T.plant(b, 15, 12, mint)
    T.emblem(b, 7, 13)                                      # exit mat: warps at (7, 13) and (8, 13)
    b.who("cable_club_receptionist", 7, 6, 0)
    b.who("rich_boy", 13, 6, 2)
    b.who("brendan/walking", 7, 11, 1)
    return b


def f2():
    """the studio: 29 x 15, three bays behind full walls"""
    W, H = 29, 15
    b = Board(W, H)
    T.floor(b, 0, W, 4, CORR, "blue")
    T.floor(b, 0, 5, 4, CORR, "mint")
    T.floor(b, 0, W, CORR, H, "mint")
    T.back_wall(b, 0, W, "blue")
    T.back_wall(b, 0, 5, "mint")
    T.lift(b, 1, 2)
    # weather bay x6-13
    T.green_screen(b, 8)
    T.inside.wall_map(b, 11, 1)
    T.light(b, 7, 5, 1), T.light(b, 13, 5, -1), T.cam(b, 9, 9)
    # news bay x15-21
    T.video_wall(b, 16, 5)
    T.laptop_desk(b, 16, 5, blue, "L-L")
    T.light(b, 15, 5, 1), T.light(b, 21, 5, -1), T.cam(b, 18, 9)
    # interview bay x23-28
    T.emblem(b, 24, 1, half=True)
    b.put(D, 0x364, 24, 5, under=(D, blue(24, 5)))
    b.put(D, 0x364, 26, 5, under=(D, blue(26, 5)), flip=True)
    b.put(D, 0x356, 25, 5, under=(D, blue(25, 5)))
    T.light(b, 23, 5, 1), T.light(b, 27, 5, -1), T.cam(b, 25, 9)
    # the landing wall and the two dividers, all stopping above the walkway
    for x in (5, 14, 22):
        T.partition(b, x, CORR - 1, (lambda x, y: mint(x, y)) if x == 5 else (lambda x, y: blue(x, y)))
    T.stamp(b, T.onair_v2() if T.V == 2 else T.onair_v1(), 5, CORR - 3, T.P7, "on-air light (round 3)")
    for x in (5, 14, 22):
        T.wall_shadow(b, x, CORR - 1, None)
    for args in (("reporter_f", 9, 4, 0),
                 ("reporter_m", 17, 4, 0), ("teachy_tv_host", 19, 4, 0),
                 ("singer", 24, 5, 2, True), ("gentleman", 26, 5, 2),
                 ("cameraman", 9, 11, 1), ("cameraman", 18, 11, 1),
                 ("man_2", 24, 10, 1),                       # floor manager, beside the interview camera
                 ("brendan/walking", 2, 4, 0)):
        b.who(*args)
    return b


def f3():
    """gallery and newsroom: 24 x 15"""
    W, H = 24, 15
    b = Board(W, H)
    T.floor(b, 0, W, 4, CORR, "blue")
    T.floor(b, 0, 5, 4, CORR, "mint")
    T.floor(b, 0, W, CORR, H, "mint")
    T.back_wall(b, 0, W, "blue")
    T.back_wall(b, 0, 5, "mint")
    T.lift(b, 1, 3)
    T.stamp(b, N.monitors_v2() if T.V == 2 else N.monitors_v1(), 8, 1, T.P10, "monitor bank (round 2)")
    T.stamp(b, N.mixer_v2() if T.V == 2 else N.mixer_v1(), 8, 6, T.P10, "vision mixer (round 2)")
    if T.V == 2:
        I.shade(b, 8, 6, N.mixer_shadow())
    T.video_wall(b, 16, 3)
    T.video_wall(b, 20, 3)
    for x in (16, 20):
        T.laptop_desk(b, x, 5, blue, "L")
        T.laptop_desk(b, x, 9, blue, "L")
    for x in (5, 14):
        T.partition(b, x, CORR - 1, (lambda x, y: mint(x, y)) if x == 5 else (lambda x, y: blue(x, y)))
    for x in (5, 14):
        T.wall_shadow(b, x, CORR - 1, None)
    for args in (("scientist_1", 9, 8, 1), ("woman_2", 10, 8, 1),
                 ("devon_employee", 21, 4, 0),
                 ("mg_deliveryman", 19, 10, 1),
                 ("brendan/walking", 2, 4, 0)):
        b.who(*args)
    return b


FLOORS = (("1F  reception", f1), ("2F  studio", f2), ("3F  gallery and newsroom", f3), ("lift car", T.car))

if __name__ == "__main__":
    T.FLOORS = FLOORS
    for V in (1, 2):
        T.V = V
        I.V = V
        boards, cells = [], []
        for name, f in FLOORS:
            b = T.build(f)
            boards.append(b)
            c, pals, clash = T.per_map(b)
            print("V%d %-26s %2d x %2d  tiles %3d  palettes %d  clashes %d" % (V, name, b.w, b.h, c["tiles"], len(pals),
                                                                           c["clashes"]))
            cells.append(("%s  (%d x %d)" % (name, b.w, b.h), b.render()))
        rows, sec, secpal, by = T.report(boards)
        print("V%d secondary tiles across all maps: %d of 512, palettes %s" % (V, len(sec), secpal))
        T.row_sheet("09_floors_v%d.png" % V, "TV studio inside, round 3b (%s)" % (
            "V1: new pieces, first pass" if V == 1 else "V2: after the perspective, colour and shading pass"),
            cells, 3, "Deeper floors; full walls between the three studios on 2F, each stopping short of the front "
            "walkway. The lift door is at x1-3 on every floor.")
