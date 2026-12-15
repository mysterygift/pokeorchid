"""Moongrove City Gym: the currents, and the Gym in fog.  -> mockups/06-07, GIFs at the game's own speed

The owner was shown three weaker currents and kept the strong one as it is: Pacifidlog's (Routes 132-134), wave bands in four
blues lying across the stream, 2 px every 16 ticks. The Gym uses those tiles and that animation, and only north and south.

Fog is the engine's WEATHER_FOG_HORIZONTAL, worked out the way field_weather_effect.c does it: 64x64 sprites, blend 12/8 over the
background, drifting 1 px every 4 ticks, and people's palettes mixed half way to RGB(28, 31, 28). It lies *under* a tileset's top
layer, so the trees have to be COVERED metatiles or they would stick out of the fog.
"""
import os

from PIL import Image, ImageChops

import art
import maze
import mockups as mk
from art import GEN, P4, ROOT

SECS = os.path.join(ROOT, "data", "tilesets")


def frames(path, n):
    out = []
    for i in range(n):
        im = Image.open(os.path.join(SECS, path, "%d.png" % i))
        out.append([[[im.getpixel((t % 2 * 8 + x, t // 2 * 8 + y)) & 15 for x in range(8)] for y in range(8)]
                    for t in range(im.width * im.height // 64)])
    return out


WATER = frames("primary/general/anim/water", 8)                   # tiles 432-461; plain sea is 0x1C6, 0x1C7
STRONG = frames("secondary/pacifidlog/anim/water_currents", 8)    # tiles 1008-1015: north, south, west, east


def cell(a, b):
    """a 16x16 cell from a pair of tiles, laid a b / b a as both the sea and the strong current are"""
    return [[(a, b, b, a)[(y // 8) * 2 + x // 8][y % 8][x % 8] for x in range(16)] for y in range(16)]


def sea(tick):
    f = WATER[tick // 16 % 8]
    return cell(f[0x1C6 - 432], f[0x1C7 - 432])


def strong(d, tick):
    f, k = STRONG[tick // 16 % 8], "nswe".index(d) * 2
    return cell(f[k], f[k + 1])


def image(g):
    im = Image.new("RGB", (16, 16))
    im.putdata([P4[c] for r in g for c in r])
    return im


# ------------------------------------------------------------------ fog
def fog_sheet():
    im = Image.open(os.path.join(ROOT, "graphics", "weather", "fog_horizontal.png"))
    pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, "graphics", "weather", "fog.pal")).read().split("\n")[3:19]]
    col, mask = Image.new("RGB", (64, 64)), Image.new("L", (64, 64))
    px = [v & 15 for v in im.tobytes()]
    col.putdata([pal[v] for v in px])
    mask.putdata([255 if v else 0 for v in px])
    return col, mask


FOG, FOG_MASK = fog_sheet()


def foggy(bg, camx, camy, tick, eva=12, evb=8):
    """the background with the fog sprites blended over it, as the hardware does: eva/16 of the fog + evb/16 of what is behind"""
    w, h = bg.size
    col, mask = Image.new("RGB", (w, h)), Image.new("L", (w, h))
    ox, oy = (-camx - tick // 4) % 64, (-camy) % 64
    for y in range(oy - 64, h, 64):
        for x in range(ox - 64, w, 64):
            col.paste(FOG, (x, y)), mask.paste(FOG_MASK, (x, y))
    mix = ImageChops.add(col.point(lambda v: v * eva // 16), bg.point(lambda v: v * evb // 16))
    return Image.composite(mix, bg, mask)


def pale(a, k=8):
    """a sprite's palette as the engine lightens it in fog by day"""
    im = a.image()
    r, g, b, al = im.split()
    r, g, b = (c.point(lambda v, t=t: v + (t - v) * k // 16) for c, t in ((r, 231), (g, 255), (b, 231)))
    return Image.merge("RGBA", (r, g, b, al))


# ------------------------------------------------------------------ scenes
def bob(tick):
    n = tick // 4 % 8
    return -(n if n < 5 else 8 - n)


class Game:
    """layout C seen through a 240x160 window that follows the boat"""

    def __init__(self):
        self.m = maze.C
        self.m.check()
        self.scenery = mk.scenery(self.m).image()
        self.folk = [f for f in mk.folk(self.m, (2, 2, "n")) if f[1].h != 40 or f[0] != 2]

    def shot(self, x, y, face, tick, fog=(12, 8), beat=0):
        """boat at pixel x, y of its square"""
        cx = max(0, min(self.m.w * 16 - 240, x + 8 - 120))
        cy = max(0, min(self.m.h * 16 - 160, y + 8 - 80))
        bg = Image.new("RGB", (240, 160))
        tiles = {}
        for ty in range(cy // 16, (cy + 175) // 16):
            for tx in range(cx // 16, (cx + 255) // 16):
                d = maze.FLOW.get(self.m.at(tx, ty), ".")
                if d not in tiles:
                    tiles[d] = image(sea(tick) if d == "." else strong(d, tick))
                bg.paste(tiles[d], (tx * 16 - cx, ty * 16 - cy))
        s = self.scenery.crop((cx, cy, cx + 240, cy + 160))
        bg.paste(s, (0, 0), s)
        if fog:
            bg = foggy(bg, cx, cy, tick, *fog)
        me = (y // 16, art.rower(face, beat), x - 8, y - 16 + bob(tick))
        for _, a, px, py in sorted(self.folk + [me], key=lambda f: f[0]):
            p = pale(a) if fog else a.image()
            bg.paste(p, (px - cx, py - cy), p)
        return bg

    def ride(self, start, steps):
        """[(x, y, face, tick, beat)] every 4 ticks. Rowing takes 8 ticks a square, and so does the current"""
        x, y = start[0] * 16, start[1] * 16
        out, tick, face = [], 0, next(d for d, _ in steps if d != ".")
        for d, n in steps:
            if d == ".":
                for _ in range(n // 4):
                    out.append((x, y, face, tick, 0))
                    tick += 4
                continue
            face = d
            dx, dy = maze.STEP[d]
            for _ in range(n):
                assert self.m.wet((x + dx * 16) // 16, (y + dy * 16) // 16), (x // 16, y // 16, d)
                drift = self.m.at(x // 16, y // 16) in maze.FLOW
                for k in range(2):
                    x, y = x + dx * 8, y + dy * 8
                    out.append((x, y, face, tick, 0 if drift else tick // 8 % 2))
                    tick += 4
        return out


def gif(path, ims, z, step):
    """step: how many lots of 4 ticks each picture lasts"""
    ims = [im.resize((im.width * z, im.height * z), Image.NEAREST) for im in ims]
    cols = sorted({c for im in ims[::7] for _, c in im.getcolors(1 << 20)})
    if len(cols) <= 255:
        pal = Image.new("P", (1, 1))
        pal.putpalette([v for c in cols for v in c] + [0] * (768 - 3 * len(cols)))
    else:
        strip = Image.new("RGB", (ims[0].width // 2, ims[0].height // 2 * 6))
        for i in range(6):
            strip.paste(ims[i * (len(ims) - 1) // 5].resize((ims[0].width // 2, ims[0].height // 2), 0), (0, i * (ims[0].height // 2)))
        pal = strip.quantize(255, method=Image.Quantize.MEDIANCUT, dither=0)
    ims = [im.quantize(palette=pal, dither=0) for im in ims]
    # 4 ticks are 6.7 hundredths of a second, and GIFs count in hundredths: 7, 7, 6
    ims[0].save(path, save_all=True, append_images=ims[1:], duration=[step * (70 if i % 3 else 60) for i in range(len(ims))], loop=0, optimize=False)
    print(os.path.basename(path), len(ims), "frames", os.path.getsize(path) // 1024, "KB,", len(cols), "colours")


if __name__ == "__main__":
    g = Game()
    for name, start, steps in (("06_carried_north.gif", (5, 25), [(".", 24), ("w", 3), ("n", 8), (".", 48)]),
                               ("07_swept_back.gif", (6, 9), [(".", 24), ("e", 4), ("s", 5), (".", 48)])):
        shots = [g.shot(x, y, f, t, beat=b) for x, y, f, t, b in g.ride(start, steps)]
        gif(os.path.join(mk.OUT, name), shots, 3, 1)
