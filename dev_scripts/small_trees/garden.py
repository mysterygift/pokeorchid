"""Battle Garden's own copies of the small tree, shaded by the garden walls (secondary tiles 0x2AA-0x2B2).

Each was one of General's tree tiles with the wall's shadow drawn over its top two rows and/or its left
three columns. They are rebuilt from the new tree tiles with the same darkening.
"""
import os
import install as I

D = os.path.join(I.ROOT, "data/tilesets/secondary/battle_garden")
DARKER = {4: 8, 3: 8, 2: 3, 1: 2, 12: 13, 13: 14, 14: 15, 7: 6, 6: 8}
# custom tile: (General tile, h-flip, shade top rows, shade left columns)
SHADED = {0x2AA: (I.T_BODY_T, 0, True, True), 0x2AB: (I.T_BODY_T, 1, True, False),
          0x2AC: (I.T_BODY_B, 0, False, True), 0x2AD: (I.T_TR_T, 0, True, False),
          0x2B0: (I.T_BODY_T, 0, False, True), 0x2B1: (I.T_TR_T, 0, False, True),
          0x2B2: (I.T_TR_B, 0, False, True)}


def install(write):
    gen = I.read_tiles(os.path.join(I.ROOT, "data/tilesets/primary/general/tiles.png"))
    img = I.read_tiles(os.path.join(D, "tiles.png"))
    tiles = {}
    for c, (b, flip, top, lft) in SHADED.items():
        t = I.get_tile(gen, b)
        if flip:
            t = [r[::-1] for r in t]
        t = [[DARKER.get(v, v) if v and ((top and y < 2) or (lft and x < 3)) else v for x, v in enumerate(r)]
             for y, r in enumerate(t)]
        tiles[c - 512] = t
    out = I.put_tiles(img, tiles)
    print("battle_garden shaded tree tiles", sorted(hex(c) for c in SHADED))
    if write:
        out.save(os.path.join(D, "tiles.png"))
