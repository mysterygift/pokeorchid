"""Replace the freestanding GYM sign in gTileset_General_Frlg (metatiles 0x160 top / 0x168 bottom).

Source: gym_sign_src.png (16x32, cropped from source_sheet_1x.png column 3, rows 0-1).
- Sign pixels -> General_Frlg palette 2 (nearest existing colours, no new colours).
- The source's translucent shadow -> grass shadow colour (pal 0 idx 14, 65,180,139) drawn in the
  bottom layer of 0x168, the same colour the old sign's shadow used.
- The six old sign tiles (350/351/366/367/382/383) are overwritten in place, so Saffron City's
  pavement copy (0x304/0x30C) and Cinnabar's 0x2BF pick up the new art too.
- New tiles: 482/483 = sign top (upper half of 0x160 and Saffron 0x304),
             484/485 = grass + shadow (lower half of 0x168's bottom layer).

Usage: .venv/bin/python dev_scripts/gym_sign/install.py [--dry-run]
"""
import os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
TS = os.path.join(ROOT, "data/tilesets/primary/general_frlg")
SAFFRON = os.path.join(ROOT, "data/tilesets/secondary/saffron_city_frlg")

SIGN_PAL = 2
COLOURS = {  # source rgb -> General_Frlg pal 2 index
    (240, 240, 248): 1,   # 246,246,255
    (200, 216, 232): 2,   # 205,222,238
    (144, 160, 176): 4,   # 148,164,180
    (103, 124, 146): 5,   # 123,123,131
    (64, 72, 104): 7,     # 65,74,106
    (216, 104, 96): 12,   # 222,106,98
    (200, 80, 72): 13,    # 205,82,74
}
SHADOW_SRC = (61, 61, 65)
SHADOW_IDX = 14           # pal 0: 65,180,139
GRASS_TILE = 19
T_TOP_L, T_TOP_R, T_SH_L, T_SH_R = 482, 483, 484, 485
OLD = {"top_bl": 350, "top_br": 351, "bot_tl": 366, "bot_tr": 367, "bot_bl": 382, "bot_br": 383}


def ent(tile, pal):
    return tile | pal << 12


def main(dry):
    src = Image.open(os.path.join(HERE, "gym_sign_src.png")).convert("RGBA")
    assert src.size == (16, 32)
    sp = src.load()
    sign = [[0] * 16 for _ in range(32)]
    shadow = [[False] * 16 for _ in range(32)]
    for y in range(32):
        for x in range(16):
            r, g, b, a = sp[x, y]
            if a == 0:
                continue
            if (r, g, b) == SHADOW_SRC:
                shadow[y][x] = True
            else:
                sign[y][x] = COLOURS[(r, g, b)]

    def cut(ox, oy):
        return [row[ox:ox + 8] for row in sign[oy:oy + 8]]

    img = Image.open(os.path.join(TS, "tiles.png"))
    assert img.mode == "P"
    pal = img.getpalette()
    out = img.copy()
    px = out.load()
    tw = out.size[0] // 8

    def get(n):
        return [[px[(n % tw) * 8 + x, (n // tw) * 8 + y] & 15 for x in range(8)] for y in range(8)]

    def put(n, t):
        for y in range(8):
            for x in range(8):
                px[(n % tw) * 8 + x, (n // tw) * 8 + y] = t[y][x]

    for n in (T_TOP_L, T_TOP_R, T_SH_L, T_SH_R):
        assert all(v == 0 for r in get(n) for v in r), "tile %d not free" % n

    grass = get(GRASS_TILE)
    sh = []
    for ox in (0, 8):
        t = [row[:] for row in grass]
        for y in range(8):
            for x in range(8):
                if shadow[24 + y][ox + x]:
                    t[y][x] = SHADOW_IDX
        sh.append(t)
    assert not any(shadow[y][x] for y in range(24) for x in range(16)), "shadow outside bottom half"

    put(T_TOP_L, cut(0, 0)); put(T_TOP_R, cut(8, 0))
    put(OLD["top_bl"], cut(0, 8)); put(OLD["top_br"], cut(8, 8))
    put(OLD["bot_tl"], cut(0, 16)); put(OLD["bot_tr"], cut(8, 16))
    put(OLD["bot_bl"], cut(0, 24)); put(OLD["bot_br"], cut(8, 24))
    put(T_SH_L, sh[0]); put(T_SH_R, sh[1])

    mpath = os.path.join(TS, "metatiles.bin")
    meta = list(struct.unpack("<%dH" % (os.path.getsize(mpath) // 2), open(mpath, "rb").read()))
    # 0x160 top layer: upper half was empty (tile 0)
    assert meta[0x160 * 8 + 4] & 0x3FF == 0 and meta[0x160 * 8 + 5] & 0x3FF == 0
    meta[0x160 * 8 + 4] = ent(T_TOP_L, SIGN_PAL)
    meta[0x160 * 8 + 5] = ent(T_TOP_R, SIGN_PAL)
    # 0x168 bottom layer: lower half grass -> grass + shadow
    assert meta[0x168 * 8 + 2] & 0x3FF == GRASS_TILE and meta[0x168 * 8 + 3] & 0x3FF == GRASS_TILE
    meta[0x168 * 8 + 2] = ent(T_SH_L, 0)
    meta[0x168 * 8 + 3] = ent(T_SH_R, 0)

    spath = os.path.join(SAFFRON, "metatiles.bin")
    smeta = list(struct.unpack("<%dH" % (os.path.getsize(spath) // 2), open(spath, "rb").read()))
    i = 132 * 8  # Saffron 0x304 (= 640 + 132): sign top on pavement
    assert smeta[i + 6] & 0x3FF == 350 and smeta[i + 4] & 0x3FF == 0 and smeta[i + 5] & 0x3FF == 0
    smeta[i + 4] = ent(T_TOP_L, SIGN_PAL)
    smeta[i + 5] = ent(T_TOP_R, SIGN_PAL)

    if dry:
        print("dry run ok")
        return
    out.putpalette(pal)
    out.save(os.path.join(TS, "tiles.png"))
    open(mpath, "wb").write(struct.pack("<%dH" % len(meta), *meta))
    open(spath, "wb").write(struct.pack("<%dH" % len(smeta), *smeta))
    print("installed")


if __name__ == "__main__":
    main("--dry-run" in sys.argv)
