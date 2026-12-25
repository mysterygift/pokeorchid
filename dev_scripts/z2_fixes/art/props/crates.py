"""Z2 props, set 1: the smugglers' crates of gTileset_TosaPort (Tosa Port, Wavebreak Town, the Night Safari's Smugglers' Grove),
redrawn in 3/4 view. Mockups only: writes dev_scripts/z2_fixes/art/props/crates_sheet.png and nothing else.

Each metatile is used both alone and as the top of a stack, so the top-cell crate is a smaller box, whole in its cell, that sits on
the back of the bottom cell's bigger crate when they stack. Every crate metatile of the set is redrawn so the old tiles come free:
    small box, plain     0x32E (and its unplaced copies 0x33F, 0x2E6)
    small box, labelled  0x32F (and 0x33E)
    small box, fish      0x2E8 (Wavebreak's fish crate, open)
    big crate, plain     0x336, 0x2E7
    big crate, labelled  0x337
The big crates only ever stand under a small box, so they carry its shadow on their lids.

    .venv/bin/python dev_scripts/z2_fixes/art/props/crates.py
"""
import os
from props import Art, Packer, render_map, label, ts, depth, HERE

CR, LT, MD, WM, DK = (255, 255, 222), (222, 205, 148), (172, 164, 106), (197, 148, 57), (139, 115, 74)
NV, GY, GY2 = (65, 74, 106), (205, 205, 222), (148, 139, 164)
G1, G2 = (0, 213, 156), (65, 164, 115)
SH = WM                                        # shade on sand: the nearest of palette 7 to the sand's own next step down
ONE = {CR: LT, LT: MD, MD: DK, WM: DK, DK: NV, G1: G2, G2: NV, GY: GY2}

SAND = ts.Pair("gTileset_General", "gTileset_TosaPort").meta(0x121)[:4]
GRASS = ts.Pair("gTileset_General", "gTileset_TosaPort").meta(0x001)[:4]
SMALL, BIG = {}, {}


def small(kind, v):
    """the box in the top cell: whole, its foot on the cell's last row"""
    a = Art(16, 16)
    x0, x1 = 1, 12
    top0, lip = (4, 8) if v == 1 else (3, 8)               # V2: one more row of lid, one less of front
    # shadow up the right side, sloped at the top like Emerald's buildings
    for x, y0 in ((x1 + 1, top0 + 2), (x1 + 2, top0 + 3)):
        a.vline(x, y0, 15, SH)
    # lid
    a.rect(x0, top0, x1, lip, LT)
    if kind == "fish":
        a.rect(x0 + 1, top0 + 1, x1 - 1, lip - 1, DK)       # inside, in shade
        a.hline(x0 + 1, x1 - 1, top0 + 1, NV if v == 1 else DK)
        if v == 2:
            a.vline(x0 + 1, top0 + 1, lip - 1, NV)          # the near wall's shadow inside the box
        fish = ["..GGGGg.", ".gGGCGGgg", "....GGGGg"] if v == 1 else ["..CGGGg.", ".gGGGGGgg", "...CGGGg"]
        for j, r in enumerate(fish):
            for i, ch in enumerate(r):
                if ch != ".":
                    a.put(x0 + 2 + i, top0 + 1 + j + (1 if v == 2 else 0), {"G": GY, "g": GY2, "C": CR}[ch])
        a.put(x0 + 8, top0 + 2, GY2)
    else:
        for sx in (x0 + 4, x0 + 8):
            a.vline(sx, top0 + 1, lip - 1, MD)              # boards run north-south
        if v == 2:
            a.hline(x0 + 1, x0 + 3, top0 + 1, CR), a.put(x0 + 1, top0 + 2, CR)   # light catches the back left corner
            a.vline(x1 - 1, top0 + 1, lip - 1, MD)          # and leaves the right board
    a.hline(x0, x1, top0, MD)                               # back edge, mid-tone
    a.vline(x0, top0, lip, MD)
    a.vline(x1, top0, lip, DK)
    a.hline(x0, x1 - 1, lip, CR)                            # the lip where the lid turns over
    # front
    f0 = lip + 1
    a.rect(x0, f0, x1, 15, MD)
    a.hline(x0, x1, f0, DK)                                 # under the lip
    seam = f0 + 3
    a.hline(x0 + 1, x1 - 1, seam, DK)
    if v == 2:
        a.rect(x1 - 2, f0 + 1, x1 - 1, 14, WM)              # the right end of the front turns from the light
        a.vline(x0 + 1, f0 + 1, 14, LT)                     # corner battens
        a.vline(x1 - 3, f0 + 1, 14, DK)
        a.put(x0 + 1, f0 + 1, CR), a.put(x0 + 1, 14, CR)    # nail heads
        a.hline(x0 + 2, x1 - 4, seam + 1, LT)               # the lower board's top catches light
    a.vline(x0, f0, 15, DK)
    a.vline(x1, f0, 15, NV)
    a.hline(x0, x1, 15, NV)                                 # the darkest tone only where it meets the ground
    if kind == "label":
        lx, ly = x0 + 3, f0 + 1
        a.rect(lx, ly, lx + 5, ly + 3, G1)
        a.hline(lx, lx + 5, ly + 3, G2), a.vline(lx + 5, ly, ly + 3, G2)
        for px in (lx + 1, lx + 3, lx + 4):
            a.put(px, ly + 1, NV), a.put(px, ly + 2, NV)
        if v == 2:
            a.hline(lx, lx + 4, ly, (255, 255, 222))
    return a


def big(kind, v):
    """the crate in the bottom cell, with the small box's shadow across the back of its lid"""
    a = Art(16, 16)
    x0, x1 = 0, 14
    lip, foot = (6, 14) if v == 1 else (7, 14)
    a.vline(15, 1, 15, SH)
    a.hline(1, 15, 15, SH)
    a.rect(x0, 0, x1, lip, LT)
    for sx in (5, 10):
        a.vline(sx, 0, lip - 1, MD)
    if v == 2:
        a.vline(1, 2, lip - 1, CR)                          # the lit left board, below the small box's shadow
        a.vline(x1 - 1, 0, lip - 1, MD)
    a.vline(x0, 0, lip, MD), a.vline(x1, 0, lip, DK)
    a.hline(x0, x1 - 1, lip, CR)
    # the small box above throws its shadow on the back of the lid
    sh = {(x, y) for x in range(3, 15) for y in range(0, 2 if v == 1 else 3)} - ({(3, 1), (3, 2), (4, 2)} if v == 2 else {(3, 1)})
    depth.darken(a, 0, 0, sh, ONE)
    f0 = lip + 1
    a.rect(x0, f0, x1, foot, MD)
    a.hline(x0, x1, f0, DK)
    seams = (f0 + 3,)
    for s in seams:
        a.hline(x0 + 1, x1 - 1, s, DK)
        if v == 2:
            a.hline(x0 + 2, x1 - 4, s + 1, LT)
    a.vline(x0 + 1, f0 + 1, foot - 1, LT)
    a.vline(x1 - 1, f0 + 1, foot - 1, DK)
    if v == 2:
        a.rect(x1 - 3, f0 + 1, x1 - 2, foot - 1, WM)
        for y in (f0 + 1, foot - 1):
            a.put(x0 + 1, y, CR), a.put(x1 - 1, y, MD)
    a.vline(x0, f0, foot, DK)
    a.vline(x1, f0, foot, NV)
    a.hline(x0, x1, foot, NV)
    if kind == "label":
        lx, ly = 4, f0 + 2 if v == 1 else f0 + 2
        a.rect(lx, ly, lx + 6, ly + 3, G1)
        a.hline(lx, lx + 6, ly + 3, G2), a.vline(lx + 6, ly, ly + 3, G2)
        for px in (lx + 1, lx + 3, lx + 4):
            a.put(px, ly + 1, NV), a.put(px, ly + 2, NV)
        if v == 2:
            a.hline(lx, lx + 5, ly, CR)
    return a


ROLES = {0x32E: ("small", "plain"), 0x33F: ("small", "plain"), 0x2E6: ("small", "plain"), 0x32F: ("small", "label"),
         0x33E: ("small", "label"), 0x2E8: ("small", "fish"), 0x336: ("big", "plain"), 0x2E7: ("big", "plain"),
         0x337: ("big", "label")}
ON_SAND = {0x32E, 0x32F, 0x2E8, 0x336, 0x2E7, 0x337}       # the placed ones: sand under them (0x121's tiles)


def pack(v):
    pair = ts.Pair("gTileset_General", "gTileset_TosaPort")
    pk = Packer(pair, ROLES, prefer=[7, 5])
    for m, (size, kind) in ROLES.items():
        art = (small if size == "small" else big)(kind, v)
        pk.add(m, None, art, bottom=SAND if m in ON_SAND else None)
        if m in ON_SAND:
            pk.add(m, None, art, bottom=GRASS, key=("grass", m))       # twin for the cells that stand on grass
    return pk


def grass_cells(lid):
    """crate cells whose own neighbours are mostly plain grass (0x001): they get the grass twin"""
    lay = ts.layout(lid)
    c, W = ts.cells(lay), lay["width"]
    out = {}
    for _, x, y, m in [h for h in ts.find("gTileset_TosaPort", set(ROLES)) if h[0] == lid]:
        nb = [c[(y + j) * W + x + i] & 0x3FF for i, j in ((-1, 0), (1, 0), (0, 1), (0, -1))
              if 0 <= x + i < W and 0 <= y + j < lay["height"]]
        nb = [n for n in nb if n not in ROLES]
        g = sum(n == 0x001 for n in nb)
        if nb and (g * 2 > len(nb) or (g * 2 == len(nb) and c[y * W + x - 1] & 0x3FF == 0x001)):
            out[x, y] = ("grass", m)
    return out


VIEWS = [("Night Safari, Smugglers' Grove", "LAYOUT_NIGHT_SAFARI_SMUGGLERS_GROVE", 6, 0, 18, 6, (4, 5)),
         ("Tosa Port", "LAYOUT_TOSA_PORT", 12, 24, 8, 6, (2, 5)),
         ("Wavebreak Town (fish crate left, plain stack right)", "LAYOUT_WAVEBREAK_TOWN", 9, 25, 10, 5, (4, 4))]


def closeup(pk):
    """each piece at 1x on sand: small alone, the two stacks, the fish crate alone and stacked"""
    from PIL import Image
    im = Image.new("RGB", (16 * 9, 32), (0, 0, 0))
    pair = pk.pair if pk else ts.Pair("gTileset_General", "gTileset_TosaPort")
    cols = [(None, 0x32E), (None, 0x32F), (None, 0x2E8), (0x32E, 0x336), (0x32F, 0x337), (0x2E8, 0x2E7), (0x32F, 0x336)]
    for i, (t, b) in enumerate(cols):
        x = 16 + i * 16 + (i // 3) * 0
        for y, m in ((0, t), (16, b)):
            pair.draw_meta(im, 0x121, x, y)
            if m is None:
                continue
            (pk.draw if pk else pair.draw_meta)(im, m, x, y)
    for y in (0, 16):
        pair.draw_meta(im, 0x121, 0, y), pair.draw_meta(im, 0x121, 128, y)
    return im


TWINS = {}


def main():
    pks = {1: pack(1), 2: pack(2)}
    cells = [("Each piece on sand: three small boxes alone, then stacks (plain, labelled, fish, mixed)", [closeup(None), closeup(pks[1]), closeup(pks[2])])]
    for cap, lid, x, y, w, h, (px, py) in VIEWS:
        lay = ts.layout(lid)
        sw = grass_cells(lid)
        TWINS.update({(lid, k): v for k, v in sw.items()})
        cells.append((cap, [ts.with_player(render_map(lay, x, y, w, h, pk, swap=sw), px, py) for pk in (None, pks[1], pks[2])]))
    lines = [pks[v].report(ts.REG["gTileset_TosaPort"]["tiles"], "V%d" % v) for v in (1, 2)]
    im = depth.sheet("Smugglers' crates (gTileset_TosaPort), 3/4 view", " | ".join(lines), cells, 3, names=("NOW", "V1", "V2"))
    out = os.path.join(HERE, "crates_sheet.png")
    im.save(out)
    print(out)
    for l in lines:
        print(l)
    print("grass twins (same tiles, General's grass under; new metatile ids and a map.bin edit at install):",
          sorted((l[7:], xy, hex(m)) for (l, xy), (_, m) in TWINS.items()))
    for v in (1, 2):
        if pks[v].clashes:
            print("clashes V%d" % v, pks[v].clashes)


if __name__ == "__main__":
    main()
