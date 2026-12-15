"""Faber Gym option A, depth pass: the ring and the heavy bags redrawn in 3/4 view.  -> mockups/04_depth_pass.png, 05_room_v2.png

What changed from mockups.py (kept as the "before"):
  ring   the plan is the whole ring (apron included) with its corners cut 3 px, so the skirt shows a lit bevel each side and
         a darker front; skirt folds every 8 px; apron band outside the ropes; canvas flat cream (no checker) with the
         ropes' shadow along its back and left edges; matte steel posts standing on the apron with tall corner pads on their
         inner side (red and blue diagonally opposite, white neutrals); 2 px ropes on all four sides; wooden steps at the
         front middle and a gap in the front ropes, which a script closes behind you (state "closed"); a floor shadow
         down and to the right.
  bag    wider (a player's width), hangs at knee height so its shadow sits under it, rounded bottom, a darker top cap you see
         from above, two straps, a swivel and chain.
Colours: Norman's palettes only, plus his floor's own shade steps for shadows.
"""
import os
import sys

from PIL import Image

import mockups as M

depth = M.depth
OUT = M.OUT
P6, P7 = M.P6, M.P7
INK, SLATE, MIST, WHITE, GREY = M.INK, M.SLATE, M.MIST, M.WHITE, M.GREY
CREAM, CANVAS = M.CREAM, M.CANVAS
RED, BLUE = M.RED, M.BLUE
WOOD = [P6[8], P6[7], P6[6], P6[5]]                    # Norman's plank colours, lit to dark
# the floor in shade: each plank colour one step darker (floor shadows)
SHADE = {P6[9]: P6[8], P6[8]: P6[7], P6[7]: P6[6], P6[6]: P6[5], P6[10]: P6[7], P6[5]: P6[5]}
H = 8                                                   # canvas height above the floor
BAG_EDGE = (106, 57, 41)                                # the bag's outline: one step darker than its darkest band (vanilla)


class Layer(M.Layer):
    """a drawing layer that also records floor shadow"""

    def __init__(self, w, h):
        super().__init__(w, h)
        self.shadow = set()


def ring(w, h, x0, y0, x1, y1, state="open", corners=("red", "white", "white", "blue"), dither=False):
    """cells x0..x1, y0..y1. Returns (back layer, front layer): the front one holds what draws over people in the ring"""
    back, front = Layer(w, h), Layer(w, h)
    px0, px1, py0, py1 = x0 * 16 + 1, x1 * 16 + 14, y0 * 16 + 12, y1 * 16 + 13
    plan = depth.chamfer(px0, px1, py0, py1, 3)
    rx0, rx1, ry0, ry1 = px0 + 6, px1 - 6, py0 + 4, py1 - 4          # the rope square
    cx = (x0 + x1) // 2
    gap = range(cx * 16 + 3, cx * 16 + 13) if state == "open" else range(0)

    def top(x, y):
        if not (rx0 <= x <= rx1 and ry0 <= y <= ry1):
            edge = min(x - px0, px1 - x, y - py0, py1 - y)
            return BLUE[1] if edge < 1 else BLUE[0]                 # apron, with a darker rim
        if x <= rx0 + 2 or y <= ry0 + 2:
            return CANVAS                                           # the ropes' shadow
        mx, my = (rx0 + rx1) / 2, (ry0 + ry1) / 2
        d = ((x - mx) ** 2 + ((y - my) * 1.25) ** 2) ** .5                 # a faint circle in the middle of the canvas
        if 13 <= d < 15:
            return CANVAS
        if dither:
            v = .5 * (x - rx0) / (rx1 - rx0) + .5 * (y - ry0) / (ry1 - ry0)
            return depth.ramp(v, x, y, [CREAM, CANVAS], (.66,), .16)
        return CREAM

    def skirt(x, z, face):
        if z < 2:
            return INK
        if face in "lr":
            return BLUE[0] if face == "l" else BLUE[1]
        if z == H - 1:
            return BLUE[0]                                          # the lip where the apron turns over
        return BLUE[1]

    def draw(layer, only_front):
        st = depth.Stage(layer, 0)
        if not only_front:
            st.block(plan, 0, H, top, skirt)
            layer.shadow |= {(x + 3, y + 1) for x, y in plan} | {(x + 1, y + 3) for x, y in plan}
            if state == "open":                                     # wooden steps up to the gap
                for k, (dz, dy) in enumerate(((H - 3, 3), (H - 6, 6))):
                    st.block({(x, y) for x in range(cx * 16 + 2, cx * 16 + 14) for y in range(py1 + 1, py1 + 1 + dy)},
                             0, dz, WOOD[0], lambda x, z, f: WOOD[3] if z < 1 else WOOD[1] if f == "f" else WOOD[2])
                layer.shadow |= {(x + 2, y) for x in range(cx * 16 + 2, cx * 16 + 14) for y in range(py1 + 1, py1 + 8)}
        posts = [(rx0, ry0), (rx1, ry0), (rx0, ry1), (rx1, ry1)]
        for i, (x, y) in enumerate(posts):
            if only_front and i < 2:
                continue
            col = {"red": RED, "blue": BLUE, "white": [WHITE, MIST, GREY]}[corners[i]]
            # matte steel post, wrapped in its corner's pad from the bottom rope to the top one
            depth.turned(st, x, y, [1.8] * 4 + [2.8] * 22 + [1.8] * 3, H, [MIST, GREY, SLATE],
                         paint=lambda px, py, z, k, c=col: c[min(k, 2)] if H + 4 <= z < H + 26 else None)
        ropes = [(H + 21, RED), (H + 15, [WHITE, MIST]), (H + 9, BLUE)]
        for z, c in ropes:
            for x in range(rx0 + 1, rx1):
                for y in ((ry1,) if only_front else (ry0, ry1)):
                    if y == ry1 and x in gap:
                        continue
                    st.dot(x, y, z, c[0])
                    st.dot(x, y, z - 1, c[1])
            if not only_front:
                for y in range(ry0 + 1, ry1):
                    for x in (rx0, rx1):
                        st.dot(x, y, z, c[0])
                        st.dot(x + (1 if x == rx0 else -1), y, z, c[1])
    draw(back, False)
    draw(front, True)
    return back, front


def heavy_bag(layer, cx, cy, simple=True):
    """the depth-pass bag: rounded bottom, a top cap seen from above, two straps, a swivel and chain, at knee height.
    simple: the same shape in three flat bands (lit left, main, dark right) instead of the turned ramp's many shades,
    with a 1 px outline darker than any of them"""
    x, y = cx * 16 + 8, cy * 16 + 10
    layer.shadow |= {(x + i + 1, y + j) for i in range(-5, 7) for j in range(-1, 3) if (i - 1) ** 2 / 36 + j ** 2 / 4 <= 1}
    body = M.Layer(layer.im.width, layer.im.height)                 # the bag alone, so its silhouette can be outlined
    prof = [3.6, 4.8, 5.4] + [5.6] * 15 + [5.2, 4.4]

    def paint(px, py, z, i):
        if simple:
            band = 0 if px - x < -2 else 2 if px - x >= 3 else 1
            if z in (10, 22):
                return [GREY, GREY, SLATE][band]
            if z >= 25:
                return RED[2]                                       # the top cap, one darker leather
            return RED[band]
        if z in (10, 22):                                           # straps
            return [MIST, GREY, SLATE, SLATE][min(i, 3)]
        if z >= 25:                                                 # the top cap, darker leather
            return [RED[1], RED[2], RED[2], INK][min(i, 3)]
        return None
    depth.turned(depth.Stage(body, 0), x, y, prof, 6, RED + [P6[5]], paint=paint)
    if simple:
        px = body.px
        inside = {(i, j) for i in range(x - 8, x + 9) for j in range(y - 40, y + 4)
                  if 0 <= i < body.im.width and 0 <= j < body.im.height and px[i, j][3]}
        for i, j in inside:
            if any((i + a, j + b) not in inside for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                px[i, j] = BAG_EDGE + (255,)
    layer.im.alpha_composite(body.im)
    st = depth.Stage(layer, 0)
    for z in range(31, 44):                                         # chain
        st.dot(x, y, z, GREY if z % 3 else SLATE)
    for z in (29, 30):                                              # swivel
        st.dot(x - 1, y, z, SLATE)
        st.dot(x + 1, y, z, SLATE)


def shade(im, layers):
    """darken the floor under every layer's shadow, one step, once"""
    px = im.load()
    cells = set().union(*(l.shadow for l in layers))
    for x, y in cells:
        if 0 <= x < im.width and 0 <= y < im.height:
            c = px[x, y][:3]
            px[x, y] = SHADE.get(c, c)


sys.path.insert(0, os.path.join(M.ROOT, "dev_scripts", "station_dungeon"))
GLYPHS = [  # the made-up Pokemon-style script, as in dev_scripts/station_dungeon/round2.py
    ["111", "1..", "11.", "..1", "11."], ["1.1", "1.1", "111", "..1", "..1"],
    ["111", "..1", ".1.", "1..", "1.1"], ["11.", "1.1", "111", "1..", "1.."],
    [".1.", "1.1", "1.1", ".11", "..1"], ["1..", "11.", "1.1", "1.1", "111"],
]


def plaque(im, x):
    """repaint the white panel of Norman's plaque (cells x..x+2, row 0) with a line of the made-up script"""
    px = im.load()
    ox = x * 16
    field = [(i, j) for i in range(ox, ox + 48) for j in range(0, 16) if px[i, j] == WHITE]
    x0, x1 = min(i for i, _ in field), max(i for i, _ in field)
    y0, y1 = min(j for _, j in field), max(j for _, j in field)
    text = [px[i, j] for i in range(x0, x1 + 1) for j in range(y0, y1 + 1) if px[i, j] not in (WHITE, P7[12])]
    ink = min(set(text), key=sum) if text else SLATE
    for i in range(x0, x1 + 1):
        for j in range(y0, y1 + 1):
            if px[i, j] != P7[12] and px[i, j - 1] != P7[12]:      # keep the orange mark in the corner
                px[i, j] = WHITE
    gx = x0 + 2
    top = y0 + max(0, (y1 - y0 + 1 - 6) // 2)
    for g in (0, 3, 1, 5, 2, 4):
        if gx + 3 > x1 - 4:
            break
        for r, line in enumerate(GLYPHS[g]):
            for c, ch in enumerate(line):
                if ch == "1":
                    px[gx + c, top + r] = ink
        if top + 5 <= y1:                                           # the script's baseline ticks, as on the station signs
            px[gx, top + 5] = px[gx + 2, top + 5] = GREY
        gx += 4


GUIDE_AT = (7, 11)                                  # the Gym Guide, ringside in front of the ring


def option_a(step=0, state="closed", dither=False, player=None):
    g = M.shell(M.AW, M.AH, windows=(2, 11), plaque=6)
    M.mat(g, "orange", 4, 12)
    im = M.render(g)
    plaque(im, 6)
    M.door_mat(im, 7)
    back, front = ring(im.width, im.height, *M.A_RING, state=state, dither=dither)
    bags = Layer(im.width, im.height)
    for y in (4, 7, 10):
        heavy_bag(bags, 13, y)
    shade(im, [back, bags])
    folk = [("gym_guy", *GUIDE_AT, "down")]
    for i, (fx, fy) in enumerate([(1, 5), (1, 7), (1, 9)]):
        if step <= i:
            folk.append((M.FIGHTERS[i], fx, fy, "right"))
    if step == 0:
        folk += [(M.MERU, 7, 3, "down"), (M.PLAYER, *(player or (7, 12, "up")))]
    elif step <= 3:
        folk += [(M.MERU, 7, 3, "down"), (M.PLAYER, 6, 9, "up"), (M.FIGHTERS[step - 1], 8, 7, "down")]
    else:
        folk += [(M.MERU, 7, 6, "down"), (M.PLAYER, 7, 9, "up")]
    return M.stage(im, [back, bags], folk, [front])


def alone(kind, which):
    """one piece on Norman's floor with the player beside or in it, for the before/after sheet"""
    w, h = (9, 9) if kind == "ring" else (3, 4)
    g = [[M.FLOOR] * w for _ in range(h)]
    im = M.render(g)
    if kind == "ring":
        if which == "before":
            b, f = M.ring(im.width, im.height, 1, 2, 7, 7)
            return M.stage(im, [b], [(M.PLAYER, 3, 6, "up")], [f])
        b, f = ring(im.width, im.height, 1, 2, 7, 7, state="closed", dither=which == "dither")
        shade(im, [b])
        return M.stage(im, [b], [(M.PLAYER, 3, 6, "up")], [f])
    if which == "before":
        l = M.Layer(im.width, im.height)
        M.heavy_bag(l, 1, 2)
        return M.stage(im, [l], [(M.PLAYER, 2, 3, "left")])
    l = Layer(im.width, im.height)
    heavy_bag(l, 1, 2, simple=which != "turned")
    shade(im, [l])
    return M.stage(im, [l], [(M.PLAYER, 2, 3, "left")])


def report():
    """tiles for the new pieces: the ring in both states (open adds the steps and the gap) and one bag"""
    tiles, colours = set(), set()
    for lay in [ring(16 * 7, 16 * 7, 0, 0, 6, 5, "closed")[k] for k in (0, 1)] + ["bag"]:
        if lay == "bag":
            lay = Layer(16, 48)
            heavy_bag(lay, 0, 2)
        im = lay.im
        for ty in range(0, im.height, 8):
            for tx in range(0, im.width, 8):
                t = im.crop((tx, ty, tx + 8, ty + 8))
                if not any(t.tobytes()[3::4]):
                    continue
                vs = [t, t.transpose(0), t.transpose(1), t.transpose(0).transpose(1)]
                tiles.add(min(v.tobytes() for v in vs))
                colours |= {c[:3] for c in t.get_flattened_data() if c[3]} if hasattr(t, "get_flattened_data") else \
                    {c[:3] for c in t.getdata() if c[3]}
    print("depth pass: about %d tiles before merging with the floor, %d colours" % (len(tiles), len(colours)))


# ------------------------------------------------------------------ the way in, at game scale
VIEW = (0, 3 * 16, 240, 3 * 16 + 160)                # one screen: the ring and the Guide


def textbox(im, lines, yesno=False):
    """a Gen 3 style message window across the bottom of the screen, and the YES/NO box above it on the right"""
    d = M.ImageDraw.Draw(im)
    f = M.font(11)

    def window(x0, y0, x1, y1):
        d.rectangle((x0, y0, x1, y1), fill=(65, 74, 106))
        d.rectangle((x0 + 1, y0 + 1, x1 - 1, y1 - 1), fill=(189, 205, 230))
        d.rectangle((x0 + 3, y0 + 3, x1 - 3, y1 - 3), fill=WHITE)
    window(2, 118, 237, 157)
    for i, s in enumerate(lines):
        d.text((10, 123 + i * 15), s, font=f, fill=(98, 98, 123))
    if yesno:
        window(176, 78, 237, 115)
        d.text((194, 84), "YES", font=f, fill=(98, 98, 123))
        d.text((194, 99), "NO", font=f, fill=(98, 98, 123))
        d.polygon([(184, 86), (184, 94), (189, 90)], fill=(98, 98, 123))
    return im


def fade(im, k):
    return Image.blend(im, Image.new("RGB", im.size, (0, 0, 0)), k)


def sequence():
    talk = option_a(0).crop(VIEW)
    ask = textbox(talk.copy(), ["Three fighters, back to back. No healing", "and no items between rounds. Step in?"], True)
    first = option_a(0).crop(VIEW)
    textbox(first, ["Hey, Challenger! Meru only fights those who", "make it through three rounds in his ring."])
    inside = option_a(1).crop(VIEW)
    M.sheet("06_way_in.png", "Option A: the Gym Guide sends you into the ring",
            "Talk to him ringside, say YES, the screen fades to black, you're placed in the ring, it fades back in and Round 1 "
            "starts. Each fighter climbs in in turn; after the Title Fight it fades out and you're back by the Guide.",
            [("1. Talk to the Guide", first), ("2. Yes / No", ask), ("3. Fade to black", fade(ask, .6)),
             ("4. Black: placed in the ring", fade(inside, 1)), ("5. Fade in, Round 1", inside)], 2)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    report()
    depth.sheet("Faber Gym, option A: depth pass on the new pieces",
                "Ring rebuilt from its footprint (cut corners, skirt, apron, pads, steps); bag at a player's width with a "
                "top cap and its shadow underneath. 3x.",
                [("The ring, always closed: the Gym Guide sends you in", [alone("ring", "before"), alone("ring", "after")]),
                 ("Heavy bag", [alone("bag", "before"), alone("bag", "after")]),
                 ("Heavy bag: the depth pass's shading / reshaded with three flat bands", [alone("bag", "turned"), alone("bag", "after")])],
                3, names=("BEFORE", "AFTER")).save(os.path.join(OUT, "04_depth_pass.png"))
    M.sheet("05_room_v2.png", "Option A with the depth pass",
            "The ring stays closed. The Gym Guide stands ringside; talk to him to be sent in.",
            [("Arriving", option_a(0, player=(7, 17, "up"))), ("Round 1", option_a(1)), ("Round 3", option_a(3)),
             ("Title Fight", option_a(4))], 2)
    sequence()
