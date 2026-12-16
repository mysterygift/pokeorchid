"""Wind turbines as map tiles, small, medium and big, for the Power Plant map (the small one for the Gym too).

Solids seen the game's way (screen row = plan y - height): a tapered mast, a nacelle whose roof shows, a hub and three blades in a
disc facing the camera. Four frames, 30 degrees apart, make a full loop, because three blades look the same again after 120.
On land they stand on a concrete pad, at sea on a yellow pile with a platform. Colours: General palettes 1 (white, greys, reds)
and 4 (yellow, sea) only, so they need no palette of their own on any map that uses gTileset_General."""
import math
import os

import kit
from kit import CORAL, GREY, HAZE, MIST, NAVY, PALE, RED, SLATE, T, WHITE, Board, Sheet, a4, meta, person

from PIL import Image, ImageDraw

BRICK = (222, 106, 98)
YEL, YEL_D, INK, SEA, SEA_D = (248, 208, 48), (200, 144, 24), (40, 40, 48), (82, 106, 213), (57, 82, 156)
SIZE = {
    "small": dict(w=3, h=5, mast=42, blade=22, r0=3.2, r1=2.2, pad=8, hub=3),
                                                   # cells wide, cells high, mast height, blade, mast radius foot and top, pad half width
    "medium": dict(w=5, h=8, mast=70, blade=37, r0=5.0, r1=3.2, pad=13, hub=4),
    "big": dict(w=9, h=14, mast=128, blade=68, r0=8.6, r1=5.2, pad=22, hub=7),
}
FRAMES = 4


def draw(size, frame=0, sea=False, rotor=True):
    z = SIZE[size]
    W, H = z["w"] * T, z["h"] * T
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    p = im.load()
    cx, gy = W // 2, H - dict(small=6, medium=9, big=14)[size]   # the mast's axis meets the ground here
    big = size == "big"

    def dot(x, y, c):
        if 0 <= x < W and 0 <= y < H:
            p[x, y] = a4(c)
    base = 0
    if sea:                                                # yellow pile, a platform with a rail, and its ring of foam
        r, top = z["r0"] + 1.5, 14 if big else 9
        for x in range(int(-r - 4), int(r + 5)):
            for y in range(-3, 4):
                if (x / (r + 4)) ** 2 + (y / 3.4) ** 2 <= 1:
                    dot(cx + x, gy + y + 2, (222, 230, 238) if (x / (r + 4)) ** 2 + (y / 3.4) ** 2 > .55 else SEA_D)
        for k in range(top + 1):
            for x in range(int(-r), int(r + 1)):
                dip = int(round(math.sqrt(max(0, 1 - (x / (r + .5)) ** 2)) * r * .32))
                c = YEL if x < r * .35 else YEL_D
                dot(cx + x, gy - k + dip, c if abs(x) < r - .6 else INK if x > 0 else YEL_D)
        pr = r + (6 if big else 4)                         # the platform, seen from above
        for y in range(-int(pr * .42) - 1, int(pr * .42) + 2):
            for x in range(-int(pr) - 1, int(pr) + 2):
                q = (x / pr) ** 2 + (y / (pr * .42)) ** 2
                if q <= 1:
                    dot(cx + x, gy - top + y, MIST if q < .72 else GREY)
                    low = (x / pr) ** 2 + ((y + 1) / (pr * .42)) ** 2 > 1
                    if low:
                        for k in (1, 2, 3):
                            dot(cx + x, gy - top + y + k, YEL if k < 3 else INK)
        base = top
    else:                                                  # concrete pad
        pr, ph = z["pad"], 5 if big else 4
        for y in range(-int(pr * .46) - 1, int(pr * .46) + 2):
            for x in range(-int(pr) - 1, int(pr) + 2):
                q = (x / pr) ** 2 + (y / (pr * .46)) ** 2
                if q <= 1:
                    dot(cx + x, gy - ph + y, (PALE if x + 2 * y < -pr * .5 else MIST) if q < .86 else HAZE)
                    if (x / pr) ** 2 + ((y + 1) / (pr * .46)) ** 2 > 1:
                        for k in range(1, ph + 1):
                            dot(cx + x, gy - ph + y + k, NAVY if k == ph else GREY if x < pr * .3 else SLATE)
        base = ph
    mast = z["mast"]
    for k in range(base, mast):                            # the mast, lit from the left
        r = z["r0"] + (z["r1"] - z["r0"]) * (k - base) / (mast - base)
        n = int(math.floor(r))
        for x in range(-n, n + 1):
            v = x / r
            dip = int(round(math.sqrt(max(0, 1 - v * v)) * r * .3)) if k < base + 3 else int(round(z["r0"] * .3)) if k < base + 4 else 0
            c = GREY if x == -n else NAVY if x == n else WHITE if v < -.25 else PALE if v < .25 else MIST if v < .55 else HAZE
            dot(cx + x, gy - k + (dip if k < base + 4 else 0), c)
    joints = [.34, .67] if big else [.5]
    for j in joints:                                       # section joints: rings that sag in front
        k = int(base + (mast - base) * j)
        r = z["r0"] + (z["r1"] - z["r0"]) * j
        for x in range(-int(r) + 1, int(r)):
            dot(cx + x, gy - k + int(round(math.sqrt(max(0, 1 - (x / r) ** 2)) * r * .3)), HAZE if x < r * .4 else GREY)
    if not sea:                                            # a door at the foot, with steps on the big one
        dw, dh = (7, 13) if big else (5, 8) if size == "medium" else (3, 5)
        for y in range(dh):
            for x in range(dw):
                edge = x in (0, dw - 1) or y == 0
                dot(cx - dw // 2 + x, gy - base - dh + y + (3 if big else 2), SLATE if edge else HAZE if x < dw - 2 else GREY)
        dot(cx + dw // 2 - 2, gy - base - dh // 2 + 2, NAVY)
        if big:
            for k, c in enumerate((PALE, GREY, MIST, SLATE)):
                for x in range(-5, 6):
                    dot(cx + x, gy - base + 3 + k, c)
    else:                                                  # the rail round the platform, over the mast's foot
        pr = z["r0"] + 1.5 + (6 if big else 4)
        rh = 6 if big else 4
        for x in range(-int(pr), int(pr) + 1):
            y = int(round(math.sqrt(max(0, 1 - (x / pr) ** 2)) * pr * .42))
            dot(cx + x, gy - base + y - rh, YEL)
            if (x + int(pr)) % (5 if big else 4) == 0 or abs(x) == int(pr):
                for k in range(rh):
                    dot(cx + x, gy - base + y - k, YEL_D)
    # nacelle: its roof runs back from the hub, so it shows above the hub
    hy, hb = gy - mast - (5 if big else 3), z["hub"]
    nw, nl, nh = (7, 13, 9) if big else (4, 7, 6)
    for y in range(-nl, nh):
        for x in range(-nw, nw + 1):
            if abs(x) == nw and y in (-nl, nh - 1):
                continue
            edge = GREY if x == -nw or y == -nl else NAVY if x == nw or y == nh - 1 else None
            c = edge or ((WHITE if x < nw * .4 else PALE) if y < 0 else (PALE if x < nw * .3 else MIST if x < nw * .7 else HAZE))
            dot(cx + x, hy + y, c)
    for x in range(-nw + 1, nw):
        dot(cx + x, hy - 1, MIST)
    if big:                                                # a vent and the red lamp
        for x in range(-3, 4):
            dot(cx + x, hy - 8, HAZE), dot(cx + x, hy - 6, HAZE)
        dot(cx, hy - nl - 1, BRICK), dot(cx + 1, hy - nl - 1, RED), dot(cx, hy - nl, RED), dot(cx + 1, hy - nl, RED)
    if not rotor:
        return im
    # blades: root, widest at a quarter of the way, tapering to a red tip
    L = z["blade"]
    over = {}
    for b in range(3):
        a = math.radians(-90 + 12 + frame * 30 + b * 120)
        u, v = math.cos(a), math.sin(a)
        for Y in range(hy - L - 2, hy + L + 3):
            for X in range(cx - L - 2, cx + L + 3):
                dx, dy = X - cx, Y - hy
                q, s = dx * u + dy * v, -dx * v + dy * u   # along the blade, and across it (positive behind)
                if q < hb - 1 or q > L:
                    continue
                f = q / L
                chord = (L * .050 + (L * .075) * min(1, (f - .06) / .2)) if f < .26 else L * .125 * (1 - (f - .26) / .74) + 1.0
                lead, trail = -chord * .36, chord * .64
                if lead <= s <= trail:
                    t = (s - lead) / (trail - lead)
                    tip = f > .84 or (big and .66 < f < .74)
                    lit = -v * .5 - u * .5 + (.5 - t) * 1.2      # the side turned to the top left is the lit one
                    c = (CORAL if t < .5 else BRICK if t < .8 else RED) if tip else (WHITE if t < .45 else PALE if t < .72 else MIST)
                    if t > .72 and chord > 4 and not tip:
                        c = HAZE if u > 0 or v > 0 else MIST
                    over[X, Y] = c
    edge = {}
    for (x, y) in over:
        for i, j in ((-1, 0), (0, -1), (1, 0), (0, 1)):
            if (x + i, y + j) not in over:
                k = (x + i, y + j)
                edge[k] = max(edge.get(k, 0), 1 if i + j > 0 else 0)
    for (x, y), k in edge.items():
        dot(x, y, SLATE if k else GREY)
    for (x, y), c in over.items():
        dot(x, y, c)
    for y in range(-hb, hb + 1):                           # hub: a spinner, lit top left
        for x in range(-hb, hb + 1):
            q = math.hypot(x, y)
            if q <= hb + .3:
                s = (x + y) / hb
                dot(cx + x, hy + y, NAVY if q > hb - .7 and s > 0 else GREY if q > hb - .7 else WHITE if s < -.5 else PALE if s < .3 else HAZE)
    return im


def snapped(im):
    """only General's palettes"""
    kit.SETS.setdefault("P", [])
    return kit.snap(im, "P")


def budget(size, sea):
    """tiles: slots the spinning part needs in VRAM (one frame at a time), the still part, and metatiles"""
    fr = [snapped(draw(size, f, sea)) for f in range(FRAMES)]
    W, H = fr[0].size
    still, moving, cells = {}, 0, 0
    for y in range(0, H, 8):
        for x in range(0, W, 8):
            t = [f.crop((x, y, x + 8, y + 8)) for f in fr]
            if not any(q.getextrema()[3][1] for q in t):
                continue
            if len({q.tobytes() for q in t}) == 1:
                kit.tiles_of(t[0], still)
            else:
                moving += 1
    for y in range(0, H, 16):
        for x in range(0, W, 16):
            cells += any(f.crop((x, y, x + 16, y + 16)).getextrema()[3][1] > 0 for f in fr)
    return dict(moving=moving, still=len(still), cells=cells)


def scene(frame=0, grid=False):
    """a corner of a Power Plant that could be: grass, quay and sea"""
    GR = meta("port", 1)
    b = Board(40, 19, GR)
    SEA_M, sand = meta("port", 368), meta("port", 292)
    for y in range(19):
        for x in range(24, 40):
            b.cell(x, y, SEA_M)
    for y in range(19):                                    # the quay, the cargo hall's floor with the hazard edge
        for x in range(21, 24):
            b.cell(x, y, kit.piece("cargo", "tarmac") if x < 23 else kit.piece("cargo", "hatch floor"))
    for y in range(0, 18, 2):
        for j, r in enumerate(((468, 469), (484, 485))):
            for i, v in enumerate(r):
                b.cell(i, y + j, meta("port", v))
    for i, v in enumerate((476, 477)):
        b.cell(i, 18, meta("port", v))
    sp = "P"
    out = [("big", 3, 4, False), ("medium", 13, 10, False), ("big", 30, 3, True), ("medium", 24, 10, True)]
    for n, (s, x, y, sea) in enumerate(out):
        b.put(snapped(draw(s, (frame + n) % FRAMES, sea)), x * T, y * T, top=True)
    b.put(snapped(draw("small", frame)), 17 * T, 13 * T, top=True)
    for x in (12, 13, 14, 15, 16, 17):
        b.cell(x, 18, GR)
    b.who(person("brendan/walking", "up"), 9, 18), b.who(person("construction_worker"), 16, 18), b.who(person("worker_m", "left"), 21, 12)
    b.who(kit.pokemon("electrike"), 12, 16), b.who(kit.pokemon("voltorb"), 11, 17)
    return b


def gridded(im, k, cell=T):
    big = Image.new("RGBA", (im.width * k, im.height * k))
    g = meta("port", 1)
    bg = Image.new("RGBA", im.size)
    for y in range(0, im.height, T):
        for x in range(0, im.width, T):
            bg.paste(g, (x, y))
    bg.alpha_composite(im)
    big = bg.resize(big.size, Image.NEAREST)
    d = ImageDraw.Draw(big, "RGBA")
    for x in range(0, big.width + 1, cell * k):
        d.line((x, 0, x, big.height), fill=(24, 41, 82, 70))
    for y in range(0, big.height + 1, cell * k):
        d.line((0, y, big.width, y), fill=(24, 41, 82, 70))
    return big


def main():
    out = os.path.join(kit.HERE, "mockups")
    sc = scene().render()
    st = {(s, q): budget(s, q) for s in SIZE for q in (False, True)}
    sh = Sheet(28 * 2 + sc.width * 3 + 40 + 830, 112 + 32 + sc.height * 3 + 60 + 34 + 448 + 30, "Power Plant turbines", "Medium and big, on land and at sea, to place as map tiles. A small one, 3 x 5 cells, for scale and for the Gym.")
    sh.pic(sc, 28, 112, 3, "In a map: grass, quay and sea")
    x, y = 28, 112 + 32 + sc.height * 3 + 24
    for s in ("small", "medium", "big"):
        sh.d.text((x, y), "%s, %d x %d cells" % (s.capitalize(), SIZE[s]["w"], SIZE[s]["h"]), fill=kit.FG, font=kit.font(22, True))
        for f in range(FRAMES):
            g = gridded(snapped(draw(s, f)), 2)
            sh.im.paste(g.convert("RGB"), (x, y + 34))
            x += g.width + 8
        x += 24
    nx = 28 + sc.width * 3 + 40
    tell = lambda s, q: "%s %s: %d spinning tiles, %d still ones, %d cells." % (s.capitalize(), "at sea" if q else "on land", st[s, q]["moving"], st[s, q]["still"], st[s, q]["cells"])
    sh.notes(nx, 112, 830, [
        ("Sizes", ["Small: 3 x 5 cells.", "Medium: 5 x 8 cells, blades about as long as two people. Use it in rows.", "Big: 9 x 14 cells, taller than the game screen shows at once. One or two as landmarks."]),
        ("Walking round them", ["Only the foot blocks you: 1 cell wide on the medium, 3 on the big. Mast and blades are drawn over people, so you walk behind them."]),
        ("Colours", ["Only General's own palettes: no palette to find in the Power Plant's tileset.", "White masts with red tips, matte, outlined in slate and navy. The sea ones stand on a yellow pile, as real offshore turbines do."]),
        ("Tile cost", [tell(*k) for k in st] + [
            "Every turbine of a size shares one set, so ten cost the same as one. They then turn in step.",
            "gTileset_TosaPort, which the map uses now, has only about 47 free tiles. A larger Power Plant needs a tileset of its own, and has room for both sizes there."])])
    sh.save("09_power_plant_turbines.png")
    fr = [scene(f).render().convert("RGB").resize((sc.width * 2, sc.height * 2), Image.NEAREST) for f in range(FRAMES)]
    fr = [f.quantize(128, dither=Image.Dither.NONE) for f in fr]
    fr[0].save(os.path.join(out, "10_power_plant_turbines.gif"), save_all=True, append_images=fr[1:], duration=130, loop=0)
    for (s, q), v in st.items():
        print(s, q, v)
    bad = sorted((v for (o, _), v in kit.MOVED.items() if o == "P" and v), reverse=True)
    print("tiles recoloured to fit General:", len(bad), [round(v) for v in bad[:8]])


if __name__ == "__main__":
    main()
