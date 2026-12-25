#!/usr/bin/env python3
"""Z2 mockups: four signs still written in English letters, redrawn in the game's invented alphabet
(dev_scripts/gateways/sign_font.txt). Nothing is installed; this only writes sheet.png beside it.

  ORCHARD  gTileset_ChanguAirport 0x3A7 0x3A9 0x3AB, over the terminal door (11..13, 14) of LAYOUT_CHANGU_AIRPORT
  JACKPOT  gTileset_JuranCasino 0x207-0x20A, cells (10..13, 0) of LAYOUT_JURAN_CASINO (the coin emblem stays)
  CU       gTileset_OrchardAvenue 0x227 and its nine twins (0x24B, 0x24F, ... the shop rows; same entries), every pillar
  CU       gTileset_MattShipCanteen 0x211 over 0x21F (the plate straddles both), at (2..6, 1..2) of the canteen

Words, by sound (the letters stand for sounds only, as on the gateway board):
  ORCHARD -> "otsad"   or-chad, the r silent as Tosa says it; ch as t + s. 5 letters, so it fits over the door
  JACKPOT -> "dakfot"  j as d, ck as k, p as f (the alphabet has no p)
  CU      -> "su"      "see-you"; the plate is 3 px tall, so the two letters are 3-row cuts of s and u (SMALL below)

V1 swaps the letters only, in the sign's present lettering style. V2 is the shading pass: letters lit from the top
left with a shadow down and right, sel-out frames (mid tone top and left, dark right and bottom) and at most a 1 px
wall shadow. Every pixel is drawn in the palette its 8x8 tile already uses; the script stops on any clash.

Tile counting is the install's: a changed 8x8 tile is redrawn in place when every metatile that uses it wants the
same new pixels, otherwise it needs a new slot (unless an existing tile, flips included, already has the pixels).
Free = no metatile in the set references the slot; secondary slots 496-511 are never counted.

usage: .venv/bin/python dev_scripts/z2_fixes/art/signs/signs.py
"""
import copy
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
for d in ("rail_tileset", "g3_city_hall", "tv_studio"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
from tsio import Pair            # noqa: E402
from common import sign_letters  # noqa: E402  7-row letters
from art3 import glyphs as cut5  # noqa: E402  the same letters cut to 5 rows (rows 2-4 merged)

FONT7 = sign_letters()
FONT5 = cut5()
# 3-row cuts for the pillar plate (8 x 5 inside its frame, as the old "CU"). Each keeps its letter's strokes:
# s: top bar, left stem, tail on the right (2 wide, as the old C);  u: two stems, the cup set right, the tail below
# (u is the plain cut: rows 0-1 / 2-4 / 5-6, columns 0 / 1-3 / 4, lit where half the cells are)
SMALL = {"s": ["##", "#.", ".#"], "u": ["#.#", ".##", ".#."]}
SCALE = 3


# ------------------------------------------------------------------ tilesets
def layout(name):
    raw = open(os.path.join(ROOT, "data", "layouts", name, "map.bin"), "rb").read()
    return struct.unpack("<%dH" % (len(raw) // 2), raw)


def tile_refs(pair):
    """secondary tile id -> [(metatile id, entry slot)] over every metatile of the set"""
    refs = {}
    for i, m in enumerate(pair.s.metatiles):
        for k, e in enumerate(m):
            if e & 0x3FF >= 512:
                refs.setdefault(e & 0x3FF, []).append((512 + i, k))
    return refs


def free_slots(pair):
    used = set(tile_refs(pair))
    return [512 + i for i in range(1, 496) if 512 + i not in used]


def flips(t):
    t = tuple(tuple(r) for r in t)
    h = tuple(tuple(r[::-1]) for r in t)
    return {t: (0, 0), h: (1, 0), tuple(t[::-1]): (0, 1), tuple(h[::-1]): (1, 1)}


def orient(t, hf, vf):
    t = [list(r[::-1]) if hf else list(r) for r in t]
    return t[::-1] if vf else t


def blank(pair, e):
    return not any(any(r) for r in pair.tile(e & 0x3FF))


def render(pair, mid):
    im = Image.new("RGB", (16, 16))
    pair.render_meta(im, mid, 0, 0)
    return im


# ------------------------------------------------------------------ drawing
class Canvas:
    """a sign piece (a grid of metatiles) as RGB, to draw on"""

    def __init__(self, pair, grid):
        self.grid = grid
        self.im = Image.new("RGB", (16 * len(grid[0]), 16 * len(grid)))
        for gy, row in enumerate(grid):
            for gx, mid in enumerate(row):
                pair.render_meta(self.im, mid, gx * 16, gy * 16)
        self.px = self.im.load()

    def copy(self):
        c = copy.copy(self)
        c.im = self.im.copy()
        c.px = c.im.load()
        return c

    def get(self, x, y):
        return self.px[x, y]

    def put(self, x, y, c):
        self.px[x, y] = c

    def erase(self, box, keep, fill):
        """every pixel in box (x0, y0, x1, y1 inclusive) that is not one of keep becomes fill"""
        x0, y0, x1, y1 = box
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if self.px[x, y] not in keep:
                    self.px[x, y] = fill


def lit_pixels(word, font, x, y, gap=1):
    """{(x, y): (letter index, row in letter)} for a word set at x, y"""
    out = {}
    for i, ch in enumerate(word):
        g = font[ch]
        for gy, row in enumerate(g):
            for gx, v in enumerate(row):
                if v == "#":
                    out[x + gx, y + gy] = (i, gy)
        x += len(g[0]) + gap
    return out


def width(word, font, gap=1):
    return sum(len(font[c][0]) for c in word) + gap * (len(word) - 1)


def drop_shadow(cv, lit, colour, inside, dx=1, dy=1):
    for (x, y) in lit:
        p = (x + dx, y + dy)
        if p not in lit and inside(*p):
            cv.put(*p, colour)


# ------------------------------------------------------------------ the four signs
W8 = (248, 248, 248)


def orchard(cv, v):
    # board: white top (y0), pale top face (y1), field y2-9, dark lip y10, grey outline round it; door glass below
    FIELD, PALE, DARK, OUT = (104, 144, 152), (152, 216, 208), (88, 120, 128), (72, 72, 72)
    cv.erase((1, 2, 46, 9), {FIELD}, FIELD)
    word = "otsad"
    x0 = 24 - (width(word, FONT5) + 1) // 2
    lit = lit_pixels(word, FONT5, x0, 3)
    for p in lit:
        cv.put(*p, W8)
    if v == 2:
        drop_shadow(cv, lit, DARK, lambda x, y: 1 < x < 46 and 2 <= y <= 9)
        for y in range(1, 10):           # the board's lit left edge and its shaded right edge
            cv.put(1, y, PALE)
            cv.put(46, y, DARK)
        shade = {(120, 192, 184): FIELD, (152, 216, 208): (120, 192, 184), W8: (216, 216, 216)}
        for x in range(2, 48):           # 1 px of shadow on the glass under the board, cast down and right
            c = cv.get(x, 12)
            cv.put(x, 12, shade.get(c, c))
    return cv


def jackpot(cv, v):
    # marquee: bulb frame round a maroon field (x2-61, y5-12) under a navy line (y4)
    FIELD, PALE, GOLD, BROWN, WHITE = (90, 24, 49), (255, 238, 139), (230, 180, 57), (172, 115, 32), (255, 255, 255)
    cv.erase((2, 5, 61, 12), {FIELD}, FIELD)
    word, gap = "dakfot", 2
    font, y0, pale_rows = (FONT5, 6, 3) if v == 1 else (FONT7, 5, 3)
    x0 = 32 - width(word, font, gap) // 2
    lit = lit_pixels(word, font, x0, y0, gap)
    if v == 1:                           # as now: pale face over gold, a brown edge under every stroke
        drop_shadow(cv, lit, BROWN, lambda x, y: 2 <= x <= 61 and 5 <= y <= 12, dx=0)
    else:                                # taller letters, shadow down and right, a glint at each letter's top left
        drop_shadow(cv, lit, BROWN, lambda x, y: 2 <= x <= 61 and 5 <= y <= 12)
    for p, (i, row) in lit.items():
        cv.put(*p, PALE if row < pale_rows else GOLD)
    if v == 2:
        for i in range(len(word)):
            first = min((q for q, (j, r) in lit.items() if j == i and r == 0))
            cv.put(*first, WHITE)
    return cv


def cu_plate(roles, top):
    """the pillar plate: frame x3-12, y top..top+6; teal inside x4-11; letters 3 rows at top+2"""
    def draw(cv, v):
        R = roles
        cv.erase((4, top + 1, 11, top + 5), {R["field"]}, R["field"])
        lit = {}
        x = 5
        for i, ch in enumerate("su"):
            for gy, row in enumerate(SMALL[ch]):
                for gx, c in enumerate(row):
                    if c == "#":
                        lit[x + gx, top + 2 + gy] = (i, gy)
            x += len(SMALL[ch][0]) + 1
        if v == 2:                       # too small for a letter shadow: two-tone letters instead
            for x in range(3, 13):       # sel-out frame: mid tone top and left, dark right and bottom
                cv.put(x, top, R["mid"])
            for y in range(top, top + 7):
                cv.put(3, y, R["mid"])
            darker = {R["face"]: R["shade"], R["shade"]: R["mid"]}
            for x in range(4, 14):       # 1 px wall shadow, down and right of the plate
                cv.put(x, top + 7, darker.get(cv.get(x, top + 7), cv.get(x, top + 7)))
            for y in range(top + 1, top + 7):
                cv.put(13, y, darker.get(cv.get(13, y), cv.get(13, y)))
        for p, (i, row) in lit.items():
            cv.put(*p, R["white"] if v == 1 or row == 0 else R["face"])
        return cv
    return draw


SIGNS = [
    dict(key="orchard", title="ORCHARD over the Changu Airport terminal door",
         spells='"otsad" (or-chad)', primary="primary/general", secondary="secondary/changu_airport",
         layout="ChanguAirport", grids=[[[0x3A7, 0x3A9, 0x3AB]]], draw=orchard, crop=(7, 11, 10, 6)),
    dict(key="jackpot", title="JACKPOT on the Juran casino wall",
         spells='"dakfot" (dak-fot)', primary="primary/building", secondary="secondary/juran_casino",
         layout="JuranCasino", grids=[[[0x207, 0x208, 0x209, 0x20A]]], draw=jackpot, crop=(5, 0, 14, 4)),
    dict(key="avenue", title="CU on the Orchard Avenue pillars",
         spells='"su" (see-you)', primary="primary/building", secondary="secondary/orchard_avenue",
         layout="ChanguAirport_OrchardAvenue", grids=[[[0x227]]], twins=True,
         draw=cu_plate(dict(field=(40, 112, 120), white=W8, face=(216, 224, 232), shade=(176, 184, 192),
                            mid=(128, 136, 152)), 4), crop=(0, 0, 10, 4)),
    dict(key="canteen", title="CU on Matt's ship canteen",
         spells='"su" (see-you)', primary="primary/general", secondary="secondary/matt_ship_canteen",
         layout="MattShip_Canteen", grids=[[[0x211], [0x21F]]],
         draw=cu_plate(dict(field=(41, 115, 123), white=(255, 255, 255), face=(222, 231, 239),
                            shade=(181, 189, 198), mid=(132, 140, 156)), 12), crop=(0, 0, 10, 5)),
]


# ------------------------------------------------------------------ cutting a drawing back into tiles
def cut(pair, grid, cv):
    """the drawing as tile pixels: {(metatile, entry slot): new tile pixels in the tile's own orientation}, palettes
    used, clashes. Each changed pixel goes into the topmost layer that draws in its quadrant."""
    want, clashes, pals = {}, [], set()
    old = Canvas(pair, grid)
    for gy, row in enumerate(grid):
        for gx, mid in enumerate(row):
            m = pair.meta(mid)
            for q in range(4):
                ox, oy = gx * 16 + q % 2 * 8, gy * 16 + q // 2 * 8
                changed = [(x, y) for y in range(8) for x in range(8)
                           if cv.get(ox + x, oy + y) != old.get(ox + x, oy + y)]
                if not changed:
                    continue
                slot = 4 + q if not blank(pair, m[4 + q]) else q
                e = m[slot]
                hf, vf, pal = e >> 10 & 1, e >> 11 & 1, e >> 12
                cols = pair.pal(pal)
                pals.add(pal)
                t = orient(pair.tile(e & 0x3FF), hf, vf)           # as seen on screen
                under = Image.new("RGB", (16, 16))
                if slot >= 4:
                    pair.render_entry(under, m[q], 0, 0, transparent=False)
                for x, y in changed:
                    c = cv.get(ox + x, oy + y)
                    if c in cols[1:]:
                        t[y][x] = cols.index(c, 1)
                    elif slot >= 4 and c == under.getpixel((x, y)):
                        t[y][x] = 0
                    else:
                        clashes.append((hex(mid), q, (x, y), c))
                want[mid, slot] = orient(t, hf, vf)
    return want, sorted(pals), clashes


def merge_duplicate(out):
    """frees a slot by pointing every user of a duplicate tile (flips included) at its twin; None if there is none"""
    refs = tile_refs(out)
    seen = {}
    for i, t in enumerate(out.s.tiles[:496]):
        if 512 + i not in refs:
            continue
        twin = next((seen[k] + (f,) for k, f in flips(t).items() if k in seen), None)
        if twin is None:
            seen[tuple(tuple(r) for r in t)] = (512 + i,)
            continue
        keep, (hf, vf) = twin
        for mid, k in refs[512 + i]:
            m = list(out.s.metatiles[mid - 512])
            e = m[k]
            m[k] = keep | ((e >> 10 & 1) ^ hf) << 10 | ((e >> 11 & 1) ^ vf) << 11 | (e & 0xF000)
            out.s.metatiles[mid - 512] = tuple(m)
        return 512 + i
    return None


def plan(pair, want):
    """which tiles are redrawn in place and which need new slots; returns (new count, slots got by merging
    duplicates, patched pair)"""
    refs = tile_refs(pair)
    out = copy.deepcopy(pair)
    merged = 0
    by_tile = {}
    for (mid, slot), t in want.items():
        by_tile.setdefault(pair.meta(mid)[slot] & 0x3FF, {})[mid, slot] = t
    existing = {}
    for i, t in enumerate(pair.s.tiles[:496]):
        for k, f in flips(t).items():
            existing.setdefault(k, (512 + i, f))
    free = free_slots(pair)
    new = 0
    added = {}
    for tid, changes in by_tile.items():
        old = pair.tile(tid)
        users = refs[tid]
        # what every user of this tile wants, in the tile's orientation
        wanted = {r: changes.get(r, old) for r in users}
        groups = {}
        for r, t in wanted.items():
            key = tuple(tuple(x) for x in t)
            groups.setdefault(key, []).append(r)
        unchanged = tuple(tuple(x) for x in old)
        order = sorted(groups, key=lambda k: k != unchanged)
        for n, key in enumerate(order):
            if key == unchanged:
                continue
            if n == 0:                                            # no user keeps the old pixels: redraw in place
                out.s.tiles[tid - 512] = [list(r) for r in key]
                continue
            hit = existing.get(key) or added.get(key)
            if hit is None:
                if not free:
                    free.append(merge_duplicate(out))
                    assert free[0], "no free tile and no duplicate to merge"
                    merged += 1
                slot = free.pop(0)
                new += 1
                while len(out.s.tiles) <= slot - 512:
                    out.s.tiles.append([[0] * 8 for _ in range(8)])
                out.s.tiles[slot - 512] = [list(r) for r in key]
                for k, f in flips(key).items():
                    added.setdefault(k, (slot, f))
                hit = (slot, (0, 0))
            slot, (hf, vf) = hit
            for mid, k in groups[key]:
                m = list(out.s.metatiles[mid - 512])
                e = m[k]
                ohf, ovf = e >> 10 & 1, e >> 11 & 1
                m[k] = slot | (ohf ^ hf) << 10 | (ovf ^ vf) << 11 | (e & 0xF000)
                out.s.metatiles[mid - 512] = tuple(m)
    return new, merged, out


# ------------------------------------------------------------------ the sheet
def crop(pair, sign):
    lay = [l for l in __import__("json").load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
           if l and l["blockdata_filepath"] == "data/layouts/%s/map.bin" % sign["layout"]][0]
    cells, W = layout(sign["layout"]), lay["width"]
    x0, y0, w, h = sign["crop"]
    im = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            pair.render_meta(im, cells[(y0 + y) * W + x0 + x] & 0x3FF, x * 16, y * 16)
    return im


def big(im, s):
    return im.resize((im.width * s, im.height * s), Image.NEAREST)


def expand(sign, pair):
    """Orchard Avenue: every metatile with the same entries as the first is the same sign"""
    if sign.get("twins"):
        m = pair.meta(sign["grids"][0][0][0])
        sign["grids"] = [[[512 + i]] for i, n in enumerate(pair.s.metatiles) if n == m]
    return sign


def version(sign, pair, v):
    """draws version v (1 or 2) over the art in `pair`; returns (canvases, wanted tiles, palettes, new tiles,
    slots got by merging, patched pair). The patched pair is what an install writes."""
    want, pals, clashes = {}, set(), []
    cvs = []
    for g in sign["grids"]:
        cv = sign["draw"](Canvas(pair, g), v)
        cvs.append(cv)
        w, p, c = cut(pair, g, cv)
        want.update(w)
        pals |= set(p)
        clashes += c
    assert not clashes, clashes
    new, merged, p2 = plan(pair, want)
    for g, cv in zip(sign["grids"], cvs):          # the patched tileset must draw exactly what was drawn
        assert Canvas(p2, g).im.tobytes() == cv.im.tobytes(), sign["key"]
    return cvs, want, pals, new, merged, p2


PAD, CAP = 16, 22


def close_zoom(sign):
    return 6 if sign["key"] in ("orchard", "jackpot") else 8


def boxes():
    """where each map panel sits on the sheet: {(sign key, version): (x, y, w, h)}, from the layout alone"""
    sizes = [((s["crop"][2] * 16 * SCALE, s["crop"][3] * 16 * SCALE),
              (len(s["grids"][0][0]) * 16 * close_zoom(s), len(s["grids"][0]) * 16 * close_zoom(s))) for s in SIGNS]
    colw = max(max(m[0], c[0]) for m, c in sizes)
    out, y = {}, 40
    for s, (m, c) in zip(SIGNS, sizes):
        y += CAP + 6
        for v in range(3):
            out[s["key"], v] = (PAD + v * (colw + PAD), y, m[0], m[1])
        y += m[1] + 6 + c[1] + CAP + PAD * 2
    return out


def main():
    font = ImageFont.load_default(size=15)
    small = ImageFont.load_default(size=13)
    rows, report = [], []
    for sign in SIGNS:
        pair = Pair(sign["primary"], sign["secondary"])
        expand(sign, pair)
        free = len(free_slots(pair))
        panels = []
        for v in (0, 1, 2):
            if v == 0:
                p2, line = pair, "now"
                cvs = [Canvas(pair, g) for g in sign["grids"]]
            else:
                cvs, want, pals, new, merged, p2 = version(sign, pair, v)
                ntiles = len({pair.meta(m)[k] & 0x3FF for m, k in want})
                room = "%d free" % free + (", %d got by merging a duplicate" % merged if merged else "")
                line = "V%d: %d 8x8 tiles redrawn, %d new (%s), pal %s, 0 clashes" % (
                    v, ntiles, new, room, "/".join(str(x) for x in sorted(pals)))
                report.append("%s V%d: %d tiles redrawn, %d new, %s, pal %s" % (
                    sign["key"], v, ntiles, new, room, sorted(pals)))
            mapim = big(crop(p2, sign), SCALE)
            close = big(cvs[0].im, close_zoom(sign))
            panels.append((mapim, close, line))
        rows.append((sign, panels))

    pad, cap = PAD, CAP
    where = boxes()
    colw = max(max(m.width, c.width) for _, ps in rows for m, c, _ in ps)
    H = 40
    for _, ps in rows:
        H += cap + 6 + max(m.height for m, _, _ in ps) + 6 + max(c.height for _, c, _ in ps) + cap + pad * 2
    sheet = Image.new("RGB", (pad + 3 * (colw + pad), H), (40, 40, 48))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 12), "Z2 signs in the invented alphabet: now | V1 (letters swapped) | V2 (shading pass). Map at 3x, "
           "close-up below. Mockup only.", fill=(232, 232, 232), font=font)
    y = 40
    for sign, ps in rows:
        d.text((pad, y), "%s  spells %s" % (sign["title"], sign["spells"]), fill=(248, 216, 120), font=font)
        y += cap + 6
        mh = max(m.height for m, _, _ in ps)
        ch = max(c.height for _, c, _ in ps)
        for i, (m, c, line) in enumerate(ps):
            x = pad + i * (colw + pad)
            assert where[sign["key"], i] == (x, y, m.width, m.height)
            sheet.paste(m, (x, y))
            sheet.paste(c, (x, y + mh + 6))
            d.text((x, y + mh + 6 + ch + 4), line, fill=(200, 200, 210), font=small)
        y += mh + 6 + ch + cap + pad * 2
    out = os.path.join(HERE, "sheet.png")
    sheet.save(out)
    print(out)
    print("\n".join(report))


if __name__ == "__main__":
    main()
