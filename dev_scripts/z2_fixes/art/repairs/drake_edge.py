#!/usr/bin/env python3
"""Z2 repair 3 (mockup only, writes nothing in data/): Mt. Drake West Face's sand (gTileset_Tiksi 0x211) meets the dry
grass of its last columns (General_Tiksi 0x001, the North Face's ground) in a hard straight line.

What exists: General_Tiksi 0x118-0x12A are Emerald's sand-patch edges, and in Tiksi's palettes their outside is already
dry grass (Routes 401, 402, 405 and 407 use them for paths). But their sand is General's sand in palette 5, yellower than
Tiksi's sand and in another texture, so laid against 0x211 they leave a seam of their own (shown as a strip on the sheet).
So the pieces here are new, cut to the exact shapes of 0x122 (right edge), 0x12A (bottom-right corner) and an inner
corner made from 0x122 and 0x129 together; the sand in them is 0x211's own pixels, the grass 0x001's own pixels.

    V1: Emerald's shape and its dotted rim, the rim in the nearest step below Tiksi's darkest sand ((184,160,88), pal 9).
    V2: V1 plus small dry-grass tufts that poke 1-2 px over the rim into the sand, so the line breaks up.

Each piece is two layers, both under the player (layer type COVERED): sand and rim in the bottom layer (palette 9),
grass and tufts in the top layer (palette 2, the grass's own); on the rock (0x280) the grass joins the rock in palette 3.
Behaviour is copied from the cell it replaces. Rendered from packed tiles.   python drake_edge.py -> drake_edge_sheet.png
"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, fit

RIM = (184, 160, 88)
TUFT = (168, 160, 88)
GRASS, SAND = 0x001, 0x211
# cell -> (shape, the metatile it stands in for)
CELLS = {(27, 1): "R", (27, 2): "R", (27, 3): "R", (27, 8): "R", (27, 9): "BR", (26, 9): "IN",
         (26, 10): "R", (26, 11): "R", (26, 12): "R"}


def idx_map(pair, n):
    out = np.zeros((16, 16), int)
    for q, e in enumerate(pair.meta(n)[:4]):
        t, _ = pair.entry(e)
        out[q // 2 * 8:q // 2 * 8 + 8, q % 2 * 8:q % 2 * 8 + 8] = t
    return out


def shapes(pair):
    """per shape: 16x16 of 'g' grass, 'r' rim, 's' sand, from General's own sand-patch edges (palette 5: 15 = the grass
    outside, 14 = the rim)"""
    def cls(n):
        a = idx_map(pair, n)
        return np.where(a == 15, "g", np.where(a == 14, "r", "s"))
    R, B, BR = cls(0x122), cls(0x129), cls(0x12A)
    IN = np.full((16, 16), "s")
    IN[(R == "g") & (B == "g")] = "g"
    IN[(IN != "g") & np.isin(R, ["g", "r"]) & np.isin(B, ["g", "r"])] = "r"
    return {"R": R, "BR": BR, "IN": IN}


def tufts(sh, seed):
    """V2: little blades of grass leaning over the rim into the sand, every third or fourth rim pixel"""
    rng = np.random.RandomState(seed)
    out = []
    h, w = sh.shape
    for y in range(h):
        for x in range(w):
            if sh[y, x] != "r":
                continue
            right = x + 1 < w and sh[y, x + 1] == "g"
            below = y + 1 < h and sh[y + 1, x] == "g"
            if not (right or below) or rng.rand() > 0.3:
                continue
            if right:
                out += [(x, y), (x - 1, y - 1)] if rng.rand() < .5 else [(x, y), (x - 1, y)]
            else:
                out += [(x, y), (x - 1, y - 1)] if rng.rand() < .5 else [(x, y), (x, y - 1)]
    return [(x, y) for x, y in out if 0 <= x < w and 0 <= y < h and sh[y, x] != "g"]


def build(pair, ver, grid):
    shp = shapes(pair)
    grass = pair.render(GRASS)
    lib = fit.Library(pair); fit.RECOL[0] = 0
    arts, ents_all, clashes, by_cell = {}, [], 0, {}
    for k, ((x, y), s) in enumerate(sorted(CELLS.items())):
        n = int(grid[y, x]); sh = shp[s]
        base = pair.render(n, layers=(0,))
        art = base.copy(); top = np.zeros((16, 16), bool)
        art[sh == "g"] = grass[sh == "g"]; top[sh == "g"] = True
        art[sh == "r"] = RIM
        if ver == "V2":
            for tx, ty in tufts(sh, {"R": 3, "BR": 5, "IN": 7}[s]):   # one seed per shape: same piece, same metatile
                art[ty, tx] = TUFT; top[ty, tx] = True
        m = pair.meta(n)
        if any(m[4:]):                                   # a rock or the like on top: keep it over everything
            for q in range(4):
                t, p = pair.entry(m[4 + q]); pal = pair.pal(p)
                for j in range(8):
                    for i in range(8):
                        if t[j, i]:
                            art[q // 2 * 8 + j, q % 2 * 8 + i] = pal[t[j, i]]; top[q // 2 * 8 + j, q % 2 * 8 + i] = True
        ents, cl, _ = fit.pack_meta(pair, lib, art, top, base, pals=[2, 3, 9])
        clashes += cl; ents_all += [e for e in ents if e]
        arts[(x, y)] = fit.render_ents(pair, ents); by_cell[(x, y)] = (s, n, ents)
    pals = sorted({e[1] for e in ents_all})
    return arts, dict(new=len(lib.new), pals=pals, clashes=clashes, recol=fit.RECOL[0], cells=by_cell, lib=lib)


def main():
    gt = ts.Set("primary", "general_tiksi", tiles_from="general"); tk = ts.Set("secondary", "tiksi")
    pair = ts.Pair(gt, tk)
    grid, _ = ts.layout("LAYOUT_MT_DRAKE_WEST_FACE")
    dc = ts.Pair(gt, ts.Set("secondary", "drake_camp"))
    north, _ = ts.layout("LAYOUT_MT_DRAKE_NORTH_FACE")
    X0, Y0, X1, Y1 = 19, 0, 30, 17
    pieces = len({(s, int(grid[y, x])) for (x, y), s in CELLS.items()})
    free_tiles = len(ts.free_slots(tk))
    blank_ids = sum(1 for m in tk.metas if not any(m)) + (512 - len(tk.metas))
    shots, notes = [], []
    for ver in ("NOW", "V1", "V2"):
        if ver == "NOW":
            west = ts.render_map(pair, grid, X0, Y0, X1, Y1); note = "hard line at x 27/28"
        else:
            arts, st = build(pair, ver, grid)
            g2 = grid.astype(int).copy(); over = {}
            for k, (cell, a) in enumerate(arts.items()):
                g2[cell[1], cell[0]] = 5000 + k; over[5000 + k] = a
            west = ts.render_map(pair, g2, X0, Y0, X1, Y1, override=over)
            note = "%d new 8x8 tiles, pals %s, %d clashes, %d px recoloured; %d new metatiles" % (
                st["new"], st["pals"], st["clashes"], st["recol"], pieces)
            print(ver, note, "| tile slots free", free_tiles, "-> left", free_tiles - st["new"])
        east = ts.render_map(dc, north, 0, Y0, 3, Y1)
        im = Image.new("RGB", (west.width + east.width + 2, west.height), (255, 0, 255))
        im.paste(west, (0, 0)); im.paste(east, (west.width + 2, 0))
        shots.append(im); notes.append(note)
    # the existing General_Tiksi pieces laid along the same line, for comparison
    g3 = grid.astype(int).copy()
    for (x, y), s in CELLS.items():
        if g3[y, x] in (SAND,):
            g3[y, x] = {"R": 0x122, "BR": 0x12A, "IN": 0x121}[s]
    ex = ts.render_map(pair, g3, X0, Y0, X1, Y1)
    sheet = ts.sheet("Mt. Drake West Face: sand to dry grass",
                     "now | V1 Emerald's sand-patch edge in Tiksi sand | V2 + grass tufts over the rim. Right of the magenta "
                     "line: North Face (x 0-2). 3x, from packed tiles.",
                     [("", shots, notes), ("For comparison", [ex], ["General sand is yellower and its texture differs: a new seam"],
                                           ["existing General_Tiksi 0x122 / 0x12A / 0x121 on the same cells"])], names=("NOW", "V1", "V2"))
    out = os.path.join(HERE, "drake_edge_sheet.png"); sheet.save(out); print(out)
    print("metatile ids: %d blank entries in gTileset_Tiksi (incl. %d past the end), %d pieces needed" % (
        blank_ids, 512 - len(tk.metas), pieces))


if __name__ == "__main__":
    main()
