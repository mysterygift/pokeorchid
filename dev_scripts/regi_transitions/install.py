"""Write the picked Regi transition designs (from mockups.py) as game graphics:
graphics/battle_transitions/<name>.png (4bpp tileset, cut from the picture, flips reused; none for a design on
vanilla's 32px grid, which uses regis.png's dot as Regirock/Regice/Registeel do),
<name>.bin (32x32 tilemap, palette 15) and <name>.pal (colours 10 rim, 11 ring, 12 fill, like vanilla's).

Dry run by default (writes to the scratch folder given by --out, or mockups/install_check/);
--write puts them in graphics/battle_transitions/. Safe to rerun: it only writes these files.

run:  .venv/bin/python dev_scripts/regi_transitions/install.py [--write]
"""
import argparse, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mockups as M  # noqa: E402

# owner's picks: transition file name -> mockup design
PICKS = {
    "regigigas": "regigigas_green_v1",  # 2026-12-26
    "regidrago": "regidrago_v2",        # 2026-12-26
    "regieleki": "regieleki_v2",        # 2026-12-26
}


def regis_tiles():
    """vanilla's graphics/battle_transitions/regis.png as a list of 64 tiles"""
    im = Image.open(os.path.join(M.BT, "regis.png"))
    px = im.load()
    return [tuple(px[(n % 16) * 8 + x, (n // 16) * 8 + y] for y in range(8) for x in range(8)) for n in range(64)]


def grid_map(dots):
    """designs on vanilla's grid (32px dots, whole tiles): a tilemap onto regis.png's dot, tiles 1-4, 17-20, 33-36, 49-52"""
    tmap = [0] * 1024
    for tx, ty, size, _ in dots:
        for r in range(4):
            for c in range(4):
                assert tmap[(ty + r) * 32 + tx + c] == 0, "dots overlap"
                tmap[(ty + r) * 32 + tx + c] = (1 + c + 16 * r) | (15 << 12)
    return tmap


def picture(dots, shift):
    """256x256 indexed picture of BG0 (0 clear, 10-12 the dot colours)"""
    g = [[0] * 256 for _ in range(256)]
    for tx, ty, size, _ in dots:
        art = M.DOTS[size]
        for y, row in enumerate(art):
            for x, v in enumerate(row):
                X, Y = tx * 8 + x + shift, ty * 8 + y
                if v and 0 <= X < 256 and Y < 256:
                    g[Y][X] = v
    return g


def cut(g):
    """unique tiles (tile 0 blank) and a 32x32 tilemap, reusing h/v flips"""
    tiles, index, tmap = [tuple([0] * 64)], {tuple([0] * 64): (0, 0)}, []
    for ty in range(32):
        for tx in range(32):
            t = tuple(g[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
            if t not in index:
                n = len(tiles)
                tiles.append(t)
                rows = [t[r * 8:r * 8 + 8] for r in range(8)]
                for f, rr in ((0, rows), (1, [r[::-1] for r in rows]), (2, rows[::-1]),
                              (3, [r[::-1] for r in rows[::-1]])):
                    index.setdefault(tuple(v for r in rr for v in r), (n, f))
            n, f = index[t]
            tmap.append(n | (f << 10) | (15 << 12) if n else 0)
    return tiles, tmap


def write(name, design, out):
    dots = M.DESIGNS[design]
    rim, ring, fill = dots[0][3]
    assert all(d[3] == (rim, ring, fill) for d in dots), "one colour ramp per transition"
    grid = all(d[2] == 4 for d in dots) and not M.SHIFT.get(design)
    if grid:   # vanilla's own dot tiles, like Regirock/Regice/Registeel: only a tilemap and a palette
        tiles, tmap = regis_tiles(), grid_map(dots)
    else:
        tiles, tmap = cut(picture(dots, M.SHIFT.get(design, 0)))
    pal = [(0, 0, 0)] * 16
    pal[10], pal[11], pal[12] = rim, ring, fill
    w = 16
    h = (len(tiles) + w - 1) // w
    im = Image.new("P", (w * 8, h * 8), 0)
    im.putpalette([v for c in pal for v in c])
    px = im.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(i % w) * 8 + x, (i // w) * 8 + y] = t[y * 8 + x]
    if not grid:
        im.save(os.path.join(out, name + ".png"))
    open(os.path.join(out, name + ".bin"), "wb").write(struct.pack("<1024H", *tmap))
    with open(os.path.join(out, name + ".pal"), "w", newline="") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in pal))
    # check: draw the written files back and compare with the mockup's BG0
    back = Image.new("RGBA", (256, 160), (0, 0, 0, 0))
    bp = back.load()
    for i, e in enumerate(tmap[:32 * 20]):
        t, f = tiles[e & 0x3FF], (e >> 10) & 3
        for y in range(8):
            for x in range(8):
                sx, sy = (7 - x if f & 1 else x), (7 - y if f & 2 else y)
                v = t[sy * 8 + sx]
                if v:
                    bp[(i % 32) * 8 + x, (i // 32) * 8 + y] = pal[v] + (255,)
    ref = M.bg0(dots, M.SHIFT.get(design, 0))
    same = list(back.get_flattened_data()) == [p if p[3] else (0, 0, 0, 0) for p in ref.get_flattened_data()]
    print(f"{name}: " + ("regis.png's dot" if grid else f"{len(tiles)} tiles ({len(tiles) * 32} bytes raw)")
          + f", redraw matches mockup: {same}")
    return same


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--out")
    a = ap.parse_args()
    M.DESIGNS.update(M.designs())
    out = os.path.join(M.ROOT, "graphics", "battle_transitions") if a.write else \
        (a.out or os.path.join(HERE, "mockups", "install_check"))
    os.makedirs(out, exist_ok=True)
    ok = all(write(n, d, out) for n, d in PICKS.items())
    print("wrote to", out)
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
