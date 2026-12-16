"""Aubergines become Eggant Berries.
- The farm's plant is the owner's two pictures of the tree, pixel for pixel (they match frames 3 and 5 of the game's Durin Berry tree):
  flowering while it's nearly grown, with fruit when it's ripe. Crown and trunk fall in different tiles, so the crown is in palette 9 and
  the trunk in 11. Three slots nothing in this tileset drew with take the lilac, the outline and the trunk's dark; its two leaf greens
  are the ones the other crops have.
- In town, the tiles of the stalls and the mat that show the fruit are recoloured where they stand. No id moves. The shared palette 10
  stays as it is (its purple is also the pumpkin-headed scarecrow's trousers); those tiles move to palette 9, which has three blues.

usage: .venv/bin/python -B dev_scripts/pinestamp_tileset/eggant.py [--install]   without it, only says what would change. Run once."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa: F401,F403

SLOT = {c: i + 1 for i, c in enumerate(SLOTS)}; SLOT["."] = 0
TO9 = {**{i: i for i in range(8)}, 8: 14, 9: 14, 10: 15, 15: 9}               # crops palette slot -> cool palette slot
# which metatiles show an aubergine, by tileset
WHERE = {"pinestamp": (0x381, 0x384, 0x389, 0x38c, 0x308, 0x309, 0x30b, 0x30c), "pinestamp_festival": (0x308, 0x309, 0x30b, 0x30c)}


MAT = (0x308, 0x309, 0x30b, 0x30c)                                          # its fruit shares tiles with orange carrots, so there it turns into cabbages


def change(rel):
    """-> ({tile: new 8 x 8 slots}, [(metatile, quadrant)] that move to palette 9)"""
    s = tsio.Tileset("secondary/" + rel); tiles = {}; stay = set()
    for m in WHERE[rel]:
        for e in s.metatiles[m - 512]:
            n = e & 1023
            if e >> 12 == 10 and n >= 512 and any(15 in r for r in s.tiles[n - 512]):
                if m in MAT:
                    tiles[n] = [[{15: 9, 3: 10}.get(v, v) for v in r] for r in s.tiles[n - 512]]; stay.add(n)
                else:                                                       # ink, the fruit's shaded side, becomes the dark blue
                    tiles[n] = [[10 if v == 3 else TO9[v] for v in r] for r in s.tiles[n - 512]]
    users = [(i, q) for i, m in enumerate(s.metatiles) for q, e in enumerate(m) if e & 1023 in tiles]
    assert all(s.metatiles[i][q] >> 12 == 10 for i, q in users), "a changed tile is also used in another palette"
    assert all(512 + i in WHERE[rel] for i, q in users), ["%#x" % (512 + i) for i, q in users]
    return tiles, [(i, q) for i, q in users if s.metatiles[i][q] & 1023 not in stay]


class After:
    """a tileset pair as it would look afterwards"""
    def __init__(self, pair, rel):
        self.p = pair; self.tiles, self.moved = change(rel)

    def __getattr__(self, n):
        return getattr(self.p, n)

    def tile(self, n):
        return self.tiles.get(n) or self.p.tile(n)

    def meta(self, m):
        return [e & 0xFFF | 9 << 12 if (m - 512, q) in self.moved else e for q, e in enumerate(self.p.meta(m))]

    def render_meta(self, *a, **k):
        return tsio.Pair.render_meta(self, *a, **k)

    def render_entry(self, *a, **k):
        return tsio.Pair.render_entry(self, *a, **k)


def install(rel):
    from PIL import Image
    d = os.path.join(ROOT, "data/tilesets/secondary", rel); tiles, moved = change(rel)
    im = Image.open(d + "/tiles.png"); assert im.mode == "P"; dot = im.load()
    for n, t in tiles.items():
        for y in range(8):
            for x in range(8):
                dot[(n - 512) % 16 * 8 + x, (n - 512) // 16 * 8 + y] = t[y][x]
    im.save(d + "/tiles.png", bits=4)
    b = bytearray(open(d + "/metatiles.bin", "rb").read())
    for i, q in moved:
        at = i * 16 + q * 2; e, = struct.unpack_from("<H", b, at); struct.pack_into("<H", b, at, e & 0xFFF | 9 << 12)
    open(d + "/metatiles.bin", "wb").write(b)


FARM = "pinestamp_allotments"
CROWN = {5: 2, 6: 11, 8: 14, 9: 15, 10: 13, 14: 1}                           # the tree's own colours -> palette 9
TRUNK = {2: 11, 3: 12, 4: 8}                                                # -> palette 11
COLOURS = {9: {11: 6, 13: 10}, 11: {8: 4}}                                  # the slots that were free, and which of the tree's colours they take
RIPE, NEW = 0x236, (0x2b2, 0x2b3, 0x2b4, 0x2b5)                             # ripe dry (wet is next); ripe's cell behind, flowering dry and wet, its cell behind


def tree(frame):
    """-> (the cell behind, the plot), 16 x 16 slots each. The tree's foot is on the plot's front edge, so the trunk starts on a tile"""
    from PIL import Image
    im = Image.open(os.path.join(ROOT, "graphics/object_events/pics/berry_trees/durin.png")); cells = [[[0] * 16 for _ in range(16)] for _ in range(2)]
    rows = [y for y in range(32) if any(im.getpixel((frame * 16 + x, y)) % 16 for x in range(16))]; down = 31 - rows[-1]
    for y in rows:
        for x in range(16):
            v = im.getpixel((frame * 16 + x, y)) % 16
            if v:
                cells[(y + down) // 16][(y + down) % 16][x] = (TRUNK if y + down >= 24 else CROWN)[v]
    return cells


def plant():
    """-> ({tile: slots}, {metatile: 8 entries}, {metatile: attributes}, {palette: {slot: colour}})"""
    s = tsio.Tileset("secondary/" + FARM); d = os.path.join(ROOT, "data/tilesets/secondary", FARM)
    att = struct.unpack("<512H", open(d + "/metatile_attributes.bin", "rb").read())
    g = tsio.Tileset("primary/general")
    for k, m in enumerate(s.metatiles):
        for e in m:
            n = e & 1023; t = g.tiles[n] if n < 512 else s.tiles[n - 512]
            assert not set(COLOURS.get(e >> 12, ())) & {v for q in t for v in q}, "a slot is in use: block %#x" % (k + 512)
    assert not any(any(s.metatiles[m - 512]) for m in NEW), "those metatiles aren't blank"
    used = {e & 1023 for k, m in enumerate(s.metatiles) for q, e in enumerate(m) if not (k + 512 in (RIPE, RIPE + 1) and q > 3)}
    free = [n for n in range(512, 512 + 496) if n not in used and n != 512]    # 496 on are for opening doors
    tiles, metas, atts = {}, {}, {}

    def entry(t, p):
        if not any(any(r) for r in t):
            return 0
        for n, u in tiles.items():
            for f, v in enumerate((u, [r[::-1] for r in u], u[::-1], [r[::-1] for r in u[::-1]])):
                if v == t:
                    return n | f << 10 | p << 12
        tiles[free[0]] = t; return free.pop(0) | p << 12

    def top(c, pals):
        return [entry([r[x:x + 8] for r in c[y:y + 8]], pals[y // 8]) for y in (0, 8) for x in (0, 8)]

    soil = [list(s.metatiles[m - 512][:4]) for m in (RIPE, RIPE + 1)]; trod = list(s.metatiles[0x239 - 512][:4])
    for frame, dry, wet, behind in ((5, RIPE, RIPE + 1, NEW[0]), (3, NEW[1], NEW[2], NEW[3])):
        b, p = tree(frame); tb, tp = top(b, (9, 9)), top(p, (9, 11))
        metas[dry], metas[wet], metas[behind] = soil[0] + tp, soil[1] + tp, trod + tb
        atts[dry] = atts[wet] = att[RIPE - 512]; atts[behind] = att[0x239 - 512]
    cols = [tuple(map(int, r.split())) for r in open(os.path.join(ROOT, "graphics/object_events/palettes/npc_3.pal")).read().split("\n")[3:19]]
    return tiles, metas, atts, {p: {a: cols[c] for a, c in q.items()} for p, q in COLOURS.items()}


def put_tiles(d, tiles):
    from PIL import Image
    im = Image.open(d + "/tiles.png"); assert im.mode == "P"; dot = im.load()
    for n, t in tiles.items():
        for y in range(8):
            for x in range(8):
                dot[(n - 512) % 16 * 8 + x, (n - 512) // 16 * 8 + y] = t[y][x]
    im.save(d + "/tiles.png", bits=4)


def install_plant():
    d = os.path.join(ROOT, "data/tilesets/secondary", FARM); tiles, metas, atts, cols = plant(); put_tiles(d, tiles)
    for f, size, vals in (("metatiles.bin", 16, {m: struct.pack("<8H", *e) for m, e in metas.items()}), ("metatile_attributes.bin", 2, {m: struct.pack("<H", a) for m, a in atts.items()})):
        b = bytearray(open(d + "/" + f, "rb").read())
        for m, v in vals.items():
            b[(m - 512) * size:(m - 511) * size] = v
        open(d + "/" + f, "wb").write(b)
    for p, slots in cols.items():
        f = d + "/palettes/%02d.pal" % p; raw = open(f, "rb").read(); nl = b"\r\n" if b"\r\n" in raw else b"\n"; rows = raw.split(nl)
        for k, c in slots.items():
            rows[3 + k] = b"%d %d %d" % c
        open(f, "wb").write(nl.join(rows))


if __name__ == "__main__":
    t, m, _, c = plant(); print(FARM, "%d tiles, %d metatiles, colours" % (len(t), len(m)), c)
    if "--install" in sys.argv:
        install_plant()
    for rel in WHERE:
        t, m = change(rel)
        print(rel, "%d tiles redrawn, %d metatile corners moved to palette 9" % (len(t), len(m)))
        if "--install" in sys.argv:
            install(rel)
