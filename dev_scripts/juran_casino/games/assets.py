"""Writes the games' graphics from the same drawing code as the approved mockups: graphics/casino/* and src/data/casino_games.h.
usage: .venv/bin/python -B dev_scripts/juran_casino/games/assets.py"""
import math
import os

from PIL import Image

import frame as F
import mockups as M
from frame import (AMBER, BLUE, BLUED, DEEP, FONT, GOLD, GOLDD, GREY, INK, K, MID, MINT, ORANGE, PALE, RED, REDD, ROOT, RUST, WHITE, WINE, Screen)
from scene import sprite

OUT = os.path.join(ROOT, "graphics", "casino")
GREYS = [v for i in range(16) for v in (i * 17,) * 3]
UI = [K, INK, GREY, (139, 139, 139), (189, 189, 189), PALE, WHITE, AMBER, GOLD, RED, RUST, ORANGE, BLUE, MINT, MID]
UI_NAMES = "BLACK INK GREY OFF SILVER PALE WHITE AMBER GOLD RED RUST ORANGE BLUE MINT GREEN".split()


def five(c):
    return tuple(v >> 3 << 3 for v in c[:3])


def jasc(name, cols, size=16):
    cols = [(0, 0, 0) if c is None else c for c in cols] + [(0, 0, 0)] * (size - len(cols))
    assert len(cols) == size, (name, len(cols))
    open(os.path.join(OUT, name), "w", newline="").write("JASC-PAL\r\n0100\r\n%d\r\n" % size + "".join("%d %d %d\r\n" % tuple(c[:3]) for c in cols))


class Pal:
    """colours in the order they turn up, from 1"""
    def __init__(self, first=()):
        self.cols = list(first)

    def __call__(self, c):
        c = tuple(c[:3])
        if c not in self.cols:
            self.cols.append(c)
            assert len(self.cols) <= 15, self.cols
        return self.cols.index(c) + 1


def sheet(name, frames, pal):
    """frames (RGBA, one size) down a 4 bit picture. pal: a Pal, or one for each frame"""
    w, h = frames[0].size
    im = Image.new("P", (w, h * len(frames)), 0)
    im.putpalette(GREYS)
    px = im.load()
    for n, f in enumerate(frames):
        assert f.size == (w, h)
        p = pal[n] if isinstance(pal, list) else pal
        q = f.load()
        for y in range(h):
            for x in range(w):
                if q[x, y][3]:
                    px[x, n * h + y] = p(q[x, y])
    im.save(os.path.join(OUT, name), bits=4)


class Clear(Screen):
    """somewhere to draw a piece by itself"""
    def __init__(self, w=240, h=160):
        self.im = Image.new("RGBA", (w, h))
        self.px = Hold(self.im.load(), w, h)

    def put(self, x, y, c):
        if 0 <= x < self.im.width and 0 <= y < self.im.height and c:
            self.px[x, y] = tuple(c[:3]) + (255,)
    set = put


class Hold:
    """pixels that read as green cloth where there's nothing, so that shadows are drawn"""
    def __init__(self, px, w, h):
        self.p, self.w, self.h = px, w, h

    def __getitem__(self, k):
        if k[0] >= self.w or k[1] >= self.h:
            return MID
        v = self.p[k]
        return v[:3] if v[3] else MID

    def __setitem__(self, k, c):
        if k[0] < self.w and k[1] < self.h:
            self.p[k] = tuple(c[:3]) + (255,)


# ------------------------------------------------------------------ backdrops: tiles, map and up to five palettes
def backdrop(name, im, fixed=()):
    """fixed: colours that must sit at known places (the last entries of every palette that has them)"""
    px = im.convert("RGB").load()
    clear = (255, 0, 255)                                        # nothing there: the wheel shows through
    cells = {}
    for ty in range(20):
        for tx in range(30):
            cells[tx, ty] = tuple(tuple(px[tx * 8 + i, ty * 8 + j] for i in range(8)) for j in range(8))
    sets = sorted({frozenset(c for r in t for c in r if c != clear) for t in cells.values()}, key=len, reverse=True)
    pals = []
    for s in sets:
        fit = [p for p in pals if len(p | s) <= 15]
        if fit:
            best = min(fit, key=lambda p: len(p | s) - len(p))
            best |= s
        else:
            assert len(s) <= 15, len(s)
            pals.append(set(s))
    assert len(pals) <= 5, (name, len(pals))
    order = [[c for c in sorted(p) if c not in fixed] for p in pals]
    order = [o + [None] * (15 - len(o) - len(fixed)) + [c for c in fixed] if fixed else o for o in order]
    tiles, index, out = [((0,) * 8,) * 8], {((0,) * 8,) * 8: (0, 0)}, []
    for ty in range(32):
        for tx in range(32):
            if (tx, ty) not in cells:
                out.append(0)
                continue
            t = cells[tx, ty]
            n = next(i for i, p in enumerate(pals) if {c for r in t for c in r} - {clear} <= p)
            q = tuple(tuple(order[n].index(c) + 1 if c != clear else 0 for c in r) for r in t)
            if q not in index:
                i = len(tiles)
                tiles.append(q)
                for v, f in ((q, 0), (tuple(r[::-1] for r in q), 1), (q[::-1], 2), (tuple(r[::-1] for r in q[::-1]), 3)):
                    index.setdefault(v, (i, f))
            i, f = index[q]
            out.append(i | f << 10 | n << 12)
    h = -(-len(tiles) // 16) * 8
    pic = Image.new("P", (128, h), 0)
    pic.putpalette(GREYS)
    d = pic.load()
    for n, t in enumerate(tiles):
        for j in range(8):
            for i in range(8):
                d[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i]
    pic.save(os.path.join(OUT, name + ".png"), bits=4)
    open(os.path.join(OUT, name + ".bin"), "wb").write(b"".join(v.to_bytes(2, "little") for v in out))
    jasc(name + ".pal", [c for o in order + [[]] * (5 - len(order)) for c in [None] + o + [None] * (15 - len(o))], 80)
    print("%-10s %3d tiles, %d palettes" % (name, len(tiles), len(pals)), [len(p) for p in pals])
    return [n for n, p in enumerate(pals) if set(fixed) & p]


def cabinet(s, label):
    s.panel()
    s.rect(48, 144, 232, 159, ORANGE)
    if label:
        keep = s.digits
        s.digits = lambda *a: None
        s.counters(0, 0, label)
        s.digits = keep
    return s.im


# ------------------------------------------------------------------ pieces
def cards():
    deep = Pal([INK, (123, 123, 131), (213, 213, 222), WHITE, WINE, RED, (255, 123, 90), DEEP])
    pals = {"": deep, "J": Pal([DEEP]), "Q": Pal([DEEP]), "K": Pal([DEEP])}
    frames, which = [], []
    ranks = ["A"] + [str(n) for n in range(2, 11)] + list("JQK")
    for rank, suit in [(r, s) for s in "SHCD" for r in ranks] + [(None, None)]:
        c = Clear(24, 32)
        F.card(c, 0, 0, rank, suit)
        im = c.im                                                # two rows shorter, so it and its shadow fit 32 by 32
        rows = [y for y in range(32) if y not in ((11, 12) if rank else (2, 29))]
        out = Image.new("RGBA", (32, 32))
        for j, y in enumerate(rows):
            for x in range(24):
                v = im.getpixel((x, y))
                corner = min(x, 23 - x) + min(j, 29 - j) < 2
                if v[3] and not corner:
                    out.putpixel((x + 3, j), v)
        for j in range(31, 1, -1):
            for x in range(31, 4, -1):
                if not out.getpixel((x, j))[3] and x >= 5 and out.getpixel((x - 2, j - 2))[3] and out.getpixel((x - 2, j - 2))[:3] != DEEP:
                    out.putpixel((x, j), DEEP + (255,))
        frames.append(out), which.append(pals[rank if rank in ("J", "Q", "K") else ""])
    sheet("cards.png", frames, which)
    for k, p in pals.items():
        jasc("cards%s.pal" % ("_" + k.lower() if k else ""), [None] + p.cols)
        print("cards", k, len(p.cols))


def dice():
    out = []
    for style, kw in (("", {}), ("_dim", dict(dim=True)), ("_hot", dict(hot=True))):
        frames = []
        for n in range(1, 7):
            c = Clear(16, 16)
            F.die(c, 0, 0, n, **kw)
            frames.append(c.im)
        tops = {"": (WHITE, (197, 197, 213), (98, 98, 123)), "_dim": ((189, 189, 197), (139, 139, 148), INK), "_hot": ((255, 238, 156), GOLDD, F.GOLDK)}[style]
        if style == "_dim":
            # INK is both its edge and its pips: the plain die's picture, with that palette
            out.append(tops + (INK, RED))
        else:
            out.append(tops + (INK, RED))
        if style == "":
            sheet("dice.png", frames, Pal(out[0]))
    for style, p in zip(("", "_dim", "_hot"), out):
        jasc("dice%s.pal" % style, [None] + list(p))


def cup():
    im = F.cup_art().crop((16, 16, 48, 48))
    assert sum(1 for v in F.cup_art().getdata() if v[3]) == sum(1 for v in im.getdata() if v[3])
    p = Pal()
    sheet("cup.png", [im], p)
    frames = []
    for k in (1.0, .82, .66):
        s = Image.new("RGBA", (32, 16))
        for b in range(9):
            for a in range(30):
                if ((a - 14.5) / 15 / k) ** 2 + ((b - 4) / 4.6 / k) ** 2 <= 1:
                    s.putpixel((a + 1, b + 3), DEEP + (255,))
        frames.append(s)
    sheet("cup_shadow.png", frames, p)
    jasc("cup.pal", [None] + p.cols)


def people():
    frames, pals = [], []
    for _, p, _ in M.SEATS:
        s = sprite(p, 0, False)
        im = Image.new("RGBA", (16, 32))
        top = s.crop((0, 2, 16, 31))                             # from the rail up
        im.paste(top, (0, 0), top)
        frames.append(im), pals.append(Pal())
    sheet("people.png", frames, pals)
    for n, p in zip(("mei", "house", "rex"), pals):
        jasc("%s.pal" % n, [None] + p.cols)


def chips():
    frames, p = [], Pal()
    for c in "RBG":
        for k, top in ((0, True), (0, False), (1, False)):      # the top one, and the first and second of those under it
            one = Clear(32, 32)
            one.px = {}
            lone_chip(one, 16, c, k, top)
            im = Image.new("RGBA", (32, 16))
            for (x, y), v in one.px.items():
                im.putpixel((x, y), tuple(v[:3]) + (255,))
            frames.append(im)
    sheet("chips.png", frames, p)
    star = Image.new("RGBA", (8, 8))
    for j, r in enumerate("..Y.. ..Y.. YYWYY ..Y.. ..Y..".split()):
        for i, ch in enumerate(r):
            if ch != ".":
                star.putpixel((i + 1, j + 1), dict(Y=GOLD, W=WHITE)[ch] + (255,))
    sheet("sparkle.png", [star], p)
    jasc("chips.pal", [None] + p.cols)
    frames = []
    for n in range(1, 5):
        s = Image.new("RGBA", (32, 16))
        for b in range(-5, 7):
            for a in range(-10, 12 + n):
                if any(((a - q + .5) / 10) ** 2 + ((b - 1) / 5.4) ** 2 <= 1 for q in range(1, n + 2)):
                    s.putpixel((a + 14, b + 7), DEEP + (255,))
        frames.append(s)
    sheet("chip_shadow.png", frames, Pal(p_cup()))


def p_cup():
    raw = open(os.path.join(OUT, "cup.pal")).read().split()[3:]
    return [tuple(map(int, raw[i:i + 3])) for i in range(3, 48, 3)]


def lone_chip(s, cx, c, k, top):
    """frame.chips, one chip: drawn with its face's top row on row 0"""
    lit, main, dark, deep = F.CHIPS[c]
    cool, grey = (213, 213, 230), (156, 156, 180)
    low = [max(j for j in range(11) if F.FACE[j][i] != ".") for i in range(20)]
    marks = ((2, 5), (8, 12), (15, 18)) if top or k % 2 == 0 else ((0, 1), (4, 8), (12, 16), (19, 20))
    x = cx - 10
    for i in range(20):
        for j in range(11):
            ch = F.FACE[j][i]
            if ch != ".":
                s.px[x + i, j] = {"l": lit, "m": main, "d": dark, "W": WHITE, "w": cool, "i": WHITE, "g": cool}[ch] if top else dark
        mark = any(p <= i < q for p, q in marks)
        for j in range(1, 5):
            v = (WHITE if i < 11 else cool if i < 17 else grey) if mark else lit if i < 3 or j == 1 and i < 9 else main if i < 13 else dark
            s.px[x + i, low[i] + j] = deep if j == 4 else v


def digits():
    frames, p = [], Pal()
    for n in range(10):
        d = Image.open(os.path.join(F.G, "slot_machine", "numbers", "%d.png" % n))
        pal, im = d.getpalette(), Image.new("RGBA", (8, 16))
        for y in range(16):
            for x in range(8):
                v = d.getpixel((x, y))
                if v:
                    im.putpixel((x, y), tuple(pal[v * 3:v * 3 + 3]) + (255,))
        frames.append(im)
    sheet("digits.png", frames, p)
    jasc("digits.pal", [None] + p.cols)


def pointer():
    im = Image.new("RGBA", (16, 16))
    for j in range(13):
        w = 6 - j // 2
        for i in range(-w, w + 1):
            im.putpixel((8 + i, j + 1), (K if abs(i) == w or j == 12 else WHITE if i < -1 and j < 6 else RED if i < 2 else REDD) + (255,))
    p = Pal()
    sheet("pointer.png", [im], p)
    jasc("pointer.pal", [None] + p.cols)


# ------------------------------------------------------------------ the wheel: an affine background of 8 bit tiles
FIRST = 80                                                       # palettes 5 to 12


def wheel_disc():
    art = M.disc().load()
    hub = Image.open(os.path.join(F.G, "roulette", "center.png"))
    key, per = {}, [[] for _ in range(21)]
    for y in range(128):
        for x in range(128):
            if art[x, y][3]:
                dx, dy = x - 63.5, y - 63.5
                k = int((math.degrees(math.atan2(dx, -dy)) + 9) % 360 // 18)
                if math.hypot(dx, dy) < 28 and hub.getpixel((x - 32, y - 32)):
                    k = 20
                key[x, y] = k, art[x, y][:3]
                if art[x, y][:3] not in per[k]:
                    per[k].append(art[x, y][:3])
    start, pal = [], []
    for k in range(21):
        start.append(FIRST + len(pal))
        pal += per[k]
    start.append(FIRST + len(pal))
    assert len(pal) <= 128, len(pal)
    tiles, cells = [bytes(64)], []
    for ty in range(16):
        for tx in range(16):
            t = bytes(start[key[p][0]] + per[key[p][0]].index(key[p][1]) if p in key else 0 for j in range(8) for p in ((tx * 8 + i, ty * 8 + j) for i in range(8)))
            if t not in tiles:
                tiles.append(t)
            cells.append(tiles.index(t))
    assert len(tiles) <= 256
    im = Image.new("P", (128, -(-len(tiles) // 16) * 8), 0)
    im.putpalette([0] * (FIRST * 3) + [v for c in pal for v in c] + [0] * (768 - FIRST * 3 - len(pal) * 3))
    d = im.load()
    for n, t in enumerate(tiles):
        for q, v in enumerate(t):
            d[n % 16 * 8 + q % 8, n // 16 * 8 + q // 8] = v
    im.save(os.path.join(OUT, "wheel_disc.png"))
    open(os.path.join(OUT, "wheel_disc.bin"), "wb").write(bytes(cells))
    jasc("wheel_disc.pal", pal, 128)
    print("wheel disc", len(tiles), "tiles,", len(pal), "colours")
    return start


BULBS = ((254, 254, 254), (164, 98, 25))                         # told apart from white and dark gold so that they can be swapped


def wheel_room():
    s = Screen(MINT)
    cx, cy, R = 87.5, 79.5, M.R
    for y in range(12, 144):
        for x in range(176):
            dx, dy = x - cx, y - cy
            d = math.hypot(dx, dy)
            if d > R + 4:
                if math.hypot(dx - 3, dy - 3) <= R + 4:
                    s.put(x, y, DEEP)
            elif d <= R - 1:
                s.put(x, y, (255, 0, 255))
            else:
                s.put(x, y, INK if d > R + 3 or d <= R else GOLD if dx + dy < -20 else GOLDD if dx + dy < 40 else F.GOLDK)
    for k in range(20):
        a = math.radians(k * 18 + 9)
        x, y = round(cx + (R + 2) * math.sin(a)), round(cy - (R + 2) * math.cos(a))
        for i, j in ((0, 0), (1, 0), (0, 1), (1, 1)):
            s.put(x + i, y + j, BULBS[k % 2] if i + j < 2 else AMBER)
    return cabinet(s, None)


def lounge():
    s = M.lounge()
    for _, _, x in M.SEATS:
        for b in range(50, 53):
            for a in range(-12, 13):
                s.put(x + a, b, M.WOODL if b == 50 else M.WOOD)
    return cabinet(s, "POT")


CODES = {" ": 0x00, "!": 0xAB, "?": 0xAC, ".": 0xAD, "-": 0xAE, "'": 0xB4, ",": 0xB8, "/": 0xBA, "x": 0xB9, ":": 0xF0, "+": 0x2E, "<": 0x7B, ">": 0x7C}


def header(start, bulb_pals):
    codes = dict(CODES)
    codes.update({chr(65 + i): 0xBB + i for i in range(26)}), codes.update({chr(48 + i): 0xA1 + i for i in range(10)})
    lines = ["// Written by dev_scripts/juran_casino/games/assets.py", "", "enum", "{", "    UI_CLEAR,"] + ["    UI_%s," % n for n in UI_NAMES] + ["};", "",
             "// The cabinet's lettering: how wide each character is, then its seven rows, the left pixel in the lowest bit",
             "static const struct { u8 code, width, rows[7]; } sCapitals[] =", "{"]
    for ch, c in sorted(codes.items(), key=lambda v: v[1]):
        g = FONT[ch]
        lines.append("    {0x%02X, %d, {%s}}, // %s" % (c, len(g[0]), ", ".join("0x%02X" % sum(1 << i for i, v in enumerate(r) if v == "#") for r in g), ch if ch != " " else "space"))
    lines += ["};", "", "static const u8 sVoltorbIcon[10][10] =", "{"]
    for r in M.BALL.split():
        lines.append("    {%s}," % ", ".join({".": "0", "#": "UI_BLACK", "r": "UI_RED", "w": "UI_PALE"}[c] for c in r))
    lines += ["};", "", "// Where each wedge's own colours start in the background palettes, so the others can be dimmed. The last two bound the hub's",
              "static const u8 sWedgeColors[WHEEL_WEDGES + 2] = {%s};" % ", ".join(map(str, start)), "",
              "// The two colours the rim's bulbs take turns with, in these background palettes",
              "#define BULB_COLOR_A 14", "#define BULB_COLOR_B 15", "static const u8 sBulbPalettes[] = {%s};" % ", ".join(map(str, bulb_pals)), ""]
    open(os.path.join(ROOT, "src", "data", "casino_games.h"), "w").write("\n".join(lines))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    backdrop("blackjack", cabinet(M.table(), "WIN")), backdrop("liars_dice", lounge())
    bulbs = backdrop("wheel", wheel_room(), BULBS)
    cards(), dice(), cup(), people(), chips(), digits(), pointer()
    jasc("ui.pal", [None] + UI)
    header(wheel_disc(), bulbs)
