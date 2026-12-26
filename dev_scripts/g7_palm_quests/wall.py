"""Mockups: pictures on the findings wall in the Kantu Falls visitor centre (G7). Nothing here touches the game.

V1  one long frame of six panes over the bare wall (cells 14-19), in the grammar of the room's own window picture;
    each pane is a close-up of that finding's Pokémon. Panes stay blank until Palm hears the finding.
V2  six pinned photographs over the whole right wall (cells 12-20, so the two pot plants go), each a whole Pokémon.
Each look is also shown remapped into the room's palettes, 8x8 tile by tile, as it would have to be in the game.
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "water_plant")]
import layout_view  # noqa: E402
import minis  # noqa: E402

OUT = os.path.join(HERE, "mockups")
LID = "LAYOUT_KANTU_FALLS_VISITOR_CENTRE"
NAVY, WOOD, WOOD_D, WALL, WALL_D, WHITE, CARD = (66, 74, 107), (222, 165, 107), (189, 132, 82), (156, 189, 173), \
    (115, 148, 132), (255, 255, 255), (231, 231, 231)
PEOPLE = os.path.join(layout_view.kit.ROOT, "graphics/object_events/pics/people")
FONT = ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial Bold.ttf", 15)
SMALL = ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial.ttf", 13)
POT_CELLS = [(13, 2), (20, 2)]


def person(name, frame, flip=False):
    im = Image.open(os.path.join(PEOPLE, name))
    pal = im.getpalette()
    h = im.height
    w = 16 if im.width % 16 == 0 and h == 32 else h
    px = im.load()
    out = Image.new("RGBA", (w, h))
    o = out.load()
    for y in range(h):
        for x in range(w):
            i = px[frame * w + x, y]
            if i:
                o[x, y] = tuple(pal[i * 3:i * 3 + 3]) + (255,)
    return out.transpose(Image.FLIP_LEFT_RIGHT) if flip else out


def room(drop_pots=False):
    def edit(g):
        if drop_pots:
            for x, y in POT_CELLS:
                g[y][x] = g[y][17]   # the bare skirting beside them
    return layout_view.render(LID, edit=edit).convert("RGBA")


def rect(d, box, c):
    d.rectangle(box, fill=c)


def v1(im, heard):
    """six panes 13 x 19 in one frame, x 225-318, y 8-33 (the window picture's rows)"""
    d = ImageDraw.Draw(im)
    x0, x1 = 225, 318
    rect(d, (x0, 8, x1, 33), NAVY)
    rect(d, (x0 + 1, 9, x1 - 1, 31), WOOD)
    rect(d, (x0 + 1, 32, x1 - 1, 32), WOOD_D)
    for i in range(6):
        px = x0 + 3 + i * 15
        if i in heard:
            im.alpha_composite(minis.picture(i, 13, 19), (px, 11))
        else:
            rect(d, (px, 11, px + 12, 29), CARD)
    return im


def v2(im, heard):
    """six photographs 22 x 26 (white card, window 20 x 20) pinned 24 px apart over cells 12-20, staggered"""
    d = ImageDraw.Draw(im)
    for i in range(6):
        x = 192 + 1 + i * 24
        y = 6 if i % 2 == 0 else 9
        if i not in heard:
            rect(d, (x + 10, y + 1, x + 11, y + 2), WALL_D)      # the pin's hole, waiting
            continue
        rect(d, (x + 1, y + 1, x + 22, y + 26), WALL_D)          # wall shadow, right and below
        rect(d, (x, y, x + 21, y + 25), WHITE)
        rect(d, (x + 21, y + 1, x + 21, y + 25), CARD)            # card edge, unlit side
        rect(d, (x + 1, y + 25, x + 21, y + 25), CARD)
        im.alpha_composite(minis.picture(i, 20, 20, whole=True), (x + 1, y + 1))
        rect(d, (x + 10, y - 1, x + 11, y), (206, 66, 66))       # pin
        rect(d, (x + 10, y - 1, x + 10, y - 1), (247, 173, 198))
    return im


def palettes():
    pr = layout_view.pair(LID)
    used = set()
    for m in pr.s.metatiles:
        for e in m:
            used.add(e >> 12)
    return [(n, pr.pal(n)) for n in sorted(used)]


def known_tiles():
    """every 8x8 tile the room's two tilesets can already show, as colours, flips included"""
    pr = layout_view.pair(LID)
    seen = set()
    for n in list(range(512)) + list(range(512, 512 + len(pr.s.metatiles))):
        for e in pr.meta(n)[:4]:
            t = pr.tile(e & 1023)
            pal = pr.pal(e >> 12)
            rows = [[pal[c] for c in r] for r in t]
            for v in (rows, rows[::-1], [r[::-1] for r in rows], [r[::-1] for r in rows[::-1]]):
                seen.add(tuple(c for r in v for c in r))
    return seen


def budget():
    pr = layout_view.pair(LID)
    used = set()
    for m in pr.s.metatiles:
        for e in m:
            if (e & 1023) >= 512:
                used.add(e & 1023)
    blank = sum(1 for m in pr.s.metatiles if not any(e & 1023 for e in m))
    return 496 - 512 + 512 - len([t for t in used if t < 1008]), blank


def remap(im, box):
    """each 8x8 tile of box (cells, aligned) to the one room palette that fits it best; returns stats"""
    pals = palettes()
    known = known_tiles()
    px = im.load()
    x0, y0, x1, y1 = box
    tiles = set()
    changed_tiles = changed_px = 0
    for ty in range(y0, y1, 8):
        for tx in range(x0, x1, 8):
            cols = [px[tx + x, ty + y][:3] for y in range(8) for x in range(8)]
            best = None
            for n, p in pals:
                cand = p
                err, out = 0, []
                for c in cols:
                    q = min(cand, key=lambda k: (k[0] - c[0]) ** 2 + (k[1] - c[1]) ** 2 + (k[2] - c[2]) ** 2)
                    err += (q[0] - c[0]) ** 2 + (q[1] - c[1]) ** 2 + (q[2] - c[2]) ** 2
                    out.append(q)
                if best is None or err < best[0]:
                    best = (err, n, out)
            err, n, out = best
            diff = sum(1 for a, b in zip(cols, out) if a != b)
            changed_px += diff
            changed_tiles += diff > 0
            for i, c in enumerate(out):
                px[tx + i % 8, ty + i // 8] = c + (255,)
            if tuple(out) not in known:
                tiles.add(tuple(out))
    return {"tiles": len(tiles), "tiles_off_palette": changed_tiles, "pixels_changed": changed_px}


def stage(look, heard, drop_pots, player=True, fit=None):
    im = room(drop_pots)
    look(im, heard)
    if fit is not None:
        fit.update(remap(im, WALLBOX))
    if player:
        im.alpha_composite(person("brendan/walking.png", 1), (16 * 16, 3 * 16 - 16))
    return im


def label(im, text, sub=None, scale=3):
    big = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    h = 26 + (18 if sub else 0)
    out = Image.new("RGBA", (big.width, big.height + h), (30, 32, 40, 255))
    out.alpha_composite(big, (0, h))
    d = ImageDraw.Draw(out)
    d.text((6, 4), text, font=FONT, fill=(255, 240, 200))
    if sub:
        d.text((6, 24), sub, font=SMALL, fill=(200, 205, 215))
    return out


def column(ims, gap=8, bg=(18, 18, 24, 255)):
    w = max(i.width for i in ims)
    out = Image.new("RGBA", (w, sum(i.height for i in ims) + gap * (len(ims) - 1)), bg)
    y = 0
    for i in ims:
        out.alpha_composite(i, (0, y))
        y += i.height + gap
    return out


def row(ims, gap=8, bg=(18, 18, 24, 255)):
    out = Image.new("RGBA", (sum(i.width for i in ims) + gap * (len(ims) - 1), max(i.height for i in ims)), bg)
    x = 0
    for i in ims:
        out.alpha_composite(i, (x, 0))
        x += i.width + gap
    return out


CROP = (6 * 16, 0, 21 * 16, 6 * 16)   # back wall, cells 6-20, rows 0-5
WALLBOX = (12 * 16, 0, 21 * 16, 3 * 16)


def main():
    os.makedirs(OUT, exist_ok=True)
    names = ", ".join("%d %s" % (i + 1, f[0]) for i, f in enumerate(minis.FINDINGS))
    sheets = []
    report = []
    for tag, look, pots, desc in (("V1", v1, False, "one frame, six close-ups, on the bare wall (cells 14-19); the plants stay"),
                                  ("V2", v2, True, "six pinned photographs over the whole right wall (cells 12-20); the two plants go")):
        panels = []
        for heard, when in (((), "before any finding"), ((0, 1, 3), "three findings heard"), (tuple(range(6)), "all six")):
            panels.append(label(stage(look, heard, pots).crop(CROP), "%s: %s" % (tag, when)))
        full = stage(look, tuple(range(6)), pots)
        st = {}
        rm = stage(look, tuple(range(6)), pots, fit=st)
        empty = {}
        stage(look, (), pots, fit=empty)
        st["tiles_empty"] = empty["tiles"]
        report.append((tag, st))
        panels.append(label(rm.crop(CROP), "%s, all six, as tiles in the room's own palettes (no palette is free)" % tag,
                            "%d new tiles with all six up, %d more for the empty state; %d of the wall's 8x8 tiles lose colour (%d pixels)"
                            % (st["tiles"], st["tiles_empty"], st["tiles_off_palette"], st["pixels_changed"])))
        sheets.append(label(column(panels), "%s  %s" % (tag, desc), scale=1))
        label(full, "%s in the whole room, all six heard" % tag, scale=3).save(os.path.join(OUT, "wall_%s_room.png" % tag.lower()))
    out = label(row(sheets, gap=16), "Findings wall pictures (mockup, not installed).  Panes left to right: " + names, scale=1)
    out.save(os.path.join(OUT, "wall_v1_v2.png"))
    for tag, st in report:
        print(tag, st)
    print("free tiles, blank metatiles in the room's tileset:", budget())
    print(os.path.join(OUT, "wall_v1_v2.png"))


if __name__ == "__main__":
    main()
