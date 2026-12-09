"""
Pokétopia Pass STAMPS: passport ink stamps replace the coin symbols. Look B approved 2026-12-09.

Each facility has its own stamp shape (like each country's border stamp) and (look A only) ink colour:
    spire   peaked (tower)      blue        club     double circle     purple
    garden  scalloped (flower)  green       market   ticket (notched)  red
    factory octagon (nut)       ochre       dungeon  arch (doorway)    brown
A stamp = double ink rule in the shape + facility pictogram + short name, upright but nudged a pixel or two
off-centre in its space, with ink wear (a lighter ink tone + a few dropped pixels, only on the rules).

Grades, two looks were reviewed:
    A  "seal": silver = the facility's ink stamp; gold = the same stamp + a gold foil seal on its corner
    B  "ink":  silver = the stamp in slate ink; gold = the stamp in gold ink with a star rule   <- APPROVED
Look B's inks are the pass palette's own INK / INK_SOFT and GOLD_DARK / GOLD, so in the ROM stamps are parts
blitted into the page windows (export_pass.py), no extra palette.
"""
import math
from PIL import Image
from kit import Canvas, snap
import kit_ext as K
from battle_ext import silhouette
from gamefont import draw_text, text_width
import pass_art as P

# ink (dark, wear) per facility
INKS = {
    "spire": ((40, 80, 168), (112, 144, 208)),
    "club": ((112, 48, 152), (168, 120, 200)),
    "garden": ((40, 120, 64), (112, 176, 120)),
    "market": ((184, 48, 56), (224, 128, 120)),
    "factory": ((160, 112, 16), (208, 168, 88)),
    "dungeon": ((120, 64, 40), (176, 128, 96)),
}
SLATE_INK = ((40, 40, 64), (112, 112, 136))      # = pass palette INK, INK_SOFT
GOLD_INK = ((216, 128, 32), (248, 208, 88))      # = pass palette GOLD_DARK, GOLD
SEAL = ((248, 240, 168), (248, 200, 72), (200, 120, 24), (128, 72, 24))   # light, face, dark, rim
FAINT = (208, 200, 168)          # PAPER_SHADE: unearned outline

SHAPES = {"spire": "peak", "club": "circle", "garden": "scallop", "market": "ticket",
          "factory": "octagon", "dungeon": "arch"}
# Tilting at GBA scale breaks the pictogram + name (tried -4..4 deg), so stamps stay upright and are nudged instead.
NUDGE = {"spire": (0, 0), "club": (1, 1), "garden": (-1, 0), "market": (0, 1), "factory": (1, 0),
         "dungeon": (-1, 1)}


def inside(shape, u, v, a, b):
    """Is local point (u, v) (centre-relative, px) inside the shape with half-sizes a x b?"""
    if shape == "circle":
        return (u / a) ** 2 + (v / b) ** 2 <= 1.0
    if shape == "scallop":
        ang = math.atan2(v / b, u / a)
        r = 1.0 - 0.07 * (0.5 + 0.5 * math.cos(ang * 12))
        return (u / a) ** 2 + (v / b) ** 2 <= r * r
    if shape == "octagon":
        c = 0.3
        return abs(u) <= a and abs(v) <= b and abs(u) / a + abs(v) / b <= 2 - c
    if shape == "ticket":
        if abs(u) > a or abs(v) > b:
            return False
        n = 4.0                      # notch radius at each corner
        for sx in (-1, 1):
            for sy in (-1, 1):
                if math.hypot(u - sx * a, v - sy * b) < n:
                    return False
        return True
    if shape == "arch":
        if abs(u) > a or v > b:
            return False
        top = -b + a * 0.9
        if v >= top:
            return True
        return (u / a) ** 2 + ((v - top) / (a * 0.9)) ** 2 <= 1.0
    if shape == "peak":
        if abs(u) > a or v > b or v < -b:
            return False
        shoulder = -b + a * 0.75
        return v >= shoulder - (a - abs(u)) * 0.75
    raise ValueError(shape)


def _ring_mask(shape, w, h, inset):
    """Pixels of the shape inset by `inset` px whose 4-neighbour falls outside it: a 1 px outline."""
    a, b = w / 2 - 0.5 - inset, h / 2 - 0.5 - inset
    cx, cy = w / 2, h / 2

    def ins(x, y):
        return inside(shape, x + 0.5 - cx, y + 0.5 - cy, a, b)
    out = set()
    for y in range(h):
        for x in range(w):
            if ins(x, y) and not (ins(x - 1, y) and ins(x + 1, y) and ins(x, y - 1) and ins(x, y + 1)):
                out.add((x, y))
    return out


def _hash(x, y, k):
    n = (x * 374761393 + y * 668265263 + k * 2147483647) & 0xFFFFFFFF
    n = (n ^ (n >> 13)) * 1274126177 & 0xFFFFFFFF
    return (n ^ (n >> 16)) & 0xFF


def _text_box(name):
    im = Image.new("P", (80, 20), 0)
    draw_text(Canvas(im), 0, 0, name, 1, None, font="small")
    return im.getbbox()      # x0, y0, x1, y1


def stamp_local(fkey, w=44, h=34, label=True, dashed=False):
    """Untilted stamp as a set of (x, y) -> 1 (ink) in a w x h box."""
    shape = SHAPES[fkey]
    ink = {}
    for inset in (0, 2):
        for (x, y) in _ring_mask(shape, w, h, inset):
            if dashed and ((x + y) // 2) % 2:
                continue
            ink[(x, y)] = 2        # rule (wears)
    if dashed:
        return ink
    im = Image.new("P", (w, h), 0)
    cv = Canvas(im)
    pw, ph = P.pict_size(fkey)
    name = P.FAC[fkey]["short"]
    if label:
        bx0, by0, bx1, by1 = _text_box(name)
        th = by1 - by0
        top = {"peak": 9, "arch": 7}.get(shape, 5)
        bottom = h - 5
        gap = max(1, (bottom - top - ph - th) // 3)
        py = top + gap
        silhouette(cv, (w - pw) // 2, py, P.PICT[fkey], 1, None)
        draw_text(cv, (w - (bx1 - bx0)) // 2 - bx0, py + ph + gap - by0, name, 1, None, font="small")
    else:
        silhouette(cv, (w - pw) // 2, (h - ph) // 2 + (1 if shape in ("arch", "peak") else 0), P.PICT[fkey], 1, None)
    px = im.load()
    for y in range(h):
        for x in range(w):
            if px[x, y]:
                ink[(x, y)] = 1
    return ink


def tones(fkey, grade="silver", look="B", w=44, h=34, label=True, wear=True):
    """{(x, y): "D" (ink) | "L" (worn ink) | "F" (faint, unearned)} for a w x h stamp."""
    if grade == "none":
        ink = stamp_local(fkey, w, h, dashed=True)
        for k in stamp_local(fkey, w, h, label=label):
            ink.setdefault(k, 1)
        return {k: "F" for k in ink}
    ink = stamp_local(fkey, w, h, label=label)
    if look == "B" and grade == "gold":
        # star rule: dots between the two rules
        for (x, y) in _ring_mask(SHAPES[fkey], w, h, 1):
            if (x * 3 + y * 5) % 4 == 0:
                ink[(x, y)] = 2
    out = {}
    seed = sum(map(ord, fkey))
    for (x, y), c in ink.items():
        r = _hash(x, y, seed) if (wear and c == 2) else 255
        if r < 8:
            continue                                  # dropped pixel
        out[(x, y)] = "L" if r < 48 else "D"
    return out


def render(fkey, grade="silver", look="B", w=44, h=34, label=True, wear=True):
    """RGBA stamp (w x h). grade: silver / gold / none (dashed faint outline + faint pictogram).
    Look A's gold seal is a separate sprite (seal()) on the stamp's top-right corner."""
    if look == "A":
        dark, light = INKS[fkey]
    else:
        dark, light = SLATE_INK if grade == "silver" else GOLD_INK
    col = {"D": snap(dark), "L": snap(light), "F": snap(FAINT)}
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    for (x, y), t in tones(fkey, grade, look, w, h, label, wear).items():
        im.putpixel((x, y), col[t] + (255,))
    return im


def seal(size=15):
    """Gold foil seal: serrated rim, raised face, star."""
    light, face, dark, rim = [snap(c) for c in SEAL]
    im = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    c = size / 2
    R = size / 2 - 0.3
    for y in range(size):
        for x in range(size):
            dx, dy = x + 0.5 - c, y + 0.5 - c
            d = math.hypot(dx, dy)
            ang = math.atan2(dy, dx)
            rr = R - (1.0 if math.cos(ang * 10) < 0 else 0)
            if d > rr:
                continue
            lit = -(dx + dy) / (R * 1.4)
            if d > rr - 1:
                col = rim
            elif d > R - 3:
                col = light if lit > 0.2 else (face if lit > -0.3 else dark)
            else:
                col = face if lit > -0.2 else dark
            im.putpixel((x, y), col + (255,))
    # star
    star = ["..X..", ".XXX.", "XXXXX", ".XXX.", ".X.X."] if size >= 13 else [".X.", "XXX", "X.X"]
    sw = len(star[0])
    ox, oy = int(c - sw / 2 + 0.5), int(c - len(star) / 2 + 0.5)
    for r, row in enumerate(star):
        for q, ch in enumerate(row):
            if ch == "X":
                im.putpixel((ox + q, oy + r), light + (255,))
                if ox + q + 1 < size and oy + r + 1 < size and im.getpixel((ox + q + 1, oy + r + 1))[:3] != light:
                    im.putpixel((ox + q + 1, oy + r + 1), dark + (255,))
    return im


def rubber_stamp(fkey, grade, look="A"):
    """Status-row icon: the rubber-stamp pictogram in the stamp's ink (faint when not earned)."""
    rows = P.PICT["stamp"]
    if grade == "none":
        col = FAINT
    elif look == "A":
        col = INKS[fkey][0]
    else:
        col = (SLATE_INK if grade == "silver" else GOLD_INK)[0]
    im = Image.new("RGBA", (len(rows[0]), len(rows)), (0, 0, 0, 0))
    for r, row in enumerate(rows):
        for q, ch in enumerate(row):
            if ch == "X":
                im.putpixel((q, r), snap(col) + (255,))
    return im


def mini(fkey, grade, look="A"):
    """22x18 stamp without the name, for the MAP details and status rows."""
    if grade == "gold" and look == "A":
        return seal(15)
    return render(fkey, grade, look, w=20, h=16, label=False)
