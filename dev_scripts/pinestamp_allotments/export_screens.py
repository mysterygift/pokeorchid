"""The farm's screens (src/allotment_screens.c), from the approved mockups (mock_phase7.py): the parts that never change, small pieces
the screens stamp into their windows, and the goods' icons (goods_icons2.py), a sheet to a palette.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/export_screens.py [--icons]
The icons may have been edited by hand since, so they're only written again with --icons.

Writes graphics/pinestamp_farm/ and src/data/allotment_screens_layout.h"""
import math, os, sys
from mock_phase7 import *                                                   # noqa: F401,F403
import goods_icons2 as G2
import ranch_icons as RI
from kit import *                                                           # noqa: F401,F403
from backdrop import GRID_PAL, grid_tile_image

OUT = os.path.join(ROOT, "graphics/pinestamp_farm"); os.makedirs(OUT, exist_ok=True)
PAL = list(kit.palette("leaf")); PAL[SPARE_A], PAL[SPARE_B] = snap(RED[0]), snap(RED[1])


def pad16(p):
    return [snap(c) for c in p] + [(0, 0, 0)] * (16 - len(p))


def save(im, name, pal):
    out = im.copy(); out.putpalette([c for q in pad16(pal) for c in q] + [0] * 720); out.save(os.path.join(OUT, name), transparency=0, bits=4)


# ---------------------------------------------------------------- what never changes
def base(well):
    im = kit.new_sheet(240, 160, "leaf"); cv = Canvas(im); D.header_band(cv, 0, 239, round_left=False); D.tray(cv, 114)
    if well:
        disc(cv, 20, 137, 16, PANEL_SHADE, None); disc(cv, 20, 137, 15, WHITE, INK); cv.vline(40, 120, 154, PANEL_SHADE); cv.vline(41, 120, 154, WHITE)
    return im


def backgrounds():
    tiles, maps = None, {}
    for n, im in (("tray", base(True)), ("plain", base(False))):
        tiles, tm = to_tiles(im, base=tiles); maps[n] = (tm, im)
    n = len(tiles); g = grid_tile_image().load()
    for ty in range(2):
        for tx in range(2):
            tiles.append(tuple(g[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8)))
    save(tiles_to_image(tiles, maps["tray"][1]), "screens_bg.png", PAL)
    for name, (tm, _) in maps.items():
        cells = [None] * 1024
        for i, item in enumerate(tm):
            if item[0]:
                cells[i // 30 * 32 + i % 30] = item
        write_tilemap(os.path.join(OUT, "screens_%s.bin" % name), cells)
    write_jasc(os.path.join(OUT, "screens_bg.pal"), pad16(PAL) + pad16(GRID_PAL))
    return n


# ---------------------------------------------------------------- stamps
def glyphs():
    im = kit.new_sheet(128, 64, "leaf"); cv = Canvas(im); at = {}
    for k, key in enumerate(("sprout", "hammer", "pot", "coins")):              # the header's badge
        x = 16 * k; rounded_box(cv, x, 0, 14, 12, 3, ACCENT_LIGHT, INK, WHITE, ACCENT); X.centred_sil(cv, x + 1, 1, 13, 10, key, ACCENT_DARK, None)
        at["BADGE_" + key.upper()] = (x, 0, 14, 12)
    for key, x, w in (("A", 64, 8), ("B", 72, 8), ("START", 80, 24)):
        X.keypad(cv, x, 0, key); at["KEY_" + key] = (x, 0, w, 8)
    for key, x in (("L", 64), ("R", 80)):
        w = X.KEYPAD[key][1]; X.keypad(cv, x, 8, key); at["KEY_" + key] = (x, 8, w, 8)
    for k, (key, dk, fc, lt) in enumerate((("up", ACCENT_DARK, ACCENT, ACCENT_LIGHT), ("down", SPARE_A, SPARE_B, WHITE))):
        x = 20 * k; rounded_box(cv, x, 16, 18, 12, 3, fc, INK, lt, dk); X.centred_sil(cv, x + 1, 17, 16, 10, key, WHITE, dk); at["TAG_" + key.upper()] = (x, 16, 18, 12)
    disc(cv, 16, 47, 15, PANEL_SHADE, None); disc(cv, 16, 47, 14, WHITE, INK); at["WELL"] = (0, 31, 32, 32)
    disc(cv, 58, 43, 18, SELECT_DARK, None); disc(cv, 58, 43, 17, SELECT_LIGHT, INK); at["RESULT"] = (39, 24, 38, 38)
    save(im, "screens_glyphs.png", PAL); return at


def burst():
    im = kit.new_sheet(80, 80, "leaf"); cv = Canvas(im)
    for k in range(16):
        a = math.pi * k / 8
        for r in range(28, 40):
            if k % 2 == 0 or r < 34:
                cv.set(round(40 + math.cos(a) * r), round(40 + math.sin(a) * r), SELECT if k % 2 else SELECT_LIGHT)
    disc(cv, 40, 40, 25, SELECT_DARK, None); disc(cv, 40, 40, 24, SELECT_LIGHT, INK); disc(cv, 40, 40, 18, WHITE, SELECT_DARK); save(im, "screens_burst.png", PAL)


# ---------------------------------------------------------------- the goods, in the order of ALLOTMENT_GOOD_*
GOODS = (("CARROTS", "carrots"), ("PAK_CHOI", "pak_choi"), ("CABBAGES", "cabbages"), ("PUMPKINS", "pumpkins"), ("STRAWBERRIES", "strawberries"), ("WHEAT", "wheat"), ("SWEETCORN", "sweetcorn"),
         ("TOMATOES", "tomatoes"), ("EGGANT_BERRIES", "aubergines"), ("STRAW", "straw"), ("VEG_BOX", "vegbox"), ("PICKLES", "pickles"), ("BASKET", "basket"), ("FLOUR", "flour"), ("BREAD", "bread"),
         ("PUMPKIN_TART", "tart"), ("STRAWBERRY_JAM", "strawberry_jam"), ("BERRY_JAM", "berry_jam"), ("CORN_KUEH", "corn_kueh"), ("SAMBAL", "sambal"), ("RICE", "rice"),
         ("RICE_FLOUR", "rice_flour"), ("RICE_DUMPLINGS", "rice_dumplings"), ("PUMPKIN_KUEH", "pumpkin_kueh"),
         # the ranch's (ranch_icons.py)
         ("WOOL", "wool"), ("MILK", "milk"), ("EGGS", "eggs"), ("FEED", "feed"), ("CHEESE", "cheese"), ("CUSHION", "cushion"), ("NASI_LEMAK", "nasi_lemak"))


def goods(write):
    """-> [(sheet, its file, its names)], a picture 32 x 32 each, centred"""
    ic = {**G2.icons(), **RI.icons()}; sheets = {}
    for _, n in GOODS + ((None, "kaya_toast"),):
        own = {**G2.DRAW, **RI.DRAW, "nasi_lemak": ("nasi_lemak",)}.get(n, (n,))[0]; sheets.setdefault(own, []).append(n)        # nasi lemak has a colour too many for the hot palette
    for own, names in sheets.items():
        path = os.path.join(OUT, "goods_%s.png" % own); old = None
        if not write and os.path.exists(path):                                  # what's there already is left as it is, and anything new goes after it
            old = Image.open(path)
            if old.height >= 32 * len(names):
                continue
        cols = [snap(c) for c in dict.fromkeys(G2.PALS[own].values())] if own in G2.PALS else []
        im = Image.new("P", (32, 32 * len(names)), 0); dot = im.load(); cols = [(0, 0, 0)] + list(dict.fromkeys(cols))
        if old:
            p_ = old.getpalette()[:48]; cols = [tuple(p_[i:i + 3]) for i in range(0, 48, 3)]; cols = cols[:max(old.tobytes()) + 1]; im.paste(old, (0, 0))
        for k, n in enumerate(names):
            if old and 32 * k < old.height:
                continue
            a = ic[n]; ox, oy = 16 - a.width // 2, 32 * k + 16 - a.height // 2
            for y in range(a.height):
                for x in range(a.width):
                    p = a.getpixel((x, y))
                    if p[3]:
                        c = snap(p[:3])
                        if c not in cols:
                            cols.append(c)
                        dot[ox + x, oy + y] = cols.index(c)
        assert len(cols) <= 16, (own, len(cols)); save(im, "goods_%s.png" % own, cols)
    return sheets


def main():
    tiles, at = backgrounds(), glyphs(); burst(); write = "--icons" in sys.argv or not os.path.exists(os.path.join(OUT, "goods_hot.png")); sheets = goods(write)
    with open(os.path.join(ROOT, "src/data/allotment_screens_layout.h"), "w") as f:
        f.write("// Made by dev_scripts/pinestamp_allotments/export_screens.py. Don't edit it here.\n#define SCREENS_GRID_TILES %d // two by two\n\nenum\n{\n" % tiles)
        f.write("".join("    GLYPH_%s,\n" % n for n in at) + "};\n\n// In screens_glyphs.png: x, y, width, height\nstatic const u8 sGlyphs[][4] =\n{\n")
        f.write("".join("    [GLYPH_%s] = {%d, %d, %d, %d},\n" % ((n,) + r) for n, r in at.items()) + "};\n\n")
        for own, names in sheets.items():
            f.write("static const u8 sGoods_%s_Gfx[] = INCGFX_U8(\"graphics/pinestamp_farm/goods_%s.png\", \".4bpp\");\nstatic const u16 sGoods_%s_Pal[] = INCGFX_U16(\"graphics/pinestamp_farm/goods_%s.png\", \".gbapal\");\n" % (own, own, own, own))
        f.write("\nenum\n{\n" + "".join("    SHEET_%s,\n" % o.upper() for o in sheets) + "    SHEET_COUNT,\n};\n\nstatic const struct { const u8 *gfx; const u16 *pal; u16 size; } sSheets[SHEET_COUNT] =\n{\n")
        f.write("".join("    [SHEET_%s] = {sGoods_%s_Gfx, sGoods_%s_Pal, sizeof(sGoods_%s_Gfx)},\n" % (o.upper(), o, o, o) for o in sheets) + "};\n\n")
        f.write("#define ICON_KAYA_TOAST ALLOTMENT_GOOD_COUNT\n\nstatic const struct { u8 sheet, frame; } sIcons[ALLOTMENT_GOOD_COUNT + 1] =\n{\n")
        for c, n in GOODS + (("KAYA", "kaya_toast"),):
            o = next(o for o, q in sheets.items() if n in q); f.write("    [%s] = {SHEET_%s, %d},\n" % ("ICON_KAYA_TOAST" if c == "KAYA" else "ALLOTMENT_GOOD_" + c, o.upper(), sheets[o].index(n)))
        f.write("};\n")
    print("%d tiles, sheets:" % tiles, {o: len(n) for o, n in sheets.items()}, "icons written" if write else "icons that were there left alone")


if __name__ == "__main__":
    main()
