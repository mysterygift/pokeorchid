"""Battle backgrounds on the map preview kit (dev_scripts/map_previews): the same camera, rock, trees and water,
drawn to the battle background's real size and limits.

What the game shows (see README.md): BG3, 240x112 above the Orchid tray, tile rows 0-13 of a 64x32 map.
Up to 512 tiles (char block 2 ends where BG0's map starts), three palettes of 15 colours (BG palettes 2-4),
one palette per 8x8 tile, colour 0 never used. Move animations shake BG3 sideways by up to about 13 px, so the
picture is drawn 16 px wider on each side and the map wraps round to show it.

The two floor pads (where the Pokemon stand) are part of the picture, at the places the battle sprites expect.
A night version is the same tiles with other colours: the palette swaps, nothing else may change.

Import this before anything from the map preview kit: it widens the kit's canvas.
"""
import colorsys
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "map_previews"))

import kit  # noqa: E402

MARGIN = 16                                                       # hidden picture either side, for the shakes
VIS_W, VIS_H = 240, 112                                           # what shows above the tray
kit.W = VIS_W + 2 * MARGIN
W, H = kit.W, kit.H
assert H == VIS_H

import persp  # noqa: E402,F401  (after the widening: these copy W when they load)
import rock3d as R3  # noqa: E402,F401
import world  # noqa: E402,F401
import scenes_v2  # noqa: E402,F401
from kit import _h, noise  # noqa: E402,F401

MAX_TILES = 512                                                   # 0x8000-0xBFFF
PALETTES = 3                                                      # BG palettes 2, 3 and 4
PAL_COLOURS = 15

# The pads, in visible-screen pixels: centre x, centre y, half width, half height. Measured from the vanilla
# and Orchid backgrounds, where the battle sprites stand (enemy at 176,40 and player at 72,80, 64x64 each).
ENEMY_PAD = (176, 63, 62, 15)
PLAYER_PAD = (66, 117, 78, 21)


class BArt(kit.Art):
    """kit.Art with room for three palettes' worth of colours. Which tile gets which palette is worked out at
    the end (pack); keep the sky, the far scenery and the floor in mostly separate colours."""

    def __init__(self, pal, limit=PALETTES * PAL_COLOURS):
        self.pal = {k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in pal.items()}
        assert len(set(self.pal.values())) <= limit, len(set(self.pal.values()))
        self.b = [[next(iter(pal))] * W for _ in range(H)]
        self.night = {}                                           # colour name -> night hex, where it isn't the default
        self.glow = set()                                         # names that light up at night (lamps, windows)
        self.pads = {}                                            # "enemy" / "player" -> set of pixels

    def visible(self):
        im = self.image()
        return im.crop((MARGIN, 0, MARGIN + VIS_W, VIS_H))


def cam(a, height=2.0, horizon=40, f=150.0, x=0.0, yaw=0.0, z=0.0):
    """A level camera, centred on the visible picture."""
    return persp.Cam(a, (x, height, z), yaw, f, MARGIN + VIS_W // 2, horizon)


def sx(x):
    """Visible-screen x to canvas x."""
    return x + MARGIN


# ------------------------------------------------------------------ pads
# The pads can't be true perspective: a disc that big, that near, comes out as a long egg. Like Gen 3 and 4,
# the scenery and the floor are in perspective and the pads are flat ovals laid on the floor, a little fuller
# on the near half.
class Pad:
    def __init__(self, c, spec, near=1.10, far=.90):
        self.c, self.spec = c, spec
        self.cx, self.cy, self.rx, self.ry = sx(spec[0]), spec[1], spec[2], spec[3]
        self.near, self.far = near, far

    def uv_screen(self, x, y):
        """u across, v up the screen: v > 0 is the far half."""
        dy = self.cy - (y + .5)
        return (x + .5 - self.cx) / self.rx, dy / (self.ry * (self.far if dy > 0 else self.near))

    def inside(self, wx, wz, grow=0.0, wy=0.0):
        """Is a world point on the floor over (or near) this pad, as seen?"""
        X, Y, Z = self.c.to((wx, wy, wz))
        u, v = self.uv_screen(X, Y)
        return u * u + v * v <= (1 + grow) ** 2

    def pixels(self):
        for y in range(int(self.cy - self.ry * self.far) - 1, int(self.cy + self.ry * self.near) + 2):
            for x in range(int(self.cx - self.rx) - 1, int(self.cx + self.rx) + 2):
                u, v = self.uv_screen(x, y)
                if u * u + v * v <= 1 and 0 <= x < W and 0 <= y < H:
                    yield x, y, u, v


def pads(c):
    return Pad(c, ENEMY_PAD), Pad(c, PLAYER_PAD)


def pad_shade(u, v, ramp, x=0, y=0, tex=None):
    """The usual Gen 3 pad, read off the vanilla and Orchid ones: a darker outline, a shaded bevel on the near
    side and a lit lip on the far side, a paler middle with a highlight up and to the left.
    ramp = outline, dark, mid, light, highlight."""
    d = math.hypot(u, v)
    if d > .95 or (d > .91 and v < .2):
        return ramp[0]
    if d > .80:
        if v > .25 and u < .6:
            return ramp[3]
        if v < -.05:
            return ramp[1]
        return ramp[1] if (x + y) % 2 else ramp[2]
    q = math.hypot((u + .20) / 1.05, (v - .26) / .80)
    if q < .26:
        return ramp[4]
    if q < .58 or (q < .66 and (x + y) % 2):
        return ramp[3]
    if tex:
        return tex(u, v, ramp)
    return ramp[2]


def draw_pads(a, c, ramp_e, ramp_p=None, tex=None):
    """Lay both pads on the floor (after the floor, before anything that stands in front of them)."""
    pe, pp = pads(c)
    a.cam = c
    for key, p, ramp in (("enemy", pe, ramp_e), ("player", pp, ramp_p or ramp_e)):
        m = set()
        for x, y, u, v in p.pixels():
            a.set(x, y, pad_shade(u, v, ramp, x, y, tex))
            m.add((x, y))
        a.pads[key] = m
    return pe, pp


def pad_rims(a, side, shadow=None, depth=(2, 3)):
    """The pads' thickness: a band of side colour under the near edge, and a soft shadow under that."""
    for key, k in (("enemy", depth[0]), ("player", depth[1])):
        m = a.pads.get(key, set())
        cols = {}
        for x, y in m:
            cols[x] = max(cols.get(x, -1), y)
        xs = sorted(cols)
        if not xs:
            continue
        for x in xs:
            y0 = cols[x] + 1
            # thinner towards the ends so the band follows the oval's curve
            e = min(x - xs[0], xs[-1] - x) / max(1, (xs[-1] - xs[0]) / 2)
            kk = k if e > .18 else max(1, k - 1)
            for j in range(kk):
                a.set(x, y0 + j, side)
            if shadow and e > .06 and (x % 2 == 0 or e > .3):
                a.set(x, y0 + kk, shadow)


def is_floor(c, x, y, gy=0.0):
    """Does this pixel show the ground plane (or something lying flat on it), rather than a wall, the water,
    scenery or the sky? Judged from the depth buffer: a wall stands nearer than the ground would be there."""
    d = c.ray(x, y)
    if d[1] >= -1e-6:
        return False
    t = (gy - c.pos[1]) / d[1]
    return c.z[y][x] < 1e8 and c.z[y][x] >= .85 * t


PAD_GAP = 6                                                       # floor pixels wanted between a pad and the first wall


def pad_clearance(a, margin=0):
    floor_names = getattr(a, "floor_names", set())
    """For each pad: the fewest pixels, over its columns, between its top edge and the first thing above it that
    isn't floor. A pad sits properly on the floor when this is comfortably positive."""
    out = {}
    c = a.cam
    for key, m in a.pads.items():
        top = {}
        for x, y in m:
            top[x] = min(top.get(x, H), y)
        worst = None
        for x, y0 in top.items():
            y = y0 - 1
            while y >= 0 and (is_floor(c, x, y) or a.get(x, y) in floor_names):
                y -= 1
            gap = y0 - 1 - y                                      # floor pixels between the pad and the wall
            worst = gap if worst is None else min(worst, gap)
        out[key] = worst
    return out


# ------------------------------------------------------------------ finish
def snap5(rgb):
    return tuple((v >> 3) << 3 | (v >> 3) >> 2 for v in rgb)


def finish(a, target=.24, soften=True):
    if soften:
        world.soften(a)
    world.grade(a, target)
    a.pal = {k: snap5(v) for k, v in a.pal.items()}
    return a


# ------------------------------------------------------------------ palettes and tiles
def tiles_of(a):
    """Every 8x8 tile of the canvas that the map uses: (column, row) -> tuple of colour names."""
    out = {}
    for ty in range(H // 8):
        for tx in range(W // 8):
            out[tx, ty] = tuple(a.b[ty * 8 + j][tx * 8 + i] for j in range(8) for i in range(8))
    return out


def pack(a, limit=PAL_COLOURS, n=PALETTES):
    """Share the colours out between at most n palettes so that every tile's colours sit in one of them
    (install.pack, on day and night colours together). Returns the palettes or raises."""
    import importlib.util                                         # this folder's install.py, not the map previews' one
    spec = importlib.util.spec_from_file_location("bb_install", os.path.join(HERE, "install.py"))
    install = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(install)
    nm = night(a)
    sets = {pos: frozenset((a.pal[k], nm[k]) for k in t) for pos, t in tiles_of(a).items()}
    return install.pack(sets, limit, n)


def night_rgb(rgb, sky=False, glow=False):
    """The default night: darker, bluer, less colour; the sky goes deep blue; lamps keep their light."""
    r, g, b = (v / 255 for v in rgb)
    h, s, v = colorsys.rgb_to_hsv(r, g, b)
    if glow:
        return rgb
    v2 = .14 + .56 * v ** 1.2
    s2 = s * .55
    r2, g2, b2 = colorsys.hsv_to_rgb(h, s2, v2)
    k = .38                                                       # moonlight blue
    r2, g2, b2 = r2 * (1 - k) + .28 * k * v2 / .7, g2 * (1 - k) + .34 * k * v2 / .7, b2 * (1 - k) + .62 * k * v2 / .7 + .04
    return snap5(tuple(max(0, min(255, int(q * 255))) for q in (r2, g2, b2)))


def night(a):
    """The night palette as name -> rgb, the same colour for the same name."""
    out = {}
    for k, c in a.pal.items():
        if k in a.night:
            hx = a.night[k]
            out[k] = snap5(tuple(int(hx[i:i + 2], 16) for i in (0, 2, 4)))
        else:
            out[k] = night_rgb(c, glow=k in a.glow)
    return out


def night_image(a):
    nm = night(a)
    from PIL import Image
    im = Image.new("RGB", (W, H))
    px = im.load()
    for y in range(H):
        for x in range(W):
            px[x, y] = nm[a.b[y][x]]
    return im


def stats(a):
    """(colours, palettes, tiles after flips, checker %) for the part the map uses."""
    seen = set()
    for t in tiles_of(a).values():
        rows = [t[i * 8:i * 8 + 8] for i in range(8)]
        cand = [tuple(rows), tuple(r[::-1] for r in rows), tuple(rows[::-1]), tuple(r[::-1] for r in rows[::-1])]
        cand = [tuple(a.pal[k] for r in q for k in r) for q in cand]
        if not any(q in seen for q in cand):
            seen.add(cand[0])
    im = a.visible()
    px = im.load()
    d = sum(1 for y in range(VIS_H - 1) for x in range(VIS_W - 1)
            if px[x, y] == px[x + 1, y + 1] != px[x + 1, y] == px[x, y + 1])
    try:
        n_p = len(pack(a))
    except ValueError:
        n_p = None
    return len(set(a.pal[k] for row in a.b for k in row)), n_p, len(seen) + 1, 100 * d / (VIS_W * VIS_H)
