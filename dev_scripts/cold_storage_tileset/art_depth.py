"""Depth pass over the Cold Storage interior: containers, walls and props redrawn in 3/4 view.

Same method as the hawker centre and the airport (dev_scripts/tile_depth/depth.py, and "Depth pass" in the
gen3-building-tiles skill). redraw() takes export_tileset's metatile list and swaps the pictures by label, so ids,
behaviours, layers and the map stay as they are. Floors, ice and painted lines are not touched.

Every box is 16 px of roof over 16 px of front, so a stack is the same front twice.
Palettes: the container sets hold a five-step ramp plus greys, so orange things use Rust and yellow things Amber."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth                                                          # noqa: E402
from depth import extrude, oval, slab                                 # noqa: E402
import art_interior as A                                              # noqa: E402
from art_interior import FLOOR as F, C_RUST as R, C_AMBER as Y        # noqa: E402
from kit import Art, art, legend, BLACK                               # noqa: E402

INK = A.INK
WALL = legend(
    K=INK, a=(120, 136, 168), b=(168, 184, 208), c=(208, 220, 232), e=(240, 244, 248), d=(144, 160, 192),
    n=(56, 64, 88), N=(36, 40, 60), i=(160, 208, 240), I=(96, 160, 216), D=(64, 112, 168),
    r=(224, 72, 64), g=(88, 200, 120), y=(240, 200, 64),
)
WALL["X"] = BLACK
PROP = legend(
    K=INK, t=(80, 48, 40), u=(112, 72, 48), v=(160, 108, 64), w=(200, 152, 96), x=(232, 196, 144),    # timber
    d=(96, 104, 128), M=(160, 168, 184), l=(216, 224, 232), W=(248, 248, 248),                        # steel, foam
    I=(72, 120, 176), i=(104, 168, 216), j=(160, 208, 240), k=(208, 236, 248),                        # ice
)
LEGENDS = {**A.LEGENDS, 7: WALL, 12: PROP}
W, P = WALL, PROP


# ------------------------------------------------------------------ containers
ROOF = "54444433"                  # one roof corrugation, across
SIDE = "43333322"                  # one side corrugation: lit edge, flat, then the set-back part


def face(a, c, y, w, last):
    """one 16 px long side: top rail, shade under it, corrugated panel, bottom rail. last = it stands on the floor"""
    a.rect(0, y, w - 1, y, c("3")), a.rect(0, y + 1, w - 1, y + 1, c("1"))
    for x in range(w):
        a.rect(x, y + 2, x, y + 11, c(SIDE[x % 8]))
    a.rect(0, y + 12, w - 1, y + 12, c("4")), a.rect(0, y + 13, w - 1, y + 13, c("2"))
    if last:
        a.rect(0, y + 14, w - 1, y + 14, c("1")), a.rect(0, y + 15, w - 1, y + 15, c("K"))
    else:
        a.rect(0, y + 14, w - 1, y + 14, c("K")), a.rect(0, y + 15, w - 1, y + 15, c("4"))
    # corner posts and castings
    a.rect(0, y, 0, y + 15, c("2")), a.rect(1, y, 1, y + 13, c("5")), a.rect(2, y, 2, y + 13, c("4"))
    a.rect(3, y + 1, 3, y + 11, c("1"))
    a.rect(w - 1, y, w - 1, y + 15, c("K")), a.rect(w - 2, y, w - 2, y + 13, c("1"))
    a.rect(w - 3, y, w - 3, y + 13, c("2")), a.rect(w - 4, y + 1, w - 4, y + 11, c("3"))
    for yy in (y, y + 12):
        a.rect(1, yy, 3, yy + 2, c("M")), a.rect(w - 4, yy, w - 2, yy + 2, c("d"))
        a.put(2, yy + 1, c("n")), a.put(w - 3, yy + 1, c("n"))


def roof_frame(a, c, w, h):
    """raised rim round a sunken corrugated roof, h rows, lit from the top left; the last row belongs to the front"""
    a.rect(0, 0, w - 1, 0, c("2")), a.rect(0, 0, 0, h - 1, c("2")), a.rect(w - 1, 0, w - 1, h - 1, c("K"))
    a.rect(1, 1, w - 2, 1, c("5")), a.rect(1, 1, 1, h - 2, c("5"))
    a.rect(2, 2, w - 3, 2, c("2")), a.rect(2, 2, 2, h - 4, c("2"))                 # shade inside the rim
    a.rect(w - 2, 2, w - 2, h - 2, c("3"))
    a.rect(1, h - 3, w - 2, h - 3, c("4")), a.rect(1, h - 2, w - 2, h - 2, c("5"))  # front rim, its lit edge
    a.rect(1, h - 1, w - 2, h - 1, c("3"))
    for x0, f, g in ((1, "l", "M"), (w - 4, "M", "d")):                            # castings, from above
        for y0 in (1, h - 4):
            a.rect(x0, y0, x0 + 2, y0 + 2, c(f)), a.put(x0 + 1, y0 + 1, c("n"))
        a.rect(x0, h - 1, x0 + 2, h - 1, c(g))


def container_h(leg, cells=3, tall=False, label=False):
    w, h = cells * 16, 48 if tall else 32
    a, c = Art(w, h), leg.__getitem__
    for x in range(w):
        a.rect(x, 2, x, 13, c(ROOF[x % 8]))
    roof_frame(a, c, w, 16)
    for k in range(16, h, 16):
        face(a, c, k, w, k + 16 == h)
    if label:                                            # plate riveted to the side, with its own shade
        for cx in range(1, cells - 1):
            x, y = cx * 16 + 2, h - 14
            a.rect(x, y + 1, x + 11, y + 8, c("1"))
            a.rect(x, y, x + 10, y + 7, c("d")), a.rect(x, y, x + 9, y + 6, c("W")), a.rect(x + 9, y + 1, x + 9, y + 6, c("l"))
            a.rect(x + 1, y + 6, x + 9, y + 6, c("l"))
            for p in ((2, 1), (4, 1), (3, 2), (1, 3), (2, 3), (3, 3), (4, 3), (5, 3), (3, 4), (2, 5), (4, 5)):
                a.put(x + p[0], y + p[1], c("4") if leg is A.C_NAVY else c("i"))
            a.rect(x + 7, y + 2, x + 8, y + 2, c("d")), a.rect(x + 7, y + 4, x + 8, y + 4, c("d"))
    return a


def container_v(leg, rows=4):
    w, h = 32, rows * 16
    a, c = Art(w, h), leg.__getitem__
    top = h - 16
    for y in range(top):
        a.rect(0, y, w - 1, y, c(ROOF[y % 8]))
    roof_frame(a, c, w, top)
    face(a, c, top, w, True)
    # the door end: two leaves set back in the frame, locking bars standing proud of them
    a.rect(4, top + 1, w - 5, top + 1, c("1")), a.rect(4, top + 2, w - 5, top + 11, c("3"))
    a.rect(4, top + 2, 4, top + 11, c("4")), a.rect(w - 5, top + 2, w - 5, top + 11, c("2"))
    a.rect(15, top + 1, 15, top + 12, c("1")), a.rect(16, top + 2, 16, top + 11, c("4"))
    for y in (top + 4, top + 9):                         # pressed panels in the leaves
        a.rect(4, y, 14, y, c("2")), a.rect(17, y, w - 5, y, c("2"))
    for bx in (6, 11, 19, 24):
        a.rect(bx, top, bx, top + 12, c("l")), a.rect(bx + 1, top, bx + 1, top + 12, c("M"))
        a.rect(bx + 2, top + 2, bx + 2, top + 11, c("1"))
        a.rect(bx, top + 13, bx + 1, top + 13, c("d"))
    for bx in (6, 19):                                   # handles, turned in towards the seam
        a.rect(bx, top + 7, bx + 6, top + 7, c("M")), a.rect(bx, top + 8, bx + 6, top + 8, c("d"))
    a.rect(9, top + 3, 10, top + 5, c("y")), a.rect(22, top + 3, 23, top + 5, c("W"))
    return a


def snow(seed=0):
    """snow lying on the roof. white on top, its blue edge showing in front"""
    pats = ["""
................
................
................
................
......eeeee.....
..eeeeeeeeeeee..
.eeeeeeeceeeeee.
eeeceeeeeeeeeeei
.eeeeeeeeeeeceei
..iieeeeeeeeeii.
....iiiieeeii...
........iii.....
................
""", """
................
................
................
................
........eeeeee..
....eeeeeeeeeeee
...eeeeeceeeeeee
...eeeeeeeeeceei
...ieeeeeeeeeii.
....iiieeeiii...
.......iii......
................
"""]
    return art(W, pats[seed], h=16)


LENS = (4, 7, 3, 0, 5, 8, 4, 2)                          # one icicle every 4 px, 2 px wide at the root


def icicles(w, seed=0, cap=8):
    a = Art(w, 10)
    a.rect(0, 0, w - 1, 0, W["e"])
    for x in range(0, w, 2):
        n = min(cap, LENS[(x // 2 * 3 + seed) % 8])
        if n:
            a.rect(x, 1, x, n, W["e"]), a.rect(x + 1, 1, x + 1, max(1, n - 3), W["i"])
            a.put(x, n, W["i"])
    return a


# ------------------------------------------------------------------ walls
def cap(place):
    """the wall's thickness from above, 7 px, with the dark beyond it. Corners turn both ways."""
    a = Art(16, 16, W["N"])
    d = {"N": lambda x, y: 15 - y, "S": lambda x, y: y, "W": lambda x, y: 15 - x, "E": lambda x, y: x,
         "NW": lambda x, y: max(15 - x, 15 - y), "NE": lambda x, y: max(x, 15 - y),
         "SW": lambda x, y: max(15 - x, y), "SE": lambda x, y: max(x, y), "Fill": lambda x, y: 15}[place]
    for y in range(16):
        for x in range(16):
            k = d(x, y)
            if k < 8:
                a.put(x, y, W["KbddddaK"[k]])
    return a


def wall(cells=1):
    """insulated panels, then a bumper rail along the foot that stands out far enough to show its top"""
    w = cells * 16
    a = Art(w, 32, W["c"])
    a.rect(0, 0, w - 1, 0, W["e"]), a.rect(0, 1, w - 1, 2, W["b"]), a.rect(0, 3, w - 1, 3, W["a"])   # ceiling rail
    for x in range(0, w, 16):
        a.rect(x, 4, x, 23, W["e"]), a.rect(x + 1, 4, x + 1, 23, W["e"])
        a.rect(x + 14, 4, x + 14, 23, W["b"]), a.rect(x + 15, 4, x + 15, 23, W["a"])                 # joint
        a.rect(x, 22, x + 14, 23, W["b"])                                                             # foot in shade
    a.rect(0, 24, w - 1, 24, W["a"])
    a.rect(0, 25, w - 1, 25, W["e"]), a.rect(0, 26, w - 1, 26, W["c"])                                # rail top
    a.rect(0, 27, w - 1, 29, W["a"]), a.rect(0, 30, w - 1, 30, W["n"]), a.rect(0, 31, w - 1, 31, W["K"])
    for x in range(0, w, 16):
        a.put(x + 3, 28, W["n"]), a.put(x + 12, 28, W["n"])
    return a


def wall_pipes():
    """two coolant pipes, round, throwing a shadow on the panel; one clamp per tile holds both"""
    a = wall()
    for y0, cols in ((7, "aeiID"), (15, "aeID")):
        for k, ch in enumerate(cols):
            a.rect(0, y0 + k, 15, y0 + k, W[ch])
        a.rect(0, y0 + len(cols), 15, y0 + len(cols) + 1, W["b"])
    a.rect(6, 5, 10, 20, W["a"]), a.rect(6, 5, 9, 20, W["c"]), a.rect(6, 5, 6, 20, W["e"])            # back plate
    a.rect(6, 20, 10, 20, W["a"])
    for y0, n in ((7, 5), (15, 4)):                      # the clamp bulges over each pipe
        a.rect(6, y0 - 1, 10, y0 + n, W["a"]), a.rect(10, y0, 10, y0 + n, W["n"])
        for k, ch in enumerate("ecbba" if n == 5 else "ecba"):
            a.rect(6, y0 + k, 9, y0 + k, W[ch])
        a.rect(6, y0 + n, 10, y0 + n, W["n"])
    a.put(7, 5, W["n"]), a.put(8, 5, W["n"]), a.put(7, 13, W["n"]), a.put(8, 13, W["n"])
    return a


def unit(a, x, y, w, d, h, r=1):
    """a steel box standing off the wall: full top, flat front, and its shadow on the panel to the right and below"""
    for yy in range(y + 3, y + d + h + 2):
        for xx in range(x + 2, x + w + 2):
            if a.px[yy][xx] is not None:
                a.put(xx, yy, W["a"])
    return extrude(a, x, y, slab(w, d, r), h - 1, [W["e"]], [W["b"]], W["a"], W["K"], lip=W["e"])


def wall_vent():
    """evaporator: two fans in round guards, meltwater frozen along its lower edge"""
    a = unit(wall(2), 1, 4, 28, 4, 13)
    fan = art(W, """
..KKKKK..
.KnnnanK.
KnaannaaK
KnaaanaaK
KnnnccnnK
KaanccnnK
KaanaaanK
.KnnnaaK.
..eeeee..
""", w=9, h=9)
    a.blit(fan, 4, 10), a.blit(fan, 17, 10)
    a.put(14, 11, W["g"]), a.put(15, 11, W["g"]), a.put(14, 13, W["r"]), a.put(15, 13, W["r"])
    a.rect(14, 16, 15, 16, W["a"]), a.rect(14, 18, 15, 18, W["a"])
    return a.blit(icicles(26, 1, 4), 2, 20)


def wall_frost():
    """snow blown up against the foot of the wall, over the rail"""
    a = wall()
    a.blit(icicles(16, 2, 7), 0, 4)
    return a.blit(art(W, """
........ee......
.....eeeeeee....
...eeeeeeeeeee..
..eeeceeeeeeeee.
.eeeeeeeeeceeee.
.eeceeeeeeeeeeei
iieeeeiieeeeeeii
.iiiii..iiiiiii.
""", h=8), 0, 23)


def wall_gauge():
    """temperature panel: round dial, red readout, two lamps"""
    a = unit(wall(), 1, 5, 13, 4, 12)
    a.blit(art(W, """
.KKKK.
KeeeeK
KeeeIK
KeIIeK
KceecK
.KKKK.
""", w=6, h=6), 3, 9)
    a.rect(10, 9, 11, 10, W["r"]), a.rect(10, 12, 11, 13, W["g"])
    a.put(10, 9, W["e"]), a.put(10, 12, W["e"])
    a.rect(3, 16, 11, 18, W["N"]), a.rect(4, 17, 5, 17, W["i"]), a.rect(7, 17, 8, 17, W["i"]), a.put(10, 17, W["i"])
    return a


# ------------------------------------------------------------------ props: (picture, floor cells it shades)
def crate(frost=False):
    """timber box: boarded lid with a batten each end, front boards set back behind a braced frame"""
    a = art(P, """
vvvvvvvvvvvvvvt
vxwxxxxxxxxwxwt
vxwwwwwwwwwwxwt
vxwvvvvvvvvwxwt
vxwxxxxxxxxwxwt
vxwwwwwwwwwwxwt
vxwvvvvvvvvwxwt
vxxxxxxxxxxxxxt
vwwwwwwwwwwwwvt
vwvuuuuuuuwwwvt
vwvuuuuuwwwvwvt
vwvuuuwwwvuuwvt
vwvuwwwvuuuuwvt
vwwwwvuuuuuuwvt
vvvvvvvvvvvvvvt
ttttttttttttttt
""")
    if frost:
        a.blit(art(P, """
................
.WWWWWW...WWWW..
.WWWWWWWWWWWWW..
.WWkWWWWWWkWWW..
.WWWWjjWWWWWWW..
.jWWj..jWWWWj...
..jj....jjjj....
.WWWWWWWWWWWWW..
.WjW..jWW.jWj...
.j.j...j...j....
"""))
    return a, (0, 6, 13, 13)


def ice_block():
    """clear block with a fish frozen in it: frosty top, right side in shade"""
    a = extrude(Art(), 0, 0, slab(15, 6), 9, [P["k"]], [P["j"]], P["i"], P["I"], lip=P["W"])
    a.rect(2, 1, 6, 1, P["W"]), a.rect(1, 2, 3, 2, P["W"])
    a.rect(9, 3, 12, 3, P["j"]), a.rect(11, 2, 12, 2, P["j"])
    a.rect(13, 6, 13, 13, P["i"]), a.rect(2, 13, 12, 13, P["i"])
    a.blit(art(P, """
..dddd..d
.dlMMMddM
dKlMMMMMd
.dMMMMddM
..dddd..d
""", w=9, h=5), 3, 7)
    a.rect(1, 6, 1, 8, P["W"]), a.put(2, 6, P["W"]), a.put(11, 12, P["k"]), a.put(12, 11, P["k"])
    return a, (0, 6, 14, 14)


def barrel():
    """steel drum: flat lid sunk in a raised rim, bands that follow its curve"""
    a, m = Art(), oval(12, 7)
    for i in range(12):
        j1 = max(j for x, j in m if x == i)
        for k in range(10):
            c = "d" if i in (9, 10) else "K" if i == 11 else "d" if i == 0 else "l" if i < 4 else "M"
            if k in (3, 4, 7) and 0 < i < 11:            # two-row band, one-row band
                c = "2" if i > 8 else "4" if i < 4 else "3"
            a.put(1 + i, j1 + k, R["K" if k == 9 else c])
    for i, j in m:
        out = any((i + u, j + v) not in m for u, v in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        a.put(1 + i, j, R[("d" if j < 3 else "l") if out else "M"])
    a.rect(4, 1, 8, 1, R["l"]), a.rect(3, 2, 9, 2, R["d"])                                             # shade inside the rim
    a.rect(8, 4, 9, 4, R["K"])                           # bung
    return a, (1, 7, 12, 14)


def cone():
    """Changu Airport's cone (airport_tileset/art.py), pixel for pixel, in the Rust container's colours"""
    a = art(R, """
................
......rrrr......
......rddR......
......rRRR......
.....wrRRRG.....
.....wwvvGG.....
.....rwvvGR.....
....rrrRRRRR....
....wrrRRRRG....
...rwwwvvGGGr...
..rRrwwvvGGRRr..
.rRRrrrRRRRRRRR.
.rRRrrrRRRRRRRR.
.dRRddddddddRRd.
..dRRRRRRRRRRd..
...dddddddddd...
""", subs={"r": "4", "R": "3", "w": "W", "v": "l", "G": "M", "d": "K"})
    return a, (1, 9, 14, 14)


def fish_boxes():
    """two foam boxes on a pallet; you look down into the top one, at two fish on ice"""
    a = Art()
    a.rect(0, 0, 14, 13, P["d"]), a.rect(0, 0, 13, 0, P["M"]), a.rect(0, 0, 0, 12, P["M"])
    a.rect(1, 1, 13, 8, P["W"]), a.rect(2, 2, 12, 7, P["M"]), a.rect(3, 3, 12, 7, P["k"])              # walls, then ice
    a.blit(art(P, """
..ddd..d.
.dMMMddM.
dKlMMMMd.
.dMMMddM.
W.ddd..dW
""", w=9, h=5), 3, 3)
    a.rect(1, 8, 13, 8, P["W"])
    a.rect(1, 9, 13, 10, P["l"]), a.rect(5, 9, 9, 9, P["d"]), a.rect(1, 11, 13, 11, P["d"])            # fronts
    a.rect(1, 12, 13, 13, P["l"]), a.rect(5, 12, 9, 12, P["d"]), a.rect(13, 9, 13, 10, P["M"]), a.rect(13, 12, 13, 13, P["M"])
    a.rect(0, 14, 14, 14, P["w"]), a.rect(0, 15, 14, 15, P["t"])                                       # pallet
    for x in (0, 6, 12):
        a.rect(x, 15, x + 2, 15, P["v"])
    return a, (0, 6, 14, 14)


def wet_sign():
    """folding floor sign: the front board leans back, so its top edge and the far leg show"""
    a = art(Y, """
......2222......
.....25nn52.....
.....2544421....
....25444431....
....244KK431....
....244KK4311...
...2544KK44311..
...2444KK44321..
...244444443211.
..25444KK444321.
..24444KK4443211
..24444444443.11
..3333333333311.
..dd.......1dd..
..KK.......KKK..
""")
    return a, (2, 10, 13, 13)


def gate():
    """barred gate between the containers: a deep top rail, bars with dark behind, and a lock box standing proud"""
    a = Art()
    a.rect(0, 0, 15, 14, Y["n"])
    for x in (3, 6, 9, 12):                              # bars
        a.rect(x, 4, x, 13, Y["l"]), a.rect(x + 1, 4, x + 1, 13, Y["d"])
    a.rect(0, 0, 15, 0, Y["d"]), a.rect(0, 1, 15, 1, Y["l"]), a.rect(0, 2, 15, 2, Y["l"])                # top rail
    a.rect(0, 3, 15, 3, Y["d"])
    for x, l, m in ((0, "l", "M"), (14, "M", "d")):                                                     # posts
        a.rect(x, 1, x + 1, 2, Y["W"]), a.rect(x, 3, x, 14, Y[l]), a.rect(x + 1, 3, x + 1, 14, Y[m])
    a.rect(2, 13, 13, 13, Y["M"]), a.rect(2, 14, 13, 14, Y["d"]), a.rect(0, 15, 1, 15, Y["K"]), a.rect(14, 15, 15, 15, Y["K"])
    a.rect(6, 7, 10, 12, Y["n"])                                                                        # lock box
    a.rect(5, 6, 10, 11, Y["1"]), a.rect(5, 6, 9, 7, Y["5"]), a.rect(5, 8, 9, 10, Y["4"]), a.rect(9, 8, 9, 10, Y["3"])
    a.rect(7, 8, 7, 9, Y["K"])
    return a, (0, 10, 15, 13)


def console(on=True):
    """control desk: matte steel, its sloping top full of instruments, the lever standing up out of it"""
    a = Art()
    a.rect(0, 3, 15, 15, W["K"]), a.rect(0, 3, 14, 3, W["a"]), a.rect(0, 3, 0, 14, W["a"])
    a.rect(1, 4, 14, 9, W["c"]), a.rect(1, 10, 14, 10, W["e"])                                           # top, its edge
    a.rect(1, 11, 14, 14, W["d"]), a.rect(1, 14, 14, 14, W["a"]), a.rect(13, 11, 14, 14, W["a"])          # front
    a.rect(3, 12, 6, 12, W["n"]), a.rect(8, 12, 11, 12, W["n"])
    a.rect(1, 0, 8, 7, W["K"]), a.rect(1, 0, 7, 0, W["a"]), a.rect(1, 0, 1, 6, W["a"])                    # monitor
    a.rect(2, 1, 7, 1, W["e"]), a.rect(2, 2, 7, 6, W["n"])
    lit, dim = (W["i"], W["I"]) if on else (W["r"], W["r"])
    if on:                                               # temperature trace, falling
        for x, y in ((3, 3), (4, 3), (5, 4), (6, 5)):
            a.put(x, y, lit)
        a.rect(3, 5, 4, 5, dim)
    else:                                                # warning mark
        a.rect(4, 3, 5, 3, lit), a.rect(4, 5, 5, 5, lit), a.rect(4, 4, 5, 4, lit)
        a.put(3, 5, dim), a.put(6, 5, dim)
    a.rect(1, 8, 9, 8, W["b"])                           # the monitor's shadow
    a.rect(2, 9, 3, 9, W["g"] if on else W["b"]), a.rect(5, 9, 6, 9, W["b"] if on else W["r"])
    a.rect(10, 5, 13, 9, W["b"]), a.rect(11, 5, 12, 9, W["n"])                                           # lever's slot
    y0 = 1 if on else 6
    if on:
        a.rect(11, 4, 12, 7, W["a"]), a.rect(11, 4, 11, 7, W["c"])
    a.rect(10, y0, 13, y0 + 2, W["K"]), a.rect(10, y0, 12, y0 + 1, W["r"]), a.put(10, y0, W["e"])
    return a, (0, 8, 15, 13)


# ------------------------------------------------------------------ swap the pictures, by label
def stand(prop, floor):
    a, base = prop
    f = floor.copy()
    return depth.darken(f, 0, 0, depth.ground_shadow(*base, 2), A.SHADE), a


def redraw(defs):
    new = {}
    for lab in ("N", "S", "W", "E", "NW", "NE", "SW", "SE", "Fill"):
        new["Cap_" + lab] = (cap(lab), None)
    for name, a in (("Wall", wall()), ("Wall_Pipes", wall_pipes()), ("Wall_Frost", wall_frost()), ("Wall_Gauge", wall_gauge())):
        new[name + "_Upper"], new[name + "_Lower"] = (a.cell(0, 0), None), (a.cell(0, 1), None)
    v = wall_vent()
    for cx, col in enumerate("LR"):
        new["Wall_Vent_Upper_" + col], new["Wall_Vent_Lower_" + col] = (v.cell(cx, 0), None), (v.cell(cx, 1), None)
    for colour, leg in A.CONTAINERS.items():
        h, hl, vv = container_h(leg, 3, tall=True), container_h(leg, 3, label=True), container_v(leg, 4)
        for ry, row in enumerate(("Top", "Mid", "Bot")):
            for cx, col in enumerate("LMR"):
                new[f"{colour}_H_{row}_{col}"] = (h.cell(cx, ry), None)
        new[f"{colour}_H_Bot_M_Label"] = (hl.cell(1, 1), None)
        new[f"{colour}_H_Top_M_Frost"] = (h.cell(1, 0), snow(0))
        new[f"{colour}_H_Bot_M_Icicles"] = (h.cell(1, 2), Art().blit(icicles(16, 1)))
        for ry, row in enumerate(("Top", "Mid", "FaceA", "FaceB")):
            for cx, col in enumerate("LR"):
                new[f"{colour}_V_{row}_{col}"] = (vv.cell(cx, ry), None)
        new[f"{colour}_V_Mid_L_Frost"] = (vv.cell(0, 1), snow(1))
    deck, ice = A.deck(), A.ice(0)
    for name, p in (("Crate", crate()), ("IceBlock", ice_block()), ("Barrel", barrel()), ("Cone", cone())):
        new[name] = stand(p, deck)
        new[name + "_OnIce"] = stand(crate(True) if name == "Crate" else p, ice)
    new["FishBoxes"], new["WetSign"] = stand(fish_boxes(), deck), stand(wet_sign(), deck)
    new["Gate"] = stand(gate(), A.hazard())
    new["Console_On"], new["Console_Off"] = stand(console(True), deck), stand(console(False), deck)
    for m in defs:
        if m.label in new:
            m.bottom, m.top = new.pop(m.label)
    assert not new, f"no metatile called {sorted(new)}"
    return defs
