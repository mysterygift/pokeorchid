"""Team Torrent logo concepts A-D, V1 and V2, at battle-transition size.

    .venv/bin/python dev_scripts/team_torrent_logo/concepts.py

Writes 01_concepts_v1_v2.png and, per concept, out/<c>_v2_tiles.png +
out/<c>_v2.bin (the tileset/tilemap pair that would replace team_aqua.png/.bin)
so tile counts are real. Mockups only; nothing in graphics/ is touched.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
from gbalogo import load_logo, grid_to_image, pack, write_tileset, write_bin, OUT, EVIL
from shapes import Canvas, bezier, arc, to_indices

CX = 120


def concept_a(v):
    """A, 'Falling T': Aqua's mark turned into a T. The bone knobs move to the
    ends of a crossbar, the ring stays with a falling-drop hole, and Aqua's
    crest spike now points down as the rushing current."""
    c = Canvas()
    if v == 1:
        c.rrect(56, 22, 184, 46, 6)
        c.circle(52, 23, 13)
        c.circle(52, 46, 13)
        c.ellipse(CX, 70, 50, 40)
        left = bezier((84, 92), (104, 112), (114, 128), (120, 158))
        c.poly(left + [(120, 92)])
    else:
        # crossbar arches like a crest of water: thicker in the middle
        top = bezier((58, 26), (80, 18), (100, 15), (CX, 14))
        bot = bezier((CX, 50), (100, 48), (80, 46), (58, 44))
        c.poly(top + bot)
        # bone knobs: two lobes, a neck, and a notch between them
        c.circle(50, 24, 12)
        c.circle(50, 46, 12)
        c.rect(52, 26, 62, 44)
        c.circle(37, 35, 5, on=False)
        # ring, a little narrower than V1 so it reads as Aqua's ring
        c.ellipse(CX, 72, 46, 37)
        # spike: Aqua's crest, flipped, sides drawn concave
        left = bezier((86, 94), (104, 114), (115, 130), (120, 157))
        c.poly(left + [(120, 94)])
    # drop-shaped hole, point down: the falling drop
    r = 15 if v == 1 else 14
    hy = 60 if v == 1 else 64
    c.circle(CX, hy, r, on=False)
    c.poly(bezier((CX - r, hy + 1), (CX - r + 3, hy + 12), (CX - 5, hy + 20), (CX, hy + 30)) + [(CX, hy)], on=False)
    c.mirror()
    return c


def concept_b(v):
    """B, 'Split Drop': one big water drop, with Aqua's crest spike as its
    point, and a T cut through its face where Aqua has the oval: a bar that
    rolls like a wave and a stem that falls to a point."""
    import math
    c = Canvas()
    cy, r = 96, 56
    c.circle(CX, cy, r)
    tip = (CX, 3)
    side = bezier(tip, (CX - 6, 30), (CX - 30, 46), (CX - r + 2, cy - 12))
    c.poly([tip] + side + [(CX, cy)])
    bw = 8 if v == 1 else 9          # half-thickness of the cut
    hw = 38 if v == 1 else 36        # half-width of the bar
    by = 80
    amp = 0                          # an arched bar read as a moustache, so it stays straight
    xs = [CX - hw + i for i in range(0, hw + 1)]
    wave = lambda x: amp * (1 - math.cos((x - (CX - hw)) / hw * math.pi / 2 * 2)) / 2
    topline = [(x, by - bw + amp - wave(x)) for x in xs]
    botline = [(x, by + bw + amp - wave(x)) for x in xs[::-1]]
    c.poly(topline + botline, on=False)
    c.circle(CX - hw, by + amp, bw, on=False)
    if v == 1:
        c.rect(CX - bw, by, CX, 136, on=False)
    else:
        # the stem falls to a point, like the spike of Falling T
        c.poly([(CX - bw, by)] + bezier((CX - bw, 112), (CX - bw, 126), (CX - 4, 134), (CX, 142)) + [(CX, by)], on=False)
    c.mirror()
    return c


def concept_c(v):
    """C, 'Cascade': a downward shield crest, its top a wave crest with bone
    knobs at the corners, and three chevrons stepping down it: water falling
    in steps."""
    c = Canvas()
    top, bot = 24, 156
    left = bezier((52, top), (52, 82), (88, 124), (CX, bot))
    c.poly([(CX, top), (52, top)] + left + [(CX, bot)])
    if v == 2:
        # the top edge dips to a crest in the middle
        c.poly(bezier((64, 24), (90, 24), (108, 30), (CX, 34)) + [(CX, 20), (64, 20)], on=False)
    # bone knobs on the top corners, two lobes like Aqua's feet
    c.circle(48, 22, 12)
    c.circle(66, 14, 10)
    c.rect(48, 18, 70, 26)
    th = 14 if v == 1 else 13
    for i, y in enumerate((50, 84, 114)):
        w = 44 - i * 12
        c.poly([(CX - w, y), (CX, y + w * 0.5), (CX, y + w * 0.5 + th), (CX - w, y + th)], on=False)
    c.mirror()
    return c


T_GLYPH = [".###.",
           "...#.",
           "#####",
           "#....",
           "###..",
           "..#..",
           "..###"]


def concept_d(v):
    """D, 'Script T': Aqua's peak and ring kept as a water drop, with the
    invented script's 't' (dev_scripts/gateways/sign_font.txt) cut through
    its face in place of the oval."""
    c = Canvas()
    cy, r = 98, 58
    c.circle(CX, cy, r)
    tip = (CX, 3)
    side = bezier(tip, (CX - 6, 30), (CX - 30, 48), (CX - r + 2, cy - 12))
    c.poly([tip] + side + [(CX, cy)])
    c.mirror()
    cell = 12
    gx0, gy0 = round(CX - 2.5 * cell), round(cy - 3.5 * cell) + (0 if v == 1 else -2)
    for gy, row in enumerate(T_GLYPH):
        for gx, ch in enumerate(row):
            if ch == '#':
                c.rect(gx0 + gx * cell, gy0 + gy * cell, gx0 + (gx + 1) * cell, gy0 + (gy + 1) * cell, on=False)
    return c


CONCEPTS = [('A', 'Falling T', concept_a), ('B', 'Split Drop', concept_b),
            ('C', 'Cascade', concept_c), ('D', 'Script T', concept_d)]


def logo_grid(fn, v):
    return to_indices(fn(v).coverage(), v)


BG = (49, 82, 140)  # a dark sea blue behind the mark, for the sheet only


def label(draw, x, y, text, fill=(255, 255, 255)):
    draw.text((x, y), text, fill=fill)


def main():
    os.makedirs(os.path.join(OUT, 'out'), exist_ok=True)
    scale = 2
    cw, ch = 240 * scale, 160 * scale
    pad = 12
    rows = len(CONCEPTS) + 1
    sheet = Image.new('RGB', (pad + 2 * (cw + pad), 30 + rows * (ch + 30 + pad)), (24, 28, 36))
    d = ImageDraw.Draw(sheet)
    label(d, pad, 8, 'Team Torrent logo concepts: V1 (first pass) left, V2 (shape, colour, shading pass) right. evil_team.pal, 240x160, 2x.')
    aqua = load_logo('team_aqua')
    t, _ = pack(aqua)
    y = 30
    label(d, pad, y, 'Team Aqua original (team_aqua.png 64x96, %d tiles)' % len(t))
    sheet.paste(grid_to_image(aqua, bg=BG).resize((cw, ch), Image.NEAREST), (pad, y + 14))
    label(d, pad * 2 + cw, y, 'evil_team.pal (index: colour)')
    for i, col in enumerate(EVIL):
        xx, yy = pad * 2 + cw + (i % 8) * 56, y + 30 + (i // 8) * 60
        d.rectangle([xx, yy, xx + 40, yy + 40], fill=col, outline=(120, 120, 120))
        label(d, xx, yy + 43, str(i))
    label(d, pad * 2 + cw, y + 160, 'Used by Aqua: 0 (clear), 1, 2, 3, 4, 15.')
    label(d, pad * 2 + cw, y + 176, 'Slots 6-12 are unused by every logo.')
    y += ch + 30 + pad
    report = []
    for key, name, fn in CONCEPTS:
        for v in (1, 2):
            g = logo_grid(fn, v)
            tiles, ent = pack(g)
            x = pad + (v - 1) * (cw + pad)
            label(d, x, y, '%s  %s  V%d   %d tiles' % (key, name, v, len(tiles)))
            sheet.paste(grid_to_image(g, bg=BG).resize((cw, ch), Image.NEAREST), (x, y + 14))
            if v == 2:
                write_tileset(tiles, os.path.join(OUT, 'out', '%s_v2_tiles.png' % key.lower()))
                write_bin(ent, os.path.join(OUT, 'out', '%s_v2.bin' % key.lower()))
                grid_to_image(g).save(os.path.join(OUT, 'out', '%s_v2_screen.png' % key.lower()))
            report.append((key, v, len(tiles)))
        y += ch + 30 + pad
    sheet.save(os.path.join(OUT, '01_concepts_v1_v2.png'))
    for r in report:
        print('%s V%d: %d tiles' % r)


if __name__ == '__main__':
    main()
