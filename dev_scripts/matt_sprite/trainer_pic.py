"""Matt's battle picture, made rugged from the vanilla Aqua Admin (aqua_admin_m.png). Mockup only: writes 01_trainer_pic.png here.

Every option keeps the vanilla picture's 64 x 64 frame, pose and palette order; slot 11 (a tan vanilla never uses) becomes stubble.
A: light (stubble, tired eyes, a worn bandana). B: A plus a plaster, frayed vest and bandana tails. C: B plus a scar,
a bandaged forearm, a patched shin, a ripped thigh and sun-faded blues.
V1, the first pass, had a stubble too pale to see, a rubbed-out logo that read as a P, a plaster that ran into his collar and a scar
lost in the skin; this file is V2: darker stubble, the logo kept, the plaster moved to the other cheek, a dark scar, a chest slash."""
import sys

from PIL import Image

import common as cm

SRC = cm.PICS + "aqua_admin_m.png"
STUBBLE = 11

# palette numbers in aqua_admin_m.png: 1-3 skin light to dark, 4 dark brown (outline, brows), 5-7 blue light to dark,
# 8 dark grey, 9 pale grey, 10/12/13 orange to dark red (mouth, gloves), 14 white, 15 black


def put(g, pts, v):
    for x, y in pts:
        g[y][x] = v


def stubble(g, heavy):
    # jaw sides, chin and upper lip; never over the outline (4) or the mouth
    put(g, [(32, 15), (33, 15), (27, 18), (28, 18), (32, 18), (28, 19), (29, 19), (30, 19), (31, 19), (32, 19)], STUBBLE)
    if heavy:
        put(g, [(25, 14), (26, 15), (33, 14), (34, 14), (26, 19), (27, 19)], STUBBLE)


def tired_eyes(g, heavy):
    # bags: the cheekbone highlight under each eye goes down a step; brows pulled lower over the whites
    put(g, [(26, 12), (27, 12), (31, 12), (32, 12)], 3 if heavy else 2)
    put(g, [(27, 10), (31, 10)], 4)


def worn_bandana(g):
    # a pixel of the logo rubbed off, and creases in the cloth over his right temple
    put(g, [(28, 4)], 9)
    put(g, [(33, 5), (34, 6), (24, 7)], 7)


def frayed_tails(g):
    # the knot's tails end in loose threads instead of clean points
    put(g, [(43, 4), (42, 7)], 0)
    put(g, [(43, 5), (41, 7)], 15)
    put(g, [(42, 5)], 8)


def plaster(g):
    # a plaster on his left cheek (viewer's right), white over pale grey
    put(g, [(33, 12), (34, 12)], 14)
    put(g, [(33, 13), (34, 13)], 9)


def frayed_vest(g):
    # notched hems on both vest panels and a hole worn through the right one
    put(g, [(22, 30)], 4)
    put(g, [(39, 30)], 0)
    put(g, [(38, 30)], 8)
    put(g, [(36, 31)], 3)
    put(g, [(37, 32)], 7)
    put(g, [(35, 23), (36, 23)], 3)
    put(g, [(35, 24)], 2)
    put(g, [(36, 24)], 3)


def scar(g):
    # through his right brow (viewer's left) and down the cheek
    put(g, [(26, 10)], 2)
    put(g, [(26, 13), (27, 14)], 4)


def chest_scar(g):
    # an old slash across the chest, in the skin's own shadow colour
    put(g, [(25, 21), (26, 22), (27, 23), (28, 23), (29, 24), (30, 25)], 3)


def bandaged_arm(g):
    # a wrap round his right forearm (viewer's left), the whole width of the arm
    put(g, [(17, 27), (18, 27), (19, 27), (17, 28), (18, 28), (19, 28)], 14)
    put(g, [(16, 27), (20, 27), (16, 28), (20, 28), (16, 29), (17, 29), (18, 29), (19, 29), (20, 29)], 9)


def patched_shin(g):
    for y in range(50, 54):
        for x in range(16, 20):
            g[y][x] = 6
    put(g, [(16, 50), (17, 50), (18, 50), (19, 50)], 5)
    put(g, [(16, 52), (19, 51), (17, 53)], 8)


def ripped_thigh(g):
    # a rip across the left thigh showing the knee: dark edge on top, skin, then the torn lip
    put(g, [(35, 43), (36, 43), (37, 43), (38, 43)], 7)
    put(g, [(35, 44), (36, 44), (37, 44)], 2)
    put(g, [(38, 44)], 3)
    put(g, [(36, 45), (37, 45)], 3)
    put(g, [(35, 45), (38, 45)], 7)


FADED = {5: (131, 164, 197), 6: (90, 123, 172), 7: (65, 82, 123)}


def option(v):
    im = Image.open(SRC)
    g, pal = cm.grid(im), cm.pal_of(im)
    pal[STUBBLE] = (156, 115, 106)
    if v == "vanilla":
        return g, cm.pal_of(im)
    stubble(g, v != "A")
    tired_eyes(g, v != "A")
    worn_bandana(g)
    if v in "BC":
        frayed_tails(g)
        plaster(g)
        frayed_vest(g)
    if v == "C":
        scar(g)
        chest_scar(g)
        bandaged_arm(g)
        patched_shin(g)
        ripped_thigh(g)
        for k, c in FADED.items():
            pal[k] = c
    return g, pal


def main():
    panels = []
    for v, label in (("vanilla", "Vanilla Aqua Admin"), ("A", "A: light"), ("B", "B: medium"), ("C", "C: heavy")):
        g, pal = option(v)
        assert len(cm.used(g)) <= 16 and max(cm.used(g)) <= 15
        panels.append((label, cm.paint(g, pal)))
    cm.sheet("01_trainer_pic.png", "Matt, battle picture: vanilla, then A, B, C (3x)", panels, 3, notes=(
        "64 x 64, vanilla's own 16-colour palette, slot 0 transparent. Slot 11 (unused in vanilla) becomes the stubble colour; C also fades the three blues.",
        "A: stubble, tired eyes, creased bandana.  B: + plaster, frayed bandana tails and vest hems, a hole worn in the vest.",
        "C: + scar through the brow, slash across the chest, bandaged forearm, patched shin, ripped thigh, sun-faded blues."))


if __name__ == "__main__":
    sys.exit(main())
