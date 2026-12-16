"""Adds the wool rug (mock_phase8.rug, the ranch's fourth quest) to the end of gTileset_PinestampCottage, for DECOR_WOOL_RUG.

Only ever adds: 6 blocks after the last one, and tiles after the last one. It stops if they're there already.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/install_rug.py [--install] [--picture FILE]
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from world import ROOT, Image, tsio
import mock_phase8 as M

D = os.path.join(ROOT, "data/tilesets/secondary/pinestamp_cottage")
LABELS = os.path.join(ROOT, "include/constants/metatile_labels.h")
FLOOR, PAL = 0x6224, 8                                                  # the boards, and the rug's palette
HOLDS_LARGE = 0x10c3                                                    # what the middle of any other mat has
NAMES = ["WoolRug_%s" % n for n in ("TopLeft", "TopMid", "TopRight", "BottomLeft", "BottomMid", "BottomRight")]


def main():
    meta = open(D + "/metatiles.bin", "rb").read(); attr = open(D + "/metatile_attributes.bin", "rb").read(); first = 512 + len(meta) // 16
    text = open(LABELS).read()
    if "WoolRug" in text:
        sys.exit("it's there already")
    pal = tsio.load_pal(D + "/palettes/%02d.pal" % PAL); sheet = Image.open(D + "/tiles.png"); n = sheet.width * sheet.height // 64
    art = M.art_rgba(M.rug()).convert("RGBA"); px = art.load()
    old = sheet.load(); last = max(i for i in range(n) if any(old[i % 16 * 8 + x, i // 16 * 8 + y] for x in range(8) for y in range(8)))
    tiles, ids, nxt = [], {}, last + 1
    for cy in range(2):
        for cx in range(3):
            e = [FLOOR] * 4
            for k in range(4):
                q = tuple(tuple(0 if not px[cx * 16 + k % 2 * 8 + x, cy * 16 + k // 2 * 8 + y][3] else 1 + [tuple(c) for c in pal[1:]].index(px[cx * 16 + k % 2 * 8 + x, cy * 16 + k // 2 * 8 + y][:3]) for x in range(8)) for y in range(8))
                for f, v in enumerate((q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1]))):
                    if v in ids:
                        e.append(ids[v] | f << 10 | PAL << 12); break
                else:
                    ids[q] = 512 + nxt; nxt += 1; tiles.append(q); e.append(ids[q] | PAL << 12)
            meta += struct.pack("<8H", *e); attr += struct.pack("<H", HOLDS_LARGE)
    assert nxt <= 512
    out = Image.new("P", (128, (nxt + 15) // 16 * 8), 0); out.putpalette(sheet.getpalette()); out.paste(sheet, (0, 0)) if out.height >= sheet.height else None
    assert out.height >= sheet.height
    for i, q in enumerate(tiles):
        i += last + 1
        for y in range(8):
            for x in range(8):
                out.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), q[y][x])
    print(len(tiles), "tiles from", hex(512 + last + 1), "blocks from", hex(first))
    if "--install" not in sys.argv:
        return
    out.save(D + "/tiles.png", bits=4); open(D + "/metatiles.bin", "wb").write(meta); open(D + "/metatile_attributes.bin", "wb").write(attr)
    at = text.index("// end of gTileset_Pinestamp*"); at = text.rindex("#define METATILE_PinestampCottage_Firewood_Last", 0, at); at = text.index("\n", at) + 1
    open(LABELS, "w").write(text[:at] + "".join("#define METATILE_PinestampCottage_%-27s0x%x\n" % (m, first + i) for i, m in enumerate(NAMES)) + text[at:])
    pair = tsio.Pair("primary/secret_base", "secondary/pinestamp_cottage"); im = Image.new("RGB", (48, 32))
    for i in range(6):
        pair.render_meta(im, first + i, i % 3 * 16, i // 3 * 16)
    assert all(im.getpixel((x, y)) == px[x, y][:3] for x in range(48) for y in range(32) if px[x, y][3]), "it draws back differently"
    if "--picture" in sys.argv:
        im.resize((288, 192), 0).save(sys.argv[sys.argv.index("--picture") + 1])


main()
