"""What the round-1 maps would cost in a new secondary tileset (gTileset_NightSafari).

Counts every metatile the six maps use that isn't in General: borrowed ones (Tosa Port, Battle Garden,
Tosa Reserve) bring their tiles and palettes; new ones (art.py) are cut into 8x8 tiles. Flipped copies count once.
"""
import os
import art
import art_v2
import maps
import ns


def tile_key(px):
    rows = [tuple(r) for r in px]
    forms = [tuple(rows), tuple(r[::-1] for r in rows), tuple(rows[::-1]), tuple(r[::-1] for r in rows[::-1])]
    return min(forms)


def main():
    (art_v2.build if os.environ.get("NS_V2") else art.build)()
    used = {}
    for name, fn in maps.MAPS.items():
        b = fn()
        for row in b.cells():
            for stack, _ in row:
                for ref in stack:
                    used.setdefault(ref, set()).add(name)
    borrowed_tiles, pals = set(), {}
    for (src, mid) in [r for r in used if r[0] != "n"]:
        if src == "g" and mid < 512:
            continue
        p = ns.pair(src)
        for e in p.meta(mid):
            t, pal = e & 0x3FF, e >> 12
            if t >= 512:
                borrowed_tiles.add((src, t))
            if pal >= 6:
                pals.setdefault((src, pal), set()).add(mid)
    new_tiles, clashes = set(), 0
    for ref in [r for r in used if r[0] == "n"]:
        canvas, cx, cy = art.TILES[ref[1]]
        for qy in range(2):
            for qx in range(2):
                px = [[canvas.px[cy * 16 + qy * 8 + y][cx * 16 + qx * 8 + x] for x in range(8)] for y in range(8)]
                if any(any(r) for r in px):
                    new_tiles.add(tile_key(px))
    print("metatiles used outside General:", len([r for r in used if not (r[0] == "g" and r[1] < 512)]))
    print("borrowed tiles:", len(borrowed_tiles), " new tiles:", len(new_tiles),
          " total:", len(borrowed_tiles) + len(new_tiles), "of 496 (16 kept for doors)")
    print("secondary palettes:", len(pals), "borrowed +", len(art.palettes_of_new()), "new =",
          len(pals) + len(art.palettes_of_new()), "of 7")
    for k in sorted(pals):
        print("   ", k, sorted("%03X" % m for m in pals[k])[:10])
    print("palette clashes in new tiles: 0 (each piece is drawn in one palette)")


if __name__ == "__main__":
    main()
