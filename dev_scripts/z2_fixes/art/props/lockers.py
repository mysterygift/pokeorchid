"""Z2 props, set 2: the Desalination Plant filter hall's lockers (gTileset_DesalinationInside 0x228-0x22B, a bank of four, 2x2 cells
at (26,12) in LAYOUT_DESALINATION_PLANT_FILTER_HALL) and the crate in front of them (0x22C at (26,14)), redrawn in 3/4 view.
Mockups only: writes dev_scripts/z2_fixes/art/props/lockers_sheet.png.

    .venv/bin/python dev_scripts/z2_fixes/art/props/lockers.py
"""
import os
from props import Art, Packer, render_map, ts, depth, HERE

PAIR = ts.Pair("gTileset_General", "gTileset_DesalinationInside")
HI, LIT, MAIN, DARK, DEEP = (238, 222, 172), (230, 156, 98), (197, 90, 65), (131, 90, 49), (90, 65, 49)
NAVY, STEEL, STEEL2, IRON, WHITE = (65, 74, 106), (156, 156, 156), (106, 106, 123), (57, 57, 57), (255, 255, 255)
FLOOR = {(172, 180, 148): (131, 148, 115), (131, 148, 115): (106, 123, 65), (222, 222, 197): (172, 180, 148)}
LOCKERS = [[0x228, 0x229], [0x22A, 0x22B]]
CRATE = 0x22C
FLOOR_META = 0x217                             # the hall's own floor, for the crate's cell (its old bottom layer was hidden)


def floor(cols, rows, metas):
    a = Art(cols * 16, rows * 16)
    from PIL import Image
    for j, r in enumerate(metas):
        for i, m in enumerate(r):
            im = Image.new("RGB", (16, 16))
            e = list(PAIR.meta(m)[:4]) + [0] * 4
            PAIR.draw_meta(im, m, 0, 0, entries=e)
            for y in range(16):
                for x in range(16):
                    a.px[j * 16 + y][i * 16 + x] = im.getpixel((x, y))
    return a


def lockers(v):
    """the bank over 2x2 cells: (floor with its shadow, the lockers)"""
    under = floor(2, 2, [[m for m in r] for r in LOCKERS])
    over = Art(32, 32)
    x0, x1 = 0, 29
    top = 6 if v == 1 else 8                         # rows of top face
    foot = 29
    # floor shadow: up the right side and along the foot, inside the cells
    sh = {(x, y) for x in (30, 31) for y in range(2 + (x - 30), 32)} | {(x, y) for x in range(1, 32) for y in (30, 31)}
    depth.darken(under, 0, 0, sh, FLOOR)
    # top face
    over.rect(x0, 0, x1, top - 1, LIT)
    over.hline(x0, x1, 0, MAIN)                      # back edge, mid-tone
    over.vline(x0, 0, top - 1, MAIN)
    over.vline(x1, 0, top - 1, DARK)
    over.hline(x0, x1 - 1, top - 1, HI)              # the lip
    if v == 2:
        over.hline(x0 + 1, x1 - 1, 1, MAIN)          # a raised rim round the top, the top set down inside it
        over.vline(x0 + 1, 1, top - 3, MAIN)
        over.rect(x0 + 2, 2, x1 - 2, top - 3, LIT)
        over.hline(x0 + 2, x1 - 1, top - 2, HI)
        over.vline(x1 - 1, 1, top - 2, DARK)
        for sx in (7, 14, 22):
            over.put(sx, top - 2, MAIN)              # the door seams show on the rim
    # front
    f0 = top
    over.rect(x0, f0, x1, foot, MAIN)
    over.hline(x0, x1, f0, DARK)                     # under the lip
    doors = [(1, 6), (8, 13), (15, 21), (23, 28)]
    for d0, d1 in doors:
        if v == 1:
            over.vline(d0, f0 + 1, foot - 3, LIT)    # lit left edge of the door
            over.vline(d1, f0 + 1, foot - 3, DARK)
        else:
            over.hline(d0, d1, f0 + 1, DARK)         # door set in: shade along its top and left
            over.vline(d0, f0 + 1, foot - 3, DARK)
            over.vline(d0 + 1, f0 + 2, foot - 3, LIT)
            over.hline(d0 + 1, d1, foot - 3, LIT)
        vy = f0 + 2 if v == 1 else f0 + 3
        for k in range(3):                           # vent slits
            over.hline(d0 + 2, d1 - 1, vy + k * 2, DEEP)
        hy = f0 + 11 if v == 1 else f0 + 10
        over.put(d1 - 1, hy, STEEL), over.put(d1 - 1, hy + 1, STEEL2)   # handle, matte
        if v == 2:
            over.put(d1 - 1, hy + 2, IRON)
            over.hline(d0 + 2, d0 + 3, hy - 4, HI)   # name card
    for sx in (7, 14, 22):
        over.vline(sx, f0 + 1, foot - 2, DEEP)       # gaps between the doors
    over.rect(x0 + 1, foot - 2, x1 - 1, foot - 1, DARK)   # kick plate
    if v == 2:
        over.hline(x0 + 1, x1 - 1, foot - 2, DEEP)
    over.vline(x0, f0, foot, DARK)
    over.vline(x1, f0, foot, DEEP)
    over.hline(x0, x1, foot, NAVY)                   # darkest only on the floor line
    return under, over


def crate(v):
    """the crate in front, whole in its cell"""
    under = floor(1, 1, [[FLOOR_META]])
    over = Art(16, 16)
    x0, x1 = 1, 12
    top0, lip = (4, 8) if v == 1 else (3, 8)
    sh = {(x, y) for x in (13, 14) for y in range(top0 + 2 + (x - 13), 16)} | {(x, y) for x in range(2, 15) for y in (15,)}
    depth.darken(under, 0, 0, sh, FLOOR)
    foot = 14
    over.rect(x0, top0, x1, lip, LIT)
    for sx in (x0 + 4, x0 + 8):
        over.vline(sx, top0 + 1, lip - 1, MAIN)
    if v == 2:
        over.hline(x0 + 1, x0 + 3, top0 + 1, HI), over.put(x0 + 1, top0 + 2, HI)
    over.hline(x0, x1, top0, MAIN), over.vline(x0, top0, lip, MAIN), over.vline(x1, top0, lip, DARK)
    over.hline(x0, x1 - 1, lip, HI)
    f0 = lip + 1
    over.rect(x0, f0, x1, foot, MAIN)
    over.hline(x0, x1, f0, DARK)
    over.vline(x0 + 1, f0 + 1, foot - 1, LIT), over.vline(x1 - 1, f0 + 1, foot - 1, DARK)
    for i in range(x1 - x0 - 3):                     # the brace, as on the old crate
        over.put(x0 + 2 + i, foot - 1 - (i * (foot - f0 - 2)) // (x1 - x0 - 4), DARK)
    if v == 2:
        over.put(x0 + 1, f0 + 1, HI), over.put(x0 + 1, foot - 1, HI)
    over.vline(x0, f0, foot, DARK), over.vline(x1, f0, foot, DEEP)
    over.hline(x0, x1, foot, NAVY)
    return under, over


def pack(v):
    pk = Packer(PAIR, [0x228, 0x229, 0x22A, 0x22B, CRATE], prefer=[7, 10])
    u, o = lockers(v)
    for j, r in enumerate(LOCKERS):
        for i, m in enumerate(r):
            pk.add(m, u.cell(i, j), o.cell(i, j))
    u, o = crate(v)
    pk.add(CRATE, u, o, bottom=PAIR.meta(FLOOR_META)[:4])
    return pk


def main():
    lay = ts.layout("LAYOUT_DESALINATION_PLANT_FILTER_HALL")
    pks = {1: pack(1), 2: pack(2)}
    cells = []
    for cap, x, y, w, h, (px, py) in (("Filter hall, the lockers and the crate in front", 22, 9, 8, 7, (2, 5)),
                                       ("Close: player beside the bank", 25, 11, 4, 5, (0, 2))):
        cells.append((cap, [ts.with_player(render_map(lay, x, y, w, h, pk), px, py, frame=2, hflip=True) for pk in (None, pks[1], pks[2])]))
    tiles = ts.REG["gTileset_DesalinationInside"]["tiles"]
    lines = [pks[v].report(tiles, "V%d" % v) for v in (1, 2)]
    im = depth.sheet("Filter hall lockers (gTileset_DesalinationInside 0x228-0x22C), 3/4 view", " | ".join(lines), cells, 3,
                     names=("NOW", "V1", "V2"))
    out = os.path.join(HERE, "lockers_sheet.png")
    im.save(out)
    print(out)
    for l in lines:
        print(l)
    for v in (1, 2):
        if pks[v].clashes:
            print("clashes V%d" % v, pks[v].clashes)


if __name__ == "__main__":
    main()
