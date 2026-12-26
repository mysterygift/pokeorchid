"""The supplied 16x16 bush, for the lone crowns that stood in for brush and saplings.

With the new tree, a crown with no trunk under it reads as a cut-off tree, so those cells (Pinestamp's
overgrowth, the saplings on the filled-in wells, the visitor centre, two on Six Island) become the bush.
General has no tiles left, so the bush lives in each secondary, on the same tile slots and block ids in
all of them: Pinestamp Allotments joins Pinestamp Terraces and Pinestamp Ranch, and the squares seen
across a join are drawn with the other map's tileset (see the map-join note in the memory).
PinestampRanch has no bushes of its own; it carries the blocks for the join.

The bush sits in the top layer over grass (or tall grass), and the block is COVERED, so someone
standing just below it stays in front of it.
"""
import os, struct
from PIL import Image
import install as I

SECONDARIES = ["pinestamp_allotments", "pinestamp_terraces", "pinestamp_ranch", "kantu_falls_centre",
               "tosa_reserve_wells", "sevii_islands"]
SYMS = {"gTileset_PinestampAllotments", "gTileset_PinestampTerraces", "gTileset_PinestampRanch",
        "gTileset_KantuFallsCentre", "gTileset_TosaReserveWells", "gTileset_SeviiIslands"}
T_TOP, T_BOT = 1000, 1001            # 488, 489 in the secondary's own tiles.png
B_GRASS, B_TALL = 0x338, 0x339       # crown over grass (0x0E / 0x0F), crown over tall grass (0x25)
BUSH_IDS = {s: {0x0E: B_GRASS, 0x0F: B_GRASS, 0x25: B_TALL} for s in SYMS}
# Pinestamp's farm maps have no small-tree trunks at all: every small crown there is brush for Cut
ALL_BRUSH = {"gTileset_PinestampAllotments", "gTileset_PinestampTerraces"}
for _s in ALL_BRUSH:
    BUSH_IDS[_s].update({0xC6: B_GRASS, 0xC7: B_GRASS})
COVERED = 1 << 12

E = I.E
TOP = [E(T_TOP), E(T_TOP, 1), E(T_BOT), E(T_BOT, 1)]


def install(write):
    gen = os.path.join(I.ROOT, "data/tilesets/primary/general")
    gm, ga = I.read_blocks(gen)
    bottom = {B_GRASS: gm[0x0E * 8:0x0E * 8 + 4], B_TALL: gm[0x25 * 8:0x25 * 8 + 4]}
    attr = {B_GRASS: (ga[0x0E] & 0x0FFF) | COVERED, B_TALL: (ga[0x25] & 0x0FFF) | COVERED}
    spr = I.bush()
    tiles = {T_TOP - 512: I.left(spr, 0, 8), T_BOT - 512: I.left(spr, 8, 16)}
    for s in SECONDARIES:
        d = os.path.join(I.ROOT, "data/tilesets/secondary", s)
        img = I.read_tiles(os.path.join(d, "tiles.png"))
        for n in tiles:
            cur = I.get_tile(img, n)
            assert not any(any(r) for r in cur) or cur == tiles[n], "%s tile %d is not blank" % (s, n)
        out = I.put_tiles(img, tiles)
        meta, attrs = I.read_blocks(d)
        for b in (B_GRASS, B_TALL):
            n = b - 512
            cur = meta[n * 8:n * 8 + 8]
            assert not any(cur) or cur == bottom[b] + TOP, "%s block 0x%X is not blank" % (s, b)
            meta[n * 8:n * 8 + 8] = bottom[b] + TOP
            attrs[n] = attr[b]
        print(s, "bush tiles", sorted(n + 512 for n in tiles), "blocks 0x%X 0x%X" % (B_GRASS, B_TALL))
        if write:
            out.save(os.path.join(d, "tiles.png"))
            open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(meta), *meta))
            open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
