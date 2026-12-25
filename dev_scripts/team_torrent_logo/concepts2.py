"""Round 2: the T is the whole mark (no drop or ring round it). E, F, G.

    .venv/bin/python dev_scripts/team_torrent_logo/concepts2.py

Writes 04_concepts_round2.png and out/<c>_v2_tiles.png + out/<c>_v2.bin.
Same style and format as concepts.py: white, 3 px black outline, mirrored
about x = 120, evil_team.pal, Aqua's greys on the diagonals in V2.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
from gbalogo import load_logo, grid_to_image, pack, write_tileset, write_bin, OUT
from shapes import Canvas, bezier, to_indices

CX = 120


def concept_e(v):
    """E, 'Breaking T': the crossbar is a wave whose ends roll over into
    curls, breaking outward; the stem is a falling current tapering to a point."""
    c = Canvas()
    if v == 1:
        # first pass: the lip rises out of the bar end and hooks down
        c.poly([(54, 18), (CX, 22), (CX, 48), (60, 48)])
        outer = bezier((60, 18), (46, 4), (24, 6), (20, 24))
        tip = (24, 46)
        inner = bezier(tip, (30, 34), (38, 28), (46, 34))
        c.poly(outer + [tip] + inner + [(54, 48), (62, 48)])
        w = 24
    else:
        # V2: the hook read as a fang, so each end is now a full rolling curl
        # (a wave lip with its hollow), and the bar is thicker.
        # V2: the hook read as a fang, and curls rolling DOWN read as anatomy,
        # so each end rolls UP: the crest breaks over the top, hollow open
        # upward on the inner side, like a wave seen side-on.
        c.poly(bezier((50, 30), (76, 30), (100, 32), (CX, 32)) + [(CX, 56)]
               + bezier((CX, 56), (96, 56), (70, 54), (46, 54)))
        c.circle(38, 38, 19)
        c.circle(43, 33, 8, on=False)
        c.poly([(40, 30), (52, 36), (60, 12), (44, 12)], on=False)
        w = 22
    side = bezier((CX - w, 46), (CX - w, 96), (CX - 6, 122), (CX, 157))
    c.poly(side + [(CX, 46)])
    c.mirror()
    return c


def concept_f(v):
    """F, 'Bone T, three streams': Aqua's bone knobs on the crossbar ends;
    the stem splits into three falling streams, the middle one longest."""
    c = Canvas()
    c.rect(56, 20, CX, 44)
    r = 12
    c.circle(50, 21, r)
    c.circle(50, 43, r)
    c.rect(52, 23, 62, 41)
    if v == 2:
        c.circle(37, 32, 5, on=False)       # notch between the lobes, as on Aqua
    sw = 22 if v == 1 else 21                # half-width of the stem
    split = 98 if v == 1 else 94             # where the streams part
    # stem body down to the split
    c.poly([(CX - sw, 44), (CX - sw, split), (CX, split + 6), (CX, 44)])
    # outer stream: leans out a little and tapers
    if v == 1:
        c.poly([(CX - sw, split - 4), (CX - sw - 4, 140), (CX - 10, split + 4)])
    else:
        c.poly(bezier((CX - sw, split - 6), (CX - sw - 2, 118), (CX - sw - 4, 130), (CX - sw - 6, 142))
               + bezier((CX - sw - 6, 142), (CX - 16, 126), (CX - 12, 112), (CX - 9, split + 2)))
    # middle stream: the longest, to a point
    c.poly(bezier((CX - 7, split - 2), (CX - 7, 120), (CX - 3, 140), (CX, 157)) + [(CX, split - 2)])
    c.mirror()
    # V2: keep the cut between streams open so the outline doesn't fill it
    return c


def concept_g(v):
    """G, 'Two Waves': an angular T. Two waves sweep up from the ends and meet
    in a peak at the top; each curls under at its outer end; a spike points
    down from where they meet."""
    c = Canvas()
    if v == 1:
        c.poly([(26, 50), (68, 22), (CX, 6), (CX, 46), (70, 40)])
    else:
        c.poly([(24, 52), (44, 32), (72, 18), (CX, 6), (CX, 46), (74, 40), (50, 44)])
    # curl under each wave's outer end
    c.circle(48 if v == 1 else 50, 52, 10 if v == 1 else 11, on=False)
    # spike: straight sides with a slight waist, to a point
    if v == 1:
        c.poly([(CX - 26, 40), (CX - 12, 90), (CX, 157), (CX, 40)])
    else:
        c.poly([(CX - 24, 40), (CX - 15, 70), (CX - 11, 96), (CX, 157), (CX, 40)])
    c.mirror()
    return c


CONCEPTS2 = [('E', 'Breaking T', concept_e), ('F', 'Bone T, three streams', concept_f),
             ('G', 'Two Waves', concept_g)]
BG = (49, 82, 140)


def main():
    os.makedirs(os.path.join(OUT, 'out'), exist_ok=True)
    scale, pad = 2, 12
    cw, ch = 240 * scale, 160 * scale
    rows = len(CONCEPTS2) + 1
    sheet = Image.new('RGB', (pad + 2 * (cw + pad), 30 + rows * (ch + 30 + pad)), (24, 28, 36))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 8), 'Team Torrent round 2: the T is the whole mark. V1 left, V2 (shape, colour, shading) right. evil_team.pal, 240x160, 2x.', fill=(255, 255, 255))
    y = 30
    aqua = load_logo('team_aqua')
    d.text((pad, y), 'Team Aqua original (76 tiles)', fill=(255, 255, 255))
    sheet.paste(grid_to_image(aqua, bg=BG).resize((cw, ch), Image.NEAREST), (pad, y + 14))
    # round 1's A beside it for reference
    from concepts import concept_a
    ga = to_indices(concept_a(2).coverage(), 2)
    d.text((pad * 2 + cw, y), 'Round 1: A Falling T V2 (for reference)', fill=(255, 255, 255))
    sheet.paste(grid_to_image(ga, bg=BG).resize((cw, ch), Image.NEAREST), (pad * 2 + cw, y + 14))
    y += ch + 30 + pad
    for key, name, fn in CONCEPTS2:
        for v in (1, 2):
            g = to_indices(fn(v).coverage(), v)
            tiles, ent = pack(g)
            x = pad + (v - 1) * (cw + pad)
            d.text((x, y), '%s  %s  V%d   %d tiles' % (key, name, v, len(tiles)), fill=(255, 255, 255))
            sheet.paste(grid_to_image(g, bg=BG).resize((cw, ch), Image.NEAREST), (x, y + 14))
            if v == 2:
                write_tileset(tiles, os.path.join(OUT, 'out', '%s_v2_tiles.png' % key.lower()))
                write_bin(ent, os.path.join(OUT, 'out', '%s_v2.bin' % key.lower()))
                grid_to_image(g).save(os.path.join(OUT, 'out', '%s_v2_screen.png' % key.lower()))
            print('%s V%d: %d tiles' % (key, v, len(tiles)))
        y += ch + 30 + pad
    sheet.save(os.path.join(OUT, '04_concepts_round2.png'))


if __name__ == '__main__':
    main()
