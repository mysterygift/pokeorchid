#!/usr/bin/env python3
"""Turn 4x4 walking sheets (DiegoWT, aveontrainer) into the game's 9-frame overworld sprites.

sheets/*.png are the supplied sheets at 1x: 16x24 frames, rows down / left / right / up, columns
stand, step, stand, step. The right-facing row is the left one mirrored, so the game's own flip covers
it (checked below). Pixels are unchanged; a sheet with more than 15 colours has its closest ones merged,
each group keeping its most used colour.

usage: .venv/bin/python dev_scripts/ow_sprites/import_sheets.py
"""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
GFX = os.path.join(HERE, "..", "..", "graphics", "object_events")
NAMES = ("construction_worker", "pokemon_breeder_m", "pokemon_breeder_f")
BACK = (112, 192, 160)                              # index 0, as the other sprites
DOWN, LEFT, RIGHT, UP = range(4)
# stand S, N, W; then the two steps S, N, W (sAnimTable_Standard)
FRAMES = ((DOWN, 0), (UP, 0), (LEFT, 0), (DOWN, 1), (DOWN, 3), (UP, 1), (UP, 3), (LEFT, 1), (LEFT, 3))


def merge(counts, limit=15):
    """{colour: pixels} -> {colour: kept colour}, joining the cheapest pair until `limit` are left."""
    groups = {c: [c] for c in counts}
    total = dict(counts)
    while len(groups) > limit:
        cost, small, big = min((min(total[a], total[b]) * sum((p - q) ** 2 for p, q in zip(a, b)), a, b)
                               for a in groups for b in groups if a != b and (total[a], a) < (total[b], b))
        print("  %s (%d px) -> %s" % (small, total[small], big))
        groups[big] += groups.pop(small)
        total[big] += total.pop(small)
    return {c: keep for keep, cs in groups.items() for c in cs}


def main():
    for name in NAMES:
        print(name)
        sheet = Image.open(os.path.join(HERE, "sheets", name + ".png")).convert("RGBA")
        counts = {c[:3]: n for n, c in sheet.getcolors(9999) if c[3]}

        def frame(row, col):
            return sheet.crop((col * 16, row * 24, col * 16 + 16, row * 24 + 24))
        for a, b in ((0, 0), (1, 3), (3, 1)):
            assert frame(RIGHT, a).tobytes() == frame(LEFT, b).transpose(Image.Transpose.FLIP_LEFT_RIGHT).tobytes()

        keep = merge(counts)
        pal = sorted(set(keep.values()), key=sum, reverse=True)
        out = Image.new("P", (16 * len(FRAMES), 32), 0)
        full = [BACK] + pal + [(0, 0, 0)] * (15 - len(pal))
        out.putpalette([v for c in full for v in c])
        for i, (row, col) in enumerate(FRAMES):
            f = frame(row, col)
            for y in range(24):
                for x in range(16):
                    c = f.getpixel((x, y))
                    if c[3]:
                        out.putpixel((i * 16 + x, 8 + y), 1 + pal.index(keep[c[:3]]))
        out.save(os.path.join(GFX, "pics", "people", name + ".png"), bits=4)
        with open(os.path.join(GFX, "palettes", "npc_%s.pal" % name), "w", newline="\r\n") as fh:
            fh.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in full))


if __name__ == "__main__":
    main()
