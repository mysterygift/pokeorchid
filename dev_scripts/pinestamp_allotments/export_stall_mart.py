"""The farm stall's look for the Mart's screen (src/shop.c), from the approved mockups (mock_stall_mart.py, look B). It's the Mart's own
art with a green awning, farm goods on the shelf and a plate on the counter's front, so this only writes what's different.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/export_stall_mart.py

Writes graphics/shop/orchid/farm_tiles.png, farm.pal, farm_arrows.png and src/data/shop_farm.h"""
import os
import mock_stall_mart as S
import export_mart as E
from kit import *                                                           # noqa: F401,F403
import mart_ext as M
import mock_mart as MM

FIRST = 124                                                                 # after the grid (OSHOP_GRID_TILE + 4)
SHELF = (0, 5, 12, 2)                                                       # x, y, width, height in tiles
PLATE = (5, 12, 7, 2)


def cells(tiler, art, area):
    x, y, w, h = area; out = []
    for cy in range(y, y + h):
        row = []
        for cx in range(x, x + w):
            e = tiler.cell(art, cx, cy); row.append((e & ~1023 | (e & 1023) + FIRST) if e else 0)
        out.append(row)
    return out


def c_array(name, rows):
    return "static const u16 %s[%d][%d] =\n{\n%s\n};\n" % (name, len(rows), len(rows[0]), "\n".join("    {" + ", ".join("0x%04X" % v for v in r) + "}," for r in rows))


if __name__ == "__main__":
    S.dress(True)
    art = M.art_sheet(accent="farm"); cv = Canvas(art); MM.a_art(cv, {}, 0); S.plate(cv)
    assert not M.check_tiles(art)[1]
    T = E.Tiler(); shelf, plate = cells(T, art, SHELF), cells(T, art, PLATE)
    S.dress(True, S.furniture_shelf); art = M.art_sheet(accent="farm"); MM.a_art(Canvas(art), {}, 0)
    assert not M.check_tiles(art)[1]
    furniture = cells(T, art, SHELF)
    E.tiles_png(T.tiles, os.path.join(E.OUT, "farm_tiles.png"), M.p0())
    write_jasc(os.path.join(E.OUT, "farm.pal"), E.pad16(M.shop_pal("farm")) + E.pad16(M.goods_pal()))
    im, pal = S.arrows(); E.save_indexed(im, os.path.join(E.OUT, "farm_arrows.png"), E.pad16(pal))
    with open(os.path.join(E.ROOT, "src/data/shop_farm.h"), "w") as f:
        f.write("// Written by dev_scripts/pinestamp_allotments/export_stall_mart.py: how the farm stall differs from the Mart.\n")
        f.write("#define SHOP_FARM_TILE %d\n" % FIRST)
        for name, (x, y, w, h) in (("SHELF", SHELF), ("PLATE", PLATE)):
            f.write("#define SHOP_%s_X %d\n#define SHOP_%s_Y %d\n#define SHOP_%s_W %d\n#define SHOP_%s_H %d\n" % (name, x, name, y, name, w, name, h))
        f.write("#define SHOP_PLATE_TEXT_X %d // its middle, on the screen\n#define SHOP_ARROW_X %d\n\n" % (S.PLATE_X + S.PLATE_W // 2, S.ARROW_X))
        f.write(c_array("sFarmShelf", shelf) + "\n" + c_array("sFurnitureShelf", furniture) + "\n" + c_array("sFarmPlate", plate))
    print("%d tiles" % len(T.tiles))
