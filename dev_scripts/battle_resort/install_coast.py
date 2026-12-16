#!/usr/bin/env python3
"""Install the coast road, the avenue with the gateway at its top, and the Gate's Safari Zone building. Close Porymap first.

gTileset_PoketopiaCoast is gTileset_TosaPort's pieces that Pokétopia Gate and Corral City use, at the same ids and tile slots (each map draws
its neighbour with its own tileset), plus the Safari Zone building (gTileset_Lilycove) and the beach parasols (gTileset_Slateport).
Every square of the road is looked up by its picture, so the ground and trees are ones the island's maps already use.

It reads the Gate, so it only runs once: .venv/bin/python -B dev_scripts/battle_resort/install_coast.py [--dry]"""
import json
import os
import struct
import sys
from collections import Counter

import bigisland as B
import layouts as L
import mockups as m
from PIL import Image

OUT = "data/tilesets/secondary/poketopia_coast"
NAME, SET = "PoketopiaCoastRoad", "gTileset_PoketopiaCoast"
TOSA, LILY, SLATE = (m.pair(t) for t in ("gTileset_TosaPort", "gTileset_Lilycove", "gTileset_Slateport"))
SAFARI_PAL, PARASOL_PAL = 8, 10                                   # free once the harbour's pieces are gone
SAFARI_DOOR, SAFARI_AT = 813, (23, 3)
GATEWAY, GATEWAY_AT = json.load(open("dev_scripts/station_gatehouse/kit.json"))["tosa"]["checkpoint_ns"]["rows"], (16, 1)
PARASOLS = ((6, 39, 0), (14, 39, 1), (27, 41, 2))


class Set:
    def __init__(self, keep):
        self.tiles, self.meta, self.attr, self.map = [None] * 512, {}, {}, {}
        self.tiles[0] = [[0] * 8] * 8
        for i in sorted(keep):
            self.meta[i], self.attr[i] = tuple(TOSA.meta(i)), TOSA.attr(i)
            for e in self.meta[i]:
                if e & 1023 >= 512:
                    self.tiles[(e & 1023) - 512] = TOSA.tile(e & 1023)
        self.pals = [list(TOSA.pal(n)) for n in range(16)]
        used = {e >> 12 for v in self.meta.values() for e in v if e & 1023}
        assert not used & {SAFARI_PAL, PARASOL_PAL}, used
        self.pals[SAFARI_PAL], self.pals[PARASOL_PAL] = list(LILY.pal(9)), list(SLATE.pal(11))
        self.kept = sum(t is not None for t in self.tiles)

    def add(self, src, i, pal, attr=None, ground=None):
        """a block of another town's tileset. pal: {its palette: ours}"""
        key = id(src), i
        if key not in self.map:
            out = []
            for k, e in enumerate(src.meta(i)):
                if ground is not None and k < 4:
                    out.append(0)
                    continue
                n, p = e & 1023, e >> 12
                if n >= 512:
                    q = id(src), n
                    if q not in self.map:
                        j = next(j for j in range(1, 496) if self.tiles[j] is None)
                        self.tiles[j], self.map[q] = src.tile(n), 512 + j
                    n = self.map[q]
                out.append(n | e & 0xC00 | pal.get(p, p) << 12)
            j = next(j for j in range(513, 1024) if j not in self.meta)
            if ground is not None:                                # laid on plain sand, without the piece's own
                out[:4] = src.meta(ground)[:4]
            self.meta[j], self.attr[j], self.map[key] = tuple(out), src.attr(i) if attr is None else attr, j
        return self.map[key]

    def write(self):
        os.makedirs(OUT + "/palettes", exist_ok=True)
        im = Image.new("P", (128, 256), 0)
        im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
        px = im.load()
        for n, t in enumerate(self.tiles):
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i] if t else 0
        im.save(OUT + "/tiles.png", bits=4)
        open(OUT + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for i in range(512, 1024) for e in self.meta.get(i, (0,) * 8))))
        open(OUT + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(self.attr.get(i, 0) for i in range(512, 1024))))
        for n in range(16):
            open(OUT + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in self.pals[n]))
        for n in (11, 12):                                        # the houses' windows, lit at night
            open(OUT + f"/palettes/{n}.pla", "w").write(open(f"data/tilesets/secondary/tosa_port/palettes/{n}.pla").read())


def cells(name):
    l, raw = B.blocks(name)
    return l["width"], l["height"], list(raw)


def known():
    """what each block looks like, and how it's usually laid: {picture: (block, block | collision | elevation)}"""
    n = Counter()
    for name in ("PoketopiaGate", "CorralCity", "TosaPort", "Route310", "Route311_West", "Route308", "Route302", "KantuFalls"):
        l, raw = B.blocks(name)
        n.update(v for v in raw if v & 1023 < 512 or l["secondary_tileset"] == "gTileset_TosaPort" and 520 <= v & 1023 <= 538)
    out = {}
    for v, _ in n.most_common():
        out.setdefault(B.meta(v & 1023).tobytes(), v)
    # General pieces those maps don't use: the pale path, tall grass, flowers, the hedge's foot and the beach's corners
    for i, hi in [(i, 3 << 12) for i in (*range(256, 259), *range(264, 267), *range(272, 275), 291, 325)] + [(299, 1 << 12)]:
        out.setdefault(B.meta(i).tobytes(), i | hi)
    return out


def road():
    """the road's squares, from its drawing. The sunshades and signs are put in by hand"""
    r = B.road()
    r.pp = []
    r.ov = [o for o in r.ov if o[0].size != (32, 32)]
    trees, r.tr = r.tr, []
    im, look, out, odd = r.draw(), known(), [], {}
    for y in range(r.h):
        for x in range(r.w):
            c = im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
            v = look.get(c.tobytes())
            if v is None:
                odd.setdefault(c.tobytes(), []).append((x, y))
            out.append(v)
    for x, y in ((x, y) for y in range(r.h) for x in range(r.w)):     # drawn over the grass, so a shade off their own tiles
        if out[y * r.w + x] is None:
            out[y * r.w + x] = {12: 22 | 1 << 10, 16: 4 | 3 << 12}.get(y, 13 | 3 << 12)
    for x, y in trees:                                            # the free-standing tree of the two towns' greens
        for j, row in enumerate(((462 | 3 << 12, 463 | 3 << 12), (468 | 1 << 10, 469 | 1 << 10), (476 | 1 << 10, 477 | 1 << 10))):
            for i, v in enumerate(row):
                assert out[(y + j) * r.w + x + i] & 1023 in (1, 462, 463), (x, y, i, j, out[(y + j) * r.w + x + i] & 1023)
                out[(y + j) * r.w + x + i] = v
    return r, im, out, odd


GRASS, SOLID = 1 | 3 << 12, 1 << 10


def grid(v, w):
    return [list(v[i:i + w]) for i in range(0, len(v), w)]


def wood(g, x0, y0, x1, y1):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            g[y][x] = (468, 469, 484, 485)[y % 2 * 2 + x % 2] | SOLID


def feet(g):
    """where a wood stops, its last row shows the trunks"""
    for y, row in enumerate(g[:-1]):
        for x, v in enumerate(row):
            if v & 1023 in (484, 485) and g[y + 1][x] & 1023 not in (468, 469):
                row[x] = v - 8
    return g


def tree(g, x, y):
    for j, row in enumerate(((462 | 3 << 12, 463 | 3 << 12), (468 | SOLID, 469 | SOLID), (476 | SOLID, 477 | SOLID))):
        g[y + j][x:x + 2] = row


def gate(s):
    """the Safari Zone building where the Battle Park's lodge was; its door is the lodge's, so the warp stays put"""
    w, _, v = cells("PoketopiaGate")
    g = grid(v, w)
    if g[7][25] & 1023 != 732:                                     # take the Gate as it was before this ran
        raise SystemExit("already installed")
    for y in range(2, 8):
        for x in range(23, 30):
            g[y][x] = GRASS
    for x in range(22, 30):                                       # the wood's edge, now that nothing grows below it there
        g[1][x] = (476, 477)[x % 2] | SOLID
    x0, y0 = SAFARI_AT
    for j, row in enumerate(((808, 809, 809, 809, 810), (816, 817, 817, 817, 818), (824, 825, 825, 825, 826), (819, 804, 805, 806, 821), (834, 836, 813, 837, 835))):
        for i, t in enumerate(row):
            # all but the top of the roof draws under people: nobody can stand behind the rest
            g[y0 + j][x0 + i] = s.add(LILY, t, {9: SAFARI_PAL}, 0x1069 if t == SAFARI_DOOR else None) | (0 if t == SAFARI_DOOR else SOLID)
    tree(g, 28, 5)
    g[8][27] = 3 | SOLID
    return g


def coast(s):
    r, _, out, _ = road()
    g = feet(grid(out, r.w))
    # the gateway at the top of the avenue, its back against the wood. The park is through it, so the two tilesets never meet
    wood(g, 0, 0, r.w - 1, 1)
    for x in range(10, 30):
        g[1][x] = (476, 477)[x % 2] | SOLID
    gx, gy = GATEWAY_AT
    for j, row in enumerate(GATEWAY):
        for i, v in enumerate(row):
            if v:
                g[gy + j][gx + i] = v if j else v & 1023 | SOLID
    for x, y, i in PARASOLS:
        for dx in (0, 1):
            g[y][x + dx] = s.add(SLATE, 738 + i * 2 + dx, {11: PARASOL_PAL}, ground=292) | 3 << 12
            g[y + 1][x + dx] = s.add(SLATE, 754 + i * 2 + dx, {11: PARASOL_PAL}, ground=292) | SOLID      # the pole
    return g


def park():
    """today's park without the Night Safari's lodge. The gatehouse to the avenue stays until the park is redrawn"""
    w, h, v = cells("PoketopiaPark")
    g = grid(v, w)
    for y in range(36, 41):
        for x in range(44, 49):
            g[y][x] = (0x33B6, 0x33B5, 0x33BE, 0x33BD)[y % 2 * 2 + x % 2]
    return g


def joins(maps):
    """walk every join: a square you can stand on must lead to one you can stand on, at the same height"""
    for a, b, (ax, ay), (bx, by), n in (("PoketopiaGate", NAME, (31, 0), (0, 18), "y"), (NAME, "CorralCity", (39, 8), (0, 0), "y")):
        A, C = maps[a], maps[b]
        for k in range(60):
            p, q = ((ax, ay + k), (bx, by + k)) if n == "y" else ((ax + k, ay), (bx + k, by))
            if p[1] < len(A) and q[1] < len(C) and p[0] < len(A[0]) and q[0] < len(C[0]):
                u, v = A[p[1]][p[0]], C[q[1]][q[0]]
                if (u >> 10) != (v >> 10):
                    print("  join", a, p, u & 1023, u >> 10 & 3, u >> 12, "|", b, q, v & 1023, v >> 10 & 3, v >> 12)


def picture(g, ts, pri="primary/general"):
    import tsio
    pr = tsio.Pair(pri, ts)
    im = Image.new("RGBA", (len(g[0]) * 16, len(g) * 16))
    for y, row in enumerate(g):
        for x, v in enumerate(row):
            pr.render_meta(im, v & 1023, x * 16, y * 16)
    return im.convert("RGB")


def layout(name, g):
    d = f"data/layouts/{name}"
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % (len(g) * len(g[0])), *(v for row in g for v in row)))
    if not os.path.exists(d + "/border.bin"):
        open(d + "/border.bin", "wb").write(struct.pack("<4H", 468, 469, 484, 485))


def main():
    _, _, corral = cells("CorralCity")
    _, _, old = cells("PoketopiaGate")
    s = Set({v & 1023 for v in corral + old if v & 1023 >= 512} | {v & 1023 for row in GATEWAY for v in row if v and v & 1023 >= 512} | {520, 521, 522, 528, 529, 530, 536, 537, 538})
    maps = {"PoketopiaGate": gate(s), NAME: coast(s), "PoketopiaPark": park(), "CorralCity": grid(corral, 44)}
    print("tiles", sum(t is not None for t in s.tiles), "of 496, kept", s.kept, "| blocks", len(s.meta), "| door", hex(s.map[id(LILY), SAFARI_DOOR]))
    joins(maps)
    if "--dry" in sys.argv:
        return
    s.write()
    for n in ("PoketopiaGate", NAME, "PoketopiaPark"):
        layout(n, maps[n])
    for n, ts in (("PoketopiaGate", "secondary/poketopia_coast"), (NAME, "secondary/poketopia_coast"), ("PoketopiaPark", "secondary/battle_frontier_outside_east")):
        picture(maps[n], ts).save(m.OUT + f"installed_{n}.png")


if __name__ == "__main__":
    main()
