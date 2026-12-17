"""K2's mockups. usage: .venv/bin/python -B dev_scripts/kitakami/mockups.py   -> mockups/k2_*.png, touches nothing else"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import carmine as C
import stall as K
import sheet as Z
from core import ROOT, tsio
from PIL import Image

OUT = os.path.join(HERE, "mockups")
LOOK = C.look_b()


def person(im, frames, n, cx, cy, flip=False, pal=C.PAL):
    for y, r in enumerate(frames[n]):
        for x, c in enumerate(r[::-1] if flip else r):
            if c != "." and 0 <= cx * 16 + x < im.width and 0 <= cy * 16 - 8 + y < im.height:
                im.putpixel((cx * 16 + x, cy * 16 - 8 + y), pal[c])


def walk(frames, pal=C.PAL):
    im = Z.ground(20, 3)
    for k, (n, flip) in enumerate(((0, 0), (3, 0), (4, 0), (2, 0), (7, 0), (8, 0), (2, 1), (1, 0), (5, 0), (6, 0))):
        person(im, frames, n, 2 * k, 1, flip, pal)
    return im


def beside(frames):
    im = Z.ground(8, 3)
    for k, n in enumerate(("farmer_f.png", "lass.png", "woman_1.png", "hiker.png")):
        Z.npc(im, n, 2 * k if k < 2 else 2 * k + 1, 1)
    person(im, frames, 0, 4, 1); return im


def sprites():
    b = C.order(C.base())
    Z.board(os.path.join(OUT, "k2_1_carmine.png"), "Carmine, walking", "From misusin's base sprite. Facing down, left, right and up, with both steps of each",
            [("The base, by misusin", walk(b, C.TRUE)), ("A. Misusin's outline kept exactly, only the colours changed", walk(C.look_a())), ("B. Long hair, red underneath, as in your reference", walk(LOOK)),
             ("A, beside people in the town now", beside(C.look_a())), ("B, beside people in the town now", beside(LOOK))], 4, 1400)


def open_stall(f, vendor=True):
    b, t = f(); im = Z.ground(5, 6); Z.paste(im, b, 16, 16)
    if vendor:
        person(im, LOOK, 0, 2, 3)
    return Z.paste(im, t, 16, 16)


def stalls():
    cells = []
    for k, n, f in K.IDEAS:
        new, free, clash = K.new_tiles(f(), "pinestamp"); assert not clash, clash; cells.append(("%s. %s: %d new tiles" % (k, n, new), open_stall(f)))
    Z.board(os.path.join(OUT, "k2_2_stall.png"), "The mochi stall", "The market's own stand, roofs and counter. New: the mortar and the mochi. The town has %d tiles free" % free, cells, 5, 1400)


def place(spot):
    """the town on a market day, from the installed tiles; spot: None as it is today, "north" or "south" """
    import town_layouts as T
    t = T.town_b("market", farm=True)
    g = lambda x, y, m: t.g.__setitem__((x, y), (m,) + (T.FREE if m == T.G else T.BLOCK))  # noqa: E731
    if spot == "north":
        for x in (34, 35):
            for y in range(12, 16):
                g(x, y, T.G)
            g(x, 11, 0x1dc + x - 34)
    if spot == "south":
        for x in (36, 37):
            for y in range(17, 20):
                g(x, y, T.G)
    im = t.draw()
    if spot:
        y = {"north": 13, "south": 16}[spot]; b, f = K.planks(); Z.paste(im, b, 34 * 16, y * 16); person(im, LOOK, 0, 35, y + 2); Z.paste(im, f, 34 * 16, y * 16)
    return im.crop((25 * 16, 9 * 16, 42 * 16, 27 * 16))


def places():
    Z.board(os.path.join(OUT, "k2_3_where.png"), "Where the stall stands", "Market day, the east side of the green. The Mart is at the bottom right",
            [("Today", place(None)), ("1. By the top lane: two trees go", place("north")), ("2. Above the Mart: one tree goes", place("south"))], 2, 1700)


if __name__ == "__main__":
    for n in sys.argv[1:] or ("sprites", "stalls", "places"):
        globals()[n]()
