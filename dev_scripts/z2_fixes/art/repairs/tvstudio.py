#!/usr/bin/env python3
"""Z2 repair 2 (mockup only, writes nothing in data/): Bura TV Studio 1F's long table at (12, 5-7), metatiles 0x219,
0x221, 0x228 (each used once, only on this map), has a navy outline and white rim along its top and right but none down
its left side, where the yellow top runs straight into the floor.

    V1: the left side gets the same as the right: navy outline in the first column, white rim in the second.
    V2: V1, and the front edge drawn like the U-desk beside it (0x22A/0x22B): white lip, navy, two rows of lilac
        panel, navy, lilac, navy, in place of the table's thin red line and grey strip. Its leg is kept.

Packed with fit.py into the tileset's own palettes; the sheet is rendered from the packed tiles.
    python tvstudio.py   -> tvstudio_sheet.png
"""
import os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, fit

NAVY, WHITE, YEL, LILAC = (82, 82, 106), (255, 255, 255), (255, 222, 131), (205, 189, 197)
X, Y0, H = 12, 5, 3


def strip(pair, grid):
    rgb = np.zeros((H * 16, 16, 3), np.uint8); top = np.zeros((H * 16, 16), bool)
    for j in range(H):
        n = int(grid[Y0 + j, X]); m = pair.meta(n)
        rgb[j * 16:j * 16 + 16] = pair.render(n)
        for q in range(4):
            t, _ = pair.entry(m[4 + q])
            top[j * 16 + q // 2 * 8:j * 16 + q // 2 * 8 + 8, q % 2 * 8:q % 2 * 8 + 8] |= t > 0
    return rgb, top


def is_(a, y, x, c):
    return tuple(int(v) for v in a[y, x]) == c


def v1(rgb):
    a = rgb.copy()
    # the table's rows: from its top outline down to the last yellow row
    rows = [y for y in range(a.shape[0]) if is_(a, y, 1, YEL) or is_(a, y, 1, WHITE) or is_(a, y, 1, NAVY)]
    top = min(y for y in range(a.shape[0]) if is_(a, y, 5, NAVY))
    bottom = max(y for y in range(a.shape[0]) if is_(a, y, 5, YEL))
    for y in range(top, bottom + 1):
        a[y, 0] = NAVY
        if y > top and not is_(a, y, 1, NAVY):
            a[y, 1] = WHITE
    # keep the corner round the bottom: the front strip's own colours continue to the left edge
    for y in range(bottom + 1, bottom + 5):
        if not is_(a, y, 2, NAVY) and tuple(int(v) for v in a[y, 2]) != tuple(int(v) for v in a[y, 0]):
            a[y, 0] = NAVY
    return a, top, bottom


def v2(rgb):
    a, top, bottom = v1(rgb)
    # the desk's front edge, top to bottom (0x22A rows 9-15): white lip, navy, lilac, lilac, navy, lilac, navy
    front = [WHITE, NAVY, LILAC, LILAC, NAVY, LILAC, NAVY]
    y0 = bottom + 4 - len(front) + 1            # ends on the current front's last navy row; the leg below stays
    for k, c in enumerate(front):
        y = y0 + k
        for x in range(1, 15):
            if x == 1 and k == 0:
                continue
            a[y, x] = c
        a[y, 0] = NAVY
        a[y, 15] = NAVY if k else WHITE
    return a


def packed(pair, grid, rgb, top, art):
    """pack the changed metatiles of art: (library, {id: 16x16 render}, {id: entries}, clashes). install_tvstudio.py uses this"""
    lib = fit.Library(pair); fit.RECOL[0] = 0
    over, ents_by, clashes = {}, {}, 0
    for j in range(H):
        n = int(grid[Y0 + j, X]); sl = slice(j * 16, j * 16 + 16)
        if np.array_equal(art[sl], rgb[sl]):
            continue
        ents, cl, _ = fit.pack_meta(pair, lib, art[sl], top[sl], art[sl])
        clashes += cl; ents_by[n] = ents
        over[n] = fit.render_ents(pair, ents)
    return lib, over, ents_by, clashes


def main():
    pri = ts.Set("primary", "building"); sec = ts.Set("secondary", "tv_studio"); pair = ts.Pair(pri, sec)
    grid, _ = ts.layout("LAYOUT_BURA_CITY_TV_STUDIO_1F")
    rgb, top = strip(pair, grid)
    floor = np.array(pair.render(0x213))
    shots, notes = [ts.render_map(pair, grid, 4, 4, 16, 9)], [""]
    free_now = len(ts.free_slots(sec))
    for name, art in (("V1", v1(rgb)[0]), ("V2", v2(rgb))):
        lib, over, ents_by, clashes = packed(pair, grid, rgb, top, art)
        ents_all = [e for ents in ents_by.values() for e in ents if e]
        changed = set(over)
        still = {e & 1023 for i, m in enumerate(sec.metas) if 512 + i not in changed for e in m}
        new_refs = {e[0][0] for e in ents_all}
        freed = {e & 1023 for n in changed for e in pair.meta(n)} - still - new_refs
        freed = {t for t in freed if t >= 512}
        pals = sorted({e[1] for e in ents_all})
        left = free_now + len(freed) - len(lib.new)
        line = "%d new tiles, palettes %s, %d clashes (%d px recoloured), %d slots left" % (
            len(lib.new), pals, clashes, fit.RECOL[0], left)
        print(name, "metatiles", " ".join("%X" % n for n in sorted(changed)), "|", line, "| free now", free_now,
              "freed", len(freed))
        shots.append(ts.render_map(pair, grid, 4, 4, 16, 9, override=over)); notes.append(line)
    im = ts.sheet("Bura TV Studio 1F: the long table's left side",
                  "now | V1 left outline and white rim, as on its right | V2 + front edge drawn like the desk beside it. 3x, from packed tiles.",
                  [("", shots, notes)])
    out = os.path.join(HERE, "tvstudio_sheet.png"); im.save(out); print(out)


if __name__ == "__main__":
    main()
