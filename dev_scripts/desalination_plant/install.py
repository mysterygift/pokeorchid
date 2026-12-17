"""Install the Desalination Plant's outdoor maps from the code that drew the approved mockups. Close Porymap first.

  gTileset_DesalinationPlant    the coast road and the plant as you find it
  gTileset_DesalinationRuin     the plant afterwards
  gTileset_TosaPort             four blocks more: a barrier and a cone, on grass and on cobble, for Inka City's road works

A map draws its neighbour with its own tileset, so whatever is seen across a join has the same block numbers and tile slots in both sets: Inka City's last
columns are kept from gTileset_TosaPort, and the road and pipes between the coast and the plant are packed first, for both.

usage: .venv/bin/python -B dev_scripts/desalination_plant/install.py [--dry] [--out FOLDER] [--force]   (don't run it again after editing the maps in Porymap)"""
import copy
import json
import os
import struct
import sys

import pack                                                        # first: it teaches kit.Room to remember its blocks
import art
import art_game
import coast
import crater
import exterior as ex
import kit

AP = "changu_airport"
INKA_IDS = (0x209, 0x20A, 0x219, 0x21A, 0x291, 0x292, 0x299, 0x29A, 0x2A1, 0x2A2, 0x2A9, 0x2AA, 0x2B1, 0x2B2)
WORKS = {("barrier", "grass"): 0x2EC, ("barrier", "cobble"): 0x2ED, ("cone", "grass"): 0x2EE, ("cone", "cobble"): 0x2EF}
MB_NON_ANIMATED_DOOR = 0x60
SOLID = 1 << 10
pal = lambda s, n: [tuple(c) for c in kit.pair(s).pal(n)]
swap = lambda p, m: [tuple(m.get(c, c)) for c in p]


def part(m, y0, y1):
    """some rows of a room, as a room"""
    r = copy.copy(m)
    r.h, r.im, r.base = y1 - y0, m.im.crop((0, y0 * 16, m.w * 16, y1 * 16)), {(x, y - y0): v for (x, y), v in m.base.items() if y0 <= y < y1}
    r.two = None
    return r


def more(pk, pals):
    """the same set with more palettes"""
    q = pack.Pack({**{i: p for i, p in pk.pals.items() if i > 5}, **pals})
    q.tiles, q.meta, q.attr, q.ids, q.cache = list(pk.tiles), dict(pk.meta), dict(pk.attr), dict(pk.ids), dict(pk.cache)
    for i, t in enumerate(q.tiles):
        if t:
            q.learn(512 + i, t)
    return q


def cells(m, grid, doors=()):
    """block numbers with what stops you. General's water stays water even where the drawing calls it solid: you wade in the shallows and surf on the sea"""
    wet = {n: {0x17: 3 << 12, 0x15: 1 << 12, 0x10: 1 << 12}.get(kit.pair(AP).attr(n) & 0xFF) for n in range(512)}
    out = []
    for y in range(m.h):
        for x in range(m.w):
            n = grid[y][x]
            out.append(n | (0 if (x, y) in doors else wet[n] if wet.get(n) else SOLID if m.solid[y][x] else 3 << 12))
    return out


def goods():
    """one palette for the warehouse's drums and sacks, which use two there: the same one, in the same order, as airport_ops_tileset/copies.py makes"""
    c, out = kit.pair("changu_cargo"), [(0, 0, 0)]
    for n in (0x285, 0x286, 0x25A):
        for e in c.meta(n)[4:]:
            t = pack.flip(tuple(map(tuple, c.tile(e & 1023))), e >> 10 & 1, e >> 11 & 1)
            out += [q for q in dict.fromkeys(tuple(c.pal(e >> 12)[v]) for r in t for v in r if v) if q not in out]
    assert len(out) <= 16, len(out)
    return out


def town(tp):
    """the road works' four blocks, in Tosa Port's free slots"""
    A = kit.pair(AP)
    used = {e & 1023 for n, m in enumerate(tp.metatiles) if 512 + n not in WORKS.values() for e in m}
    free = [i for i in (387, 389, 394, 395, 400, 401, 402, 403) if 512 + i not in used]      # old drawings no block uses any more
    slot, metas = {}, {}
    under = {"grass": kit.pair("tosa_port").meta(0x001)[:4], "cobble": kit.pair("tosa_port").meta(0x209)[:4]}
    for (what, ground), n in WORKS.items():
        top = []
        for e in A.meta({"barrier": 0x317, "cone": 0x30F}[what])[4:]:
            if e & 1023 not in slot:
                slot[e & 1023] = 512 + free.pop(0)
            top.append(slot[e & 1023] | e & 0xFC00)
        metas[n] = (*under[ground], *top)
    return {v - 512: A.tile(k) for k, v in slot.items()}, metas


def main():
    if not {"--dry", "--out", "--force"} & set(sys.argv):
        sys.exit("Stopped: the drums and sacks were redrawn in place on 17 December 2026, and this would draw the old ones back. docs/orchid/desalination_plant.md says what "
                 "to bring up to date first. --dry and --out FOLDER are safe, and --force goes ahead anyway.")
    out = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else kit.ROOT
    road, before, after = coast.coast(art_game, False), ex.intact(art_game, False), ex.ruin(art_game, False)
    kept = {n: kit.pair("tosa_port").meta(n) for n in INKA_IDS}
    tiles, metas = town(kit.tsio.Tileset("secondary/tosa_port"))
    base = pack.Pack({6: pal(AP, 6), 12: pal(AP, 12)})
    base.held = {(n, "block") for n in (*INKA_IDS, *metas)} | {e & 1023 for v in kept.values() for e in v if e & 1023 >= 512} | {512 + i for i in tiles}
    for m, y0, y1, n in ((road, 0, 9, "coast, top rows"), (before, 36, ex.H, "plant, bottom rows"), (after, 36, ex.H, "ruin, bottom rows")):
        pack.pack(base, part(m, y0, y1), n)
    assert not base.why, base.why
    brick = sorted({*art.BRICK.values(), *art.BK, *art.FIRE, (41, 49, 90), (255, 255, 255)})
    plant = more(base, {7: pal(AP, 7), 8: [(0, 0, 0)] + brick, 9: pal("changu_cargo", 7), 10: goods()})
    ruin = more(base, {7: swap(pal(AP, 6), ex.TAR), 8: swap(pal(AP, 2), ex.CHAR), 9: pal("facility", 6), 10: swap(pal(AP, 2), crater.TURF), 11: swap(pal(AP, 2), crater.TAR)})
    plant.held = base.held
    plant.keep(kit.pair("tosa_port"), INKA_IDS)                      # Inka City's end of the street
    for i, t in tiles.items():
        assert plant.tiles[i] is None
        plant.tiles[i] = tuple(map(tuple, t))
    for n, e in metas.items():
        assert n not in plant.meta
        plant.meta[n], plant.attr[n] = e, pack.COVERED
    for k in [k for k in plant.cache if k[2] in INKA_IDS]:
        del plant.cache[k]
    plant.kept = set(INKA_IDS)                                       # the airport has the same blocks at the same numbers
    done = {}
    for name, pk, m, doors in (("Route315", plant, road, ()), ("DesalinationPlant", plant, before, (ex.DOORS["front"],)), ("DesalinationPlant_Ruin", ruin, after, ())):
        own = (pk.pals.pop(10), pk.index.pop(10)) if name == "Route315" else None        # palette 10 is the goods' alone: copies.py counts on it
        g = pack.pack(pk, m, name, {d: MB_NON_ANIMATED_DOOR for d in doors})
        if own:
            pk.pals[10], pk.index[10] = own
        done[name] = m, g, cells(m, g, doors)
    for n, pk in (("plant", plant), ("ruin", ruin)):
        print(n, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 512, squares that don't fit", pk.why[:6])
    if plant.why or ruin.why or "--dry" in sys.argv:
        return 1 if plant.why or ruin.why else 0
    pack.write(plant, out + "/data/tilesets/secondary/desalination_plant"), pack.write(ruin, out + "/data/tilesets/secondary/desalination_ruin")
    for name, (m, g, v) in done.items():
        d = f"{out}/data/layouts/{name}"
        os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(v), *v))
        open(d + "/border.bin", "wb").write(struct.pack("<4H", *(n | SOLID for n in ((0x170,) * 4 if name == "Route315" else (0x1D4, 0x1D5, 0x1E4, 0x1E5)))))       # open sea, so a surfer sees no trees in it
        _, bad = pack.same(m, g, "desalination_ruin" if "Ruin" in name else "desalination_plant")
        print(name, "squares that differ from the drawing:", bad)
    # the town
    from PIL import Image
    d = kit.ROOT + "/data/tilesets/secondary/tosa_port"
    im = Image.open(d + "/tiles.png")
    px = im.load()
    for i, t in tiles.items():
        for j in range(8):
            for k in range(8):
                px[i % 16 * 8 + k, i // 16 * 8 + j] = t[j][k]
    im.save(d + "/tiles.png", bits=4)
    for f, size, rows in (("metatiles", 16, {n: struct.pack("<8H", *e) for n, e in metas.items()}), ("metatile_attributes", 2, {n: struct.pack("<H", pack.COVERED) for n in metas})):
        raw = bytearray(open(f"{d}/{f}.bin", "rb").read())
        for n, b in rows.items():
            raw[(n - 512) * size:(n - 512) * size + size] = b
        open(f"{d}/{f}.bin", "wb").write(raw)
    inka()


def inka():
    """the street carried on to the edge, with the road works knocked aside. InkaCity's script stands them up until the Power Plant is saved: the coast road
    shows the map as it is stored here, and can only be seen from after that"""
    p = kit.ROOT + "/data/layouts/InkaCity/map.bin"
    if (struct.unpack("<%dH" % (46 * 38), open(p, "rb").read())[13 * 46 + 43] & 1023) in WORKS.values():
        return print("Inka City: already done")
    old, new = coast.inka(False), coast.inka(True)
    v = list(struct.unpack("<%dH" % (new.w * new.h), open(p, "rb").read()))
    changed = 0
    for (x, y), (sec, n) in new.base.items():
        if old.base[x, y] != (sec, n):
            solid = new.solid[y][x]
            v[y * new.w + x] = n | (SOLID if solid else 3 << 12)
            changed += 1
        elif old.solid[y][x] != new.solid[y][x]:
            v[y * new.w + x] = v[y * new.w + x] & 1023 | (SOLID if new.solid[y][x] else 3 << 12)
    for x, y, k in ((43, 13, "barrier"), (41, 16, "barrier"), (42, 12, "cone"), (40, 17, "cone")):
        v[y * new.w + x] = WORKS[k, "grass"] | SOLID | 3 << 12
        changed += 1
    open(p, "wb").write(struct.pack("<%dH" % len(v), *v))
    print("Inka City: squares changed", changed)


if __name__ == "__main__":
    sys.exit(main())
