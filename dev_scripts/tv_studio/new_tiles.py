"""The only new drawings in round 2: things vanilla has nothing for. Each has a first pass (V1) and a perspective, colour and
shading pass (V2, dev_scripts/tile_depth/depth.py). All are drawn in palettes the room already loads, as palette indices:

  monitor bank   64 x 32, wall-mounted in the gallery           Battle Dome palette 10 (its screens' colours)
  vision mixer   64 x 32, the gallery's desk                     Battle Dome palette 10
  studio light   16 x 32, a lamp on a stand                      Building primary palette 2 (the camera's greys and amber)
  gallery window 32 x 32, in the wall between gallery and studio Battle Dome palette 7 (the walls' own)

A drawing is an Art of palette indices (None is clear). tiles() cuts it into 8 x 8 tiles for the room.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth  # noqa: E402
from camera import Art  # noqa: E402

# Battle Dome palette 10
INK, GREY, PALE, WHITE, GOLD, BROWN, LGREEN, GREEN, DGREEN, SALMON, RED, LBLUE, BLUE, YELLOW, MIST = range(1, 16)
# Battle Dome palette 7 (walls, floors): 1 ink, 2 grey, 3 wall shade, 4 white, 5 wall, 6-8 mint, 9-11 blue-grey, 15 lamp
W_INK, W_GREY, W_SHADE, W_WHITE, W_WALL, M_DARK, M_MID, M_LIGHT, B_DARK, B_MID, B_LIGHT, W_LAMP = 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 15
# Building primary palette 2
G_INK, G_DARK, G_MD, G_MID, G_LIGHT, G_PALE, AMBER, CREAM = 2, 3, 4, 5, 6, 7, 14, 15


def rect(a, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            a.put(x, y, c)


def frame(a, x0, y0, x1, y1, c):
    for x in range(x0, x1 + 1):
        a.put(x, y0, c), a.put(x, y1, c)
    for y in range(y0, y1 + 1):
        a.put(x0, y, c), a.put(x1, y, c)


def pic(a, x, y, rows, key):
    for j, r in enumerate(rows):
        for i, ch in enumerate(r):
            if ch in key:
                a.put(x + i, y + j, key[ch])


def tiles(a):
    """{(col, row): 64 indices} with 0 for clear"""
    out = {}
    for ty in range(a.h // 8):
        for tx in range(a.w // 8):
            out[tx, ty] = tuple(a.px[ty * 8 + j][tx * 8 + i] or 0 for j in range(8) for i in range(8))
    return out


# ------------------------------------------------------------------ what the screens show (both passes share them)
def show(a, x, y, w, h, what):
    """a picture w x h inside a screen whose top left is (x, y)"""
    if what == "news":                       # the presenter at the desk in front of the blue set
        rect(a, x, y, x + w - 1, y + h - 1, BLUE)
        rect(a, x, y, x + w - 1, y + 1, LBLUE)
        cx = x + w // 2
        pic(a, cx - 3, y + h - 12, [" sss ", "sssss", "sssss", " sss ", "wwwww", "wwwww"],
            dict(s=SALMON, w=WHITE))
        rect(a, x, y + h - 6, x + w - 1, y + h - 1, BROWN)
        rect(a, x, y + h - 6, x + w - 1, y + h - 6, GOLD)
    elif what == "weather":                  # the map of Tosa: sea and a green island, a sun
        rect(a, x, y, x + w - 1, y + h - 1, LBLUE)
        pic(a, x + 1, y + 2, [" ggg  ", "gggggg", " gggg ", "  gg  "][:h - 2], dict(g=GREEN))
        a.put(x + w - 2, y + 1, YELLOW)
    elif what == "bars":                     # colour bars
        cols = (WHITE, YELLOW, MIST, GREEN, SALMON, RED, BLUE)
        for i in range(w):
            rect(a, x + i, y, x + i, y + h - 1, cols[i * len(cols) // w])
    elif what == "skitty":                   # Bura's Skitty in its sailor hat
        rect(a, x, y, x + w - 1, y + h - 1, MIST)
        pic(a, x + w // 2 - 3, y + h - 7, ["  ww  ", " wwww ", "s ss s", "ssssss", "ssssss", " ssss ", " s  s "][:h],
            dict(s=SALMON, w=WHITE))
    elif what == "green":                    # the weather presenter on the green screen
        rect(a, x, y, x + w - 1, y + h - 1, GREEN)
        pic(a, x + w // 2 - 1, y + h - 6, [" s ", "sss", "bbb", "bbb", "b b", "b b"][:h], dict(s=SALMON, b=BLUE))
    elif what == "chat":                     # the interview set: two chairs on the red rug
        rect(a, x, y, x + w - 1, y + h - 1, LBLUE)
        rect(a, x, y + h - 3, x + w - 1, y + h - 1, RED)
        pic(a, x + 1, y + h - 6, ["s  ", "rr ", "rr "], dict(s=SALMON, r=GOLD))
        pic(a, x + w - 3, y + h - 6, ["  s", " rr", " rr"], dict(s=SALMON, r=GOLD))
    elif what == "off":                      # no picture
        rect(a, x, y, x + w - 1, y + h - 1, INK)
        a.put(x + 1, y + 1, GREY)


SMALL = ("weather", "bars", "skitty", "green", "chat", "off")


# ------------------------------------------------------------------ monitor bank
def monitors_v1():
    """first pass: a flat panel, one dark frame round everything, flat screens"""
    a = Art(64, 32)
    rect(a, 0, 1, 63, 30, INK)
    rect(a, 2, 3, 27, 22, RED)
    show(a, 3, 4, 24, 18, "news")
    for i, what in enumerate(SMALL):
        x, y = 30 + (i % 3) * 11, 3 + (i // 3) * 10
        show(a, x, y, 10, 9, what)
    rect(a, 2, 25, 61, 28, GREY)
    for x in range(6, 62, 11):
        a.put(x, 26, GREEN)
    a.put(14, 26, RED)
    return a


def monitors_v2():
    """second pass: a rack set on the wall. Lit top and left, its top seen (3 px), coloured outline (ink right and
    bottom only), screens set back under a dark strip with one glint each, the programme monitor's red tally lamp on
    top, 2 px of wall shadow right and below in the wall's own shade"""
    a = Art(64, 32)
    rect(a, 2, 3, 63, 31, PALE)                                 # wall shadow, drawn first, then the rack over it
    rect(a, 0, 0, 61, 2, PALE)                                  # the rack's top face, seen from above
    rect(a, 0, 0, 61, 0, WHITE)
    rect(a, 0, 3, 61, 29, GREY)                                 # front
    for y in range(3, 30):
        a.put(0, y, PALE), a.put(61, y, INK)                    # lit left edge, dark right
    rect(a, 0, 29, 61, 29, INK)
    rect(a, 0, 3, 61, 3, PALE)                                  # where the top turns over
    # programme monitor: red bezel, screen set back under a dark strip
    rect(a, 2, 5, 27, 24, RED)
    rect(a, 3, 6, 26, 6, INK)
    show(a, 3, 7, 24, 17, "news")
    a.put(4, 8, WHITE)
    rect(a, 13, 1, 16, 2, RED)                                  # tally lamp on top
    a.put(13, 1, SALMON)
    for i, what in enumerate(SMALL):
        x, y = 30 + (i % 3) * 10, 5 + (i // 3) * 11
        rect(a, x - 1, y - 1, x + 9, y + 9, INK)
        rect(a, x, y, x + 8, y, INK)                            # set back
        show(a, x, y + 1, 9, 8, what)
        a.put(x, y + 1, WHITE) if what != "off" else None
    # little tally lights under each screen, the live one red
    for i in range(6):
        a.put(34 + (i % 3) * 10, 27, GREEN if i != 1 else RED)
    a.put(14, 27, RED)
    return a


# ------------------------------------------------------------------ vision mixer
def mixer_v1():
    """first pass: the desk drawn front on, a thin top with the buttons pasted on the front"""
    a = Art(64, 32)
    rect(a, 1, 12, 62, 29, GREY)
    frame(a, 1, 12, 62, 29, INK)
    rect(a, 2, 13, 61, 14, PALE)
    for row, c in enumerate((RED, GREEN, YELLOW, WHITE)):
        for x in range(5, 50, 4):
            a.put(x, 17 + row * 2, c)
    rect(a, 54, 16, 56, 26, INK)
    rect(a, 53, 18, 57, 19, WHITE)
    rect(a, 8, 4, 55, 11, INK)
    for i, c in enumerate((BLUE, GREEN, LBLUE, BLUE)):
        rect(a, 10 + i * 12, 5, 19 + i * 12, 10, c)
    return a


def mixer_v2():
    """second pass: built as solids (depth.Stage). A deep console: its whole top seen from above with rows of buttons
    (each with a 1 px shadow), the T-bar standing up from it, a riser at the back with four preview screens facing
    the crew (and the camera), front face below the lip, lit left, dark right"""
    a = Art(64, 32)
    st = depth.Stage(a, 29)
    desk = depth.chamfer(1, 62, -15, 0, 2)
    st.block(desk, 0, 7, lambda x, y: WHITE if y == 0 else PALE if x < 40 else PALE,
             lambda x, z, f: {"l": PALE, "f": GREY, "r": INK}[f])
    # the riser at the back, its preview screens facing you
    riser = depth.chamfer(5, 58, -15, -13, 1)
    st.block(riser, 7, 14, lambda x, y: WHITE if y == -13 else PALE,
             lambda x, z, f: {"l": PALE, "f": GREY, "r": INK}[f])
    for i, c in enumerate((BLUE, GREEN, LBLUE, RED)):
        x0 = 8 + i * 13
        for x in range(x0, x0 + 10):
            for z in range(8, 13):
                st.dot(x, -13, z, INK if z == 12 else c)
        st.dot(x0 + 1, -13, 11, WHITE)
    # buttons: four rows across the top, each a lit dot with its shadow on the desk
    for row, c in enumerate((RED, GREEN, YELLOW, MIST)):
        y = -10 + row * 2
        for x in range(5, 47, 3):
            st.dot(x, y, 7, c)
            st.dot(x + 1, y + 1, 7, GREY)
    # T-bar: a slot in the top and a lever standing up out of it
    for y in range(-10, -2):
        st.dot(52, y, 7, INK), st.dot(53, y, 7, GREY)
    for z in range(8, 12):
        st.dot(52, -6, z, GREY if z < 11 else WHITE), st.dot(53, -6, z, INK if z < 11 else PALE)
    st.dot(51, -6, 11, WHITE), st.dot(54, -6, 11, GREY)
    depth.sel_out(a, {PALE: GREY, GREY: INK, WHITE: PALE}, {GREY: PALE}, thin=2)
    return a


def mixer_shadow():
    """where the desk shades the floor (right and below), as a mask in the same 64 x 32 frame"""
    return {(x, y) for x, y in depth.ground_shadow(1, 28, 62, 29, reach=2) if 0 <= x < 64 and 0 <= y < 32}


# ------------------------------------------------------------------ studio light on a stand
def light_v1():
    """first pass: a box lamp on a pole, face on"""
    a = Art(16, 32)
    rect(a, 3, 3, 12, 11, G_MID)
    frame(a, 3, 3, 12, 11, G_INK)
    rect(a, 5, 5, 10, 9, CREAM)
    rect(a, 7, 12, 8, 26, G_MID)
    for i in range(4):
        a.put(7 - i, 27 + i, G_INK), a.put(8 + i, 27 + i, G_INK)
    return a


def light_v2(face=1):
    """second pass: a fresnel on a stand, built as solids. The lamp body is a tube lying level and pointing at the set
    (face 1 = east; mirrored for west), barn doors open round its front, the lens glowing amber; a round pole, and a
    three-legged stand whose feet are seen from above"""
    a = Art(16, 32)
    st = depth.Stage(a, 29)
    cx = 7
    for dx, dy in ((-5, 1), (5, 1), (0, -3)):                   # tripod legs from the column's foot to three feet
        for k in range(6):
            st.dot(round(cx + dx * k / 5), round(dy * k / 5), 4 - round(4 * k / 5), G_DARK if dx >= 0 else G_MD)
        st.dot(cx + dx, dy, 0, G_INK)
    depth.turned(st, cx, 0, [1.2] * 17, 4, [G_LIGHT, G_MID, G_MD, G_DARK], squash=.6)
    depth.turned(st, cx, 0, [1.8, 1.8], 20, [G_PALE, G_MID, G_MD, G_DARK], squash=.6)  # yoke
    depth.tube(st, cx - 4, 0, 24, 0, 6, 3.6, [G_PALE, G_LIGHT, G_MID, G_MD, G_DARK])   # lamp body
    for z in range(19, 30):                                     # lens at the front, glowing
        if abs(z - 24) <= 3:
            st.dot(cx + 3, 1, z, AMBER if abs(z - 24) <= 2 else CREAM)
    for z in (20, 28):                                          # barn doors, opened out
        st.dot(cx + 4, 1, z + (1 if z > 24 else -1), G_MD), st.dot(cx + 5, 1, z + (2 if z > 24 else -2), G_DARK)
    for y in (-1, 3):
        st.dot(cx + 4, y, 24, G_MD)
    depth.sel_out(a, {G_PALE: G_MD, G_LIGHT: G_MD, G_MID: G_DARK, G_MD: G_INK}, {G_MID: G_LIGHT}, thin=1)
    if face < 0:
        a.px = [r[::-1] for r in a.px]
    return a


# ------------------------------------------------------------------ the gallery's window onto the studio
def window_v1():
    """first pass: a framed pane of glass"""
    a = Art(32, 32)
    rect(a, 1, 4, 30, 27, W_GREY)
    rect(a, 3, 6, 28, 25, B_LIGHT)
    for k in range(6):
        a.put(8 + k, 8 + k, W_WHITE), a.put(18 + k, 8 + k, W_WHITE)
    return a


def window_v2():
    """second pass: the opening is set back in the wall. Lit frame top and left, dark strip under the top frame, the
    studio seen through the glass (its lamp strip, its mint floor, a camera's dark shape), two glints, and a sill seen
    from above, its white lip catching the light"""
    a = Art(32, 32)
    rect(a, 0, 2, 31, 28, W_GREY)                               # frame
    rect(a, 0, 2, 31, 2, W_WHITE), rect(a, 0, 2, 0, 28, W_WHITE)
    rect(a, 31, 3, 31, 28, W_INK)
    rect(a, 2, 4, 29, 24, B_LIGHT)                              # the glass
    rect(a, 2, 4, 29, 5, W_INK)                                 # set back under the top frame
    rect(a, 2, 6, 29, 7, B_MID)
    for x in range(3, 29, 4):                                   # the studio's lamps, beyond
        a.put(x, 6, W_LAMP), a.put(x + 1, 6, W_LAMP)
    rect(a, 2, 19, 29, 24, M_LIGHT)                             # its floor
    rect(a, 2, 19, 29, 19, M_MID)
    pic(a, 20, 13, [" ii ", "iiii", " ii ", " ii ", "iiii", "i  i"], dict(i=B_DARK))   # a camera's back, dark
    pic(a, 7, 14, [" g ", "ggg", "ggg", " g ", " g "], dict(g=M_DARK))                # a light stand
    for k in range(5):
        a.put(5 + k, 16 - k, W_WHITE), a.put(6 + k, 16 - k, B_LIGHT)
        a.put(14 + k, 13 - k, W_WHITE)
    rect(a, 2, 4, 2, 24, W_SHADE)
    rect(a, 1, 25, 30, 27, W_SHADE)                             # sill seen from above
    rect(a, 1, 25, 30, 25, W_WHITE)
    rect(a, 2, 29, 31, 29, W_SHADE)                             # its shadow on the wall
    return a


PIECES = [("monitor bank", monitors_v1, monitors_v2, "dome10"), ("vision mixer", mixer_v1, mixer_v2, "dome10"),
          ("studio light", light_v1, light_v2, "bld2"), ("gallery window", window_v1, window_v2, "dome7")]
