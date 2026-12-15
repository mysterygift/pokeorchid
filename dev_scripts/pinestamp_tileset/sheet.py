"""Scenes on real ground, with the tile / palette / clash check the house rules ask for."""
from PIL import Image, ImageDraw, ImageFont
from core import *  # noqa: F401,F403
import town

GEN = tsio.Pair("primary/general", "secondary/tosa_port")
BG, FG, DIM, GOLD = (32, 32, 44), (232, 232, 232), (160, 160, 176), (248, 216, 120)
PALS = {n: GEN.pal(n)[1:] for n in range(6)}
PALS.update({6: town.house_palettes()[6], 7: town.house_palettes()[7]})
PALS.update({n: list(v.values()) for n, v in P.items()})
PALS[11] = GEN.pal(11)[1:]
TILES, BAD, BY, KEYS = set(), [], {}, {}
USED = set()


def font(n):
    return ImageFont.load_default(size=n)


def check(name, a):
    """record a's 8x8 tiles as palette slots (flips merged) and any tile no single palette can hold"""
    mine = set()
    for ty in range(0, a.h, 8):
        for tx in range(0, a.w, 8):
            t = [[a.get(tx + x, ty + y) for x in range(8)] for y in range(8)]
            cols = {c for r in t for c in r if c}
            if not cols:
                continue
            fit = [n for n, p in PALS.items() if cols <= set(p)]
            if not fit:
                best = min(PALS, key=lambda n: len(cols - set(PALS[n])))
                BAD.append((name, tx, ty, best, sorted(cols - set(PALS[best]))))
                continue
            keys = []
            for n in fit:
                s = [[PALS[n].index(c) + 1 if c else 0 for c in r] for r in t]
                keys.append(min(tuple(map(tuple, k)) for k in (s, [r[::-1] for r in s], s[::-1], [r[::-1] for r in s[::-1]])))
            hit = [i for i, k in enumerate(keys) if k in TILES]
            i = hit[0] if hit else 0
            USED.add(fit[i])
            if not hit:
                mine.add(keys[0])
            TILES.add(keys[i])
            KEYS.setdefault(name, set()).add(keys[i])
    BY[name] = BY.get(name, 0) + len(mine)
    return a


def ground(w, h, sand=()):
    """grass, with sand cells where asked (autotiled from General's path)"""
    im = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            m = 1
            if (x, y) in sand:
                n, s, e, o = [(x + i, y + j) in sand or not (0 <= x + i < w and 0 <= y + j < h)
                              for i, j in ((0, -1), (0, 1), (1, 0), (-1, 0))]
                m = 0x121 + (0 if n and s else -8 if not n else 8) + (0 if e and o else -1 if not o else 1)
            GEN.render_meta(im, m, x * 16, y * 16)
    return im


def paste(im, a, x, y):
    for j in range(a.h):
        for i in range(a.w):
            c = a.px[j][i]
            if c and 0 <= x + i < im.width and 0 <= y + j < im.height:
                im.putpixel((x + i, y + j), c)
    return im


def npc(im, name, cx, cy, frame=0):
    """a 16x32 overworld sprite standing on cell cx, cy"""
    s = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people", name))
    f = s.crop((frame * 16, 0, frame * 16 + 16, 32)); rgb = f.convert("RGB")
    for y in range(32):
        for x in range(16):
            if f.getpixel((x, y)) and 0 <= cx * 16 + x < im.width and 0 <= cy * 16 - 16 + y < im.height:
                im.putpixel((cx * 16 + x, cy * 16 - 16 + y), rgb.getpixel((x, y)))


def board(path, title, sub, cells, scale=3, width=1500):
    """cells: [(caption, 1x image)] flowed left to right"""
    gap, x, y, rowh, place = 14, 14, 66, 0, []
    for cap, im in cells:
        w, h = im.width * scale, im.height * scale
        if x + w > width and x > gap:
            x, y, rowh = gap, y + rowh + 22 + gap, 0
        place.append((cap, im, x, y)); x += max(w, int(font(14).getlength(cap))) + gap; rowh = max(rowh, h)
    out = Image.new("RGB", (max(p[2] + p[1].width * scale for p in place) + gap, y + rowh + 22 + gap), BG)
    d = ImageDraw.Draw(out)
    d.text((gap, 8), title, fill=FG, font=font(24)), d.text((gap, 38), sub, fill=DIM, font=font(14))
    for cap, im, x, y in place:
        d.text((x, y), cap, fill=GOLD, font=font(14))
        out.paste(im.resize((im.width * scale, im.height * scale), Image.NEAREST), (x, y + 22))
    out.save(path)
    return out
