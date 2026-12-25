"""Z2 props, set 3: Silph Co. Ube 1F/2F's bookshelves (gTileset_SilphCoTiksi 0x22C 0x22D over 0x234 0x235; the set draws gTileset_Lab's
tiles and palettes). Mockups only: writes dev_scripts/z2_fixes/art/props/shelves_sheet.png.

Finding: these shelves are not FireRed's. Their tiles are gTileset_Lab's own (Birch's Lab, unchanged since the pokeruby split), so the
office already has Emerald's lab shelf. V0 is the other vanilla Emerald bookshelf, the house one from gTileset_GenericBuilding
(0x26E 0x26F over 0x276 0x277), copied in with its palette in the Lab's unused slot 12. V1 and V2 redraw the lab shelf in 3/4 view
in the Lab's own palette 8, the yellow of the 3F boxes the owner approved (0x2B6-0x2B8), which are shown alongside.

    .venv/bin/python dev_scripts/z2_fixes/art/props/shelves.py
"""
import copy, os
from PIL import Image
from props import Art, Packer, render_map, ts, depth, HERE, shade_map, floor_art

PAIR = ts.Pair("gTileset_Building", "gTileset_SilphCoTiksi")
SHELF = [[0x22C, 0x22D], [0x234, 0x235]]
UNDER = [[0x267, 0x267], [0x27A, 0x27A]]       # the wall's foot and the floor's edge either side, from 1F: what stands behind the shelf
INK, GREY, PALE, WHITE, DGREY = (65, 65, 82), (139, 139, 148), (180, 180, 164), (255, 255, 255), (106, 106, 115)
Y1, Y2, OCH, OLV = (238, 230, 123), (230, 213, 74), (172, 148, 41), (115, 98, 41)
GRN, LGRN, RED, LRED, BLU, LBLU = (82, 180, 65), (139, 230, 115), (172, 65, 57), (213, 82, 65), (98, 98, 197), (82, 131, 189)
BOOKS = [(LRED, RED), (LBLU, BLU), (LGRN, GRN), (Y1, OCH), (PALE, GREY), (LBLU, BLU), (LRED, RED), (Y2, OLV), (LGRN, GRN)]
DARKER = shade_map(PAIR.pal(10))


def books(a, x0, x1, base, tall, seed, v):
    """a row of books standing on a shelf whose surface starts at row `base`"""
    x, k = x0, seed
    while x <= x1 - 1:
        lit, dark = BOOKS[k % len(BOOKS)]
        w = 2 if (k * 7) % 5 else 3
        h = tall - ((k * 5) % 3)
        if (k * 11) % 9 == 4:                      # a gap now and then
            x += 2
            k += 1
            continue
        w = min(w, x1 - x + 1)
        top = base - h
        a.rect(x, top, x + w - 1, base - 1, lit)
        a.vline(x + w - 1, top, base - 1, dark)
        if v == 2:
            a.hline(x, x + w - 2, top, WHITE if lit in (Y1, PALE) else lit)   # the tops are seen from above: a lit row
            a.put(x + w - 1, base - 1, INK)
        x += w
        k += 1


def shelf(v):
    under = floor_art(PAIR, UNDER)
    over = Art(32, 32)
    x0, x1 = 0, 29
    top, foot = (7, 29) if v == 1 else (9, 29)
    sh = {(x, y) for x in (30, 31) for y in range(3 + (x - 30), 32)} | {(x, y) for x in range(1, 32) for y in (30, 31)}
    depth.darken(under, 0, 0, sh, DARKER)
    # top face: white, matte, a grey back edge and a lit lip
    over.rect(x0, 0, x1, top - 1, WHITE)
    over.hline(x0, x1, 0, PALE), over.vline(x0, 0, top - 1, PALE), over.vline(x1, 0, top - 1, GREY)
    if v == 2:
        over.vline(x1 - 1, 1, top - 2, PALE)                 # the right edge of the top falls from the light
        over.rect(3, 2, 9, 4, Y1), over.hline(3, 9, 5, OCH), over.vline(9, 2, 5, OCH)   # a box file lying on top
        over.hline(4, 8, 2, WHITE)
        over.vline(10, 3, 6, PALE), over.hline(4, 10, 6, PALE)   # its shadow, right and down
    over.hline(x0 + 1, x1 - 1, top - 1, PALE)                # where the top turns over
    # front: frame, two shelves set back, a plinth with drawers
    f0 = top
    over.rect(x0, f0, x1, foot, GREY)
    over.hline(x0, x1, f0, DGREY)
    openings = [(f0 + 2, f0 + 9), (f0 + 12, f0 + 18)] if v == 1 else [(f0 + 2, f0 + 8), (f0 + 11, f0 + 16)]
    for n, (o0, o1) in enumerate(openings):
        over.rect(x0 + 2, o0, x1 - 2, o1, DGREY)             # back panel
        over.hline(x0 + 2, x1 - 2, o0, INK)                  # dark strip under the plank above
        shelf_top = o1 - (1 if v == 1 else 2)
        books(over, x0 + 3, x1 - 3, shelf_top + 1, (6 if v == 1 else 5) - n, 3 + n * 4, v)
        over.hline(x0 + 2, x1 - 2, o1 + 1, PALE)             # the shelf seen from above
        over.hline(x0 + 2, x1 - 2, o1 + 2, WHITE)            # its front edge
    d0 = openings[-1][1] + 3
    over.rect(x0 + 2, d0, x1 - 2, foot - 1, PALE)            # drawers
    over.vline(14, d0, foot - 1, GREY), over.vline(15, d0, foot - 1, WHITE)
    for hx in (7, 22):
        over.hline(hx - 1, hx + 1, d0 + 1, DGREY)
    over.hline(x0 + 2, x1 - 2, foot - 1, GREY)
    over.vline(x0, f0, foot, DGREY), over.vline(x1, f0, foot, INK), over.vline(x0 + 1, f0 + 1, foot - 1, PALE)
    over.hline(x0, x1, foot, INK)
    return under, over


def generic_shelf():
    """V0: Emerald's house bookshelf, lifted whole from gTileset_GenericBuilding; its palette 6 goes into the Lab's unused 12"""
    gb = ts.Pair("gTileset_Building", "gTileset_GenericBuilding")
    im = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    src = Image.new("RGB", (32, 32), (255, 0, 255))
    for j, r in enumerate([[0x26E, 0x26F], [0x276, 0x277]]):
        for i, m in enumerate(r):
            for q, e in enumerate(gb.meta(m)[4:]):
                gb.entry(src, e, i * 16 + (q % 2) * 8, j * 16 + (q // 2) * 8, transparent=True)
    over = Art(32, 32)
    for y in range(32):
        for x in range(32):
            c = src.getpixel((x, y))
            if c != (255, 0, 255):
                over.px[y][x] = c
    # the house shelf is 1.5 cells tall: stand it on the same foot row as the Silph one
    a = Art(32, 32)
    for y in range(8, 32):
        a.px[y] = over.px[y][:]
    return floor_art(PAIR, UNDER), a, gb.pal(6)


def pack(v):
    if v == 0:
        pair = copy.deepcopy(PAIR)
        under, over, pal = generic_shelf()
        pair.s.pals[12] = pal
        pk = Packer(pair, [m for r in SHELF for m in r], prefer=[12])
    else:
        pk = Packer(PAIR, [m for r in SHELF for m in r], prefer=[8, 10])
        under, over = shelf(v)
    for j, r in enumerate(SHELF):
        for i, m in enumerate(r):
            pk.add(m, under.cell(i, j), over.cell(i, j), bottom=PAIR.meta(UNDER[j][i])[:4])
    return pk


def main():
    pks = {v: pack(v) for v in (0, 1, 2)}
    cells = []
    for cap, lid, x, y, w, h, (px, py) in (("Silph Co. Ube 1F", "LAYOUT_UBE_CITY_SILPH_CO_1F", 0, 0, 11, 5, (5, 3)),
                                            ("Silph Co. Ube 2F, with the approved 3F boxes (0x2B8) on the floor",
                                             "LAYOUT_UBE_CITY_SILPH_CO_2F", 2, 0, 9, 6, (3, 4))):
        lay = ts.layout(lid)
        cells.append((cap, [ts.with_player(render_map(lay, x, y, w, h, pks[v] if v is not None else None, pair=PAIR if v is None else None), px, py, frame=1)
                            for v in (None, 0, 1, 2)]))
    # the approved boxes alone, for style
    box = Image.new("RGB", (64, 32))
    for i, (m, xx, yy) in enumerate(((0x252, 0, 0), (0x252, 16, 0), (0x252, 32, 0), (0x252, 48, 0), (0x252, 0, 16), (0x252, 16, 16), (0x252, 32, 16), (0x252, 48, 16))):
        PAIR.draw_meta(box, m, xx, yy)
    for m, xx, yy in ((0x2B6, 0, 0), (0x2B8, 0, 16), (0x2B7, 16, 16), (0x2B8, 32, 16)):
        PAIR.draw_meta(box, m, xx, yy)
    blank = Image.new("RGB", (64, 32), (32, 32, 44))
    cells.append(("3F boxes the owner approved (0x2B6 stacked, 0x2B7 open, 0x2B8), the style to match", [box, blank, blank, blank]))
    tiles = ts.REG["gTileset_SilphCoTiksi"]["tiles"]
    lines = [pks[v].report(tiles, "V%d" % v) for v in (0, 1, 2)]
    im = depth.sheet("Silph Co. Ube bookshelves (gTileset_SilphCoTiksi 0x22C/0x22D/0x234/0x235, Lab tiles), 3/4 view",
                     " | ".join(lines), cells, 3, names=("NOW (already Emerald's Lab shelf)", "V0 Emerald house shelf", "V1", "V2"))
    out = os.path.join(HERE, "shelves_sheet.png")
    im.save(out)
    print(out)
    for l in lines:
        print(l)
    for v in (0, 1, 2):
        if pks[v].clashes:
            print("clashes V%d" % v, pks[v].clashes)


if __name__ == "__main__":
    main()
