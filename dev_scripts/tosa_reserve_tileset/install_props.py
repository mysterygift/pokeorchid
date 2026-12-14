"""Install the approved nature reserve props into gTileset_TosaReserve and add their Porymap prefabs.

Approved mix: V1 footbridges and stumps and fire ring; V2 logs, benches, shelter, trail map, nest box, toadstools, pond
plants. Art: picks.py (and props.py). It adds to the files on disk: blank metatile ids, blank tiles and palette 10's
five empty slots only. props_kit.json records what went where.

usage (.venv/bin/python dev_scripts/tosa_reserve_tileset/install_props.py ...):
  --install    write tiles.png, metatiles.bin, metatile_attributes.bin, palettes/10.pal and props_kit.json. Running it
               again first takes out what the kit lists, so edits made to these metatiles in Porymap are lost
  --prefabs    add or replace the "Reserve: ..." entries in prefabs.json (close Porymap first)
  --render     draw every prefab back out of the installed files -> mockups/r3_installed.png

Footbridges (prefabs carry all this; keep to it when painting by hand):
  elevation    the ground cell at each end 0, the first and last deck cell 4, the deck between them 15. Walkers are then
               drawn over the logs and surfers pass under the 15s. With elevation 3 people would walk under the logs
  layer type   NORMAL, behaviour MB_BRIDGE_OVER_OCEAN on rivers and MB_BRIDGE_OVER_POND_LOW on ponds
"""
import json, os, struct, sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_picks as M  # noqa: E402  (also fills in palette 10)
import picks as Q  # noqa: E402

S, ROOT = M.S, M.S.P.ROOT
DST = os.path.join(ROOT, "data/tilesets/secondary/tosa_reserve")
KIT = os.path.join(S.P.HERE, "props_kit.json")
PREFABS = os.path.join(ROOT, "prefabs.json")
GENERAL, NAME = "gTileset_General", "gTileset_TosaReserve"
GRASS, POND, RIVER = 0x001, 0x0A1, 0x170
NORMAL, COVERED = 0x0000, 0x1000
OCEAN_BRIDGE, POND_BRIDGE, POND_WATER = 0x70, 0x71, 0x10                    # checked with the compiler
LAST_TILE = 496                                             # 496-511 of a secondary belong to opening doors


class Piece:
    def __init__(self, art, ground=GRASS, layer=COVERED, beh=0, solid=True, pal=None):
        """art: 16x16 over the ground metatile. pal: fill a bank's own top layer into the gaps, in this palette"""
        if pal is not None:
            art = S.Scene([[ground]]).bank(art, 0, 0, pal)
        self.art, self.ground, self.attr, self.solid = art, ground, layer | beh, solid


def pieces():
    """{id: Piece}, laid out to read as whole objects in Porymap's 8-wide picker"""
    out = {}

    def block(at, art, cell=lambda x, y: {}, cols=None):
        for y in range(art.h // 16):
            for x in (cols or range(art.w // 16)):
                i = at + y * 8 + x - (cols[0] if cols else 0)
                assert i not in out, hex(i)
                out[i] = Piece(art.crop(x * 16, y * 16, 16, 16), **cell(x, y))

    def tall(a):                                            # 24 px art: 8 px stand up into the row above
        b = S.P.Art(a.w, 32)
        return b.blit(a, 0, 8)
    over = lambda x, y: dict(layer=NORMAL, solid=False) if y == 0 else {}                    # noqa: E731
    block(0x300, tall(Q.bench("front", 3, 2)), over), block(0x303, tall(Q.bench("back", 3, 2)), over)
    block(0x306, Q.bench("east", 2, 2)), block(0x307, Q.bench("west", 2, 2))
    block(0x310, Q.log(4, "plain", 2)), block(0x314, Q.log(3, "mossy", 2))                   # left, branch, middle, right
    block(0x317, Q.stump("plain", 1)), block(0x31E, Q.stump("mossy", 1)), block(0x31F, Q.toadstools(2))
    block(0x350, Q.shelter(2), lambda x, y: dict(solid=not (y == 3 and 0 < x < 4)))
    block(0x355, Q.trail_map(2), over), block(0x357, Q.nest_box(2), over)
    water = dict(ground=POND, beh=POND_WATER, solid=False)
    block(0x330, Q.lily(0, 2), lambda x, y: water), block(0x331, Q.lily(1, 2), lambda x, y: water)
    block(0x332, Q.reeds(0, 2), lambda x, y: dict(water, layer=NORMAL))                      # over a surfer's lap
    block(0x333, Q.reeds(1, 2), lambda x, y: dict(water, layer=NORMAL))
    block(0x334, Q.fire_ring(1))

    def deck(ids, kind, ns, ground, cells, beh, layer=NORMAL):
        a = Q.bridge(kind, 6, ns, 1)
        for i, c in zip(ids, cells):
            assert i not in out, hex(i)
            out[i] = Piece(a.crop(0 if ns else c * 16, c * 16 if ns else 0, 16, 16), ground, layer, beh, False, 9)
    for kind, at, down in (("rope", 0x318, 0x325), ("mossy", 0x320, 0x3A8)):
        for k, (w, l, r, t, b, beh) in enumerate(((RIVER, 0x190, 0x192, 0x189, GRASS, OCEAN_BRIDGE),
                                                  (POND, 0x0B8, 0x0BA, 0x0B1, 0x002, POND_BRIDGE))):
            if kind == "rope":
                e = [at + k * 3 + i for i in range(3)]
                deck(e[:1], kind, False, l, (0,), beh), deck(e[1:2], kind, False, w, (1,), beh), deck(e[2:], kind, False, r, (1,), beh)
                n = [down + k + i * 8 for i in range(3)]
                deck(n[:1], kind, True, t, (0,), beh), deck(n[1:2], kind, True, w, (1,), beh), deck(n[2:], kind, True, b, (1,), 0, COVERED)
            else:                                           # two-cell repeat: start, odd, even, end after even, end after odd
                e = [at + k * 8 + i for i in range(5)]
                deck(e[:1], kind, False, l, (0,), beh), deck(e[1:3], kind, False, w, (1, 2), beh), deck(e[3:], kind, False, r, (1, 2), beh)
                n = [down + k + i * 8 for i in range(5)]
                deck(n[:1], kind, True, t, (0,), beh), deck(n[1:3], kind, True, w, (1, 2), beh), deck(n[3:], kind, True, b, (1, 2), 0, COVERED)
    return out


def prefabs(P):
    """{name: rows of (id, collision, elevation)}"""
    def cell(i):
        return (i, 1, 0) if P[i].solid else (i, 0, 1 if P[i].ground == POND else 3)
    rows = lambda *r: [[cell(i) for i in x] for x in r]  # noqa: E731
    span = lambda at, w, h: rows(*[range(at + 8 * y, at + 8 * y + w) for y in range(h)])  # noqa: E731
    out = {"Bench, front (2)": rows((0x300, 0x302), (0x308, 0x30A)), "Bench, front (3)": span(0x300, 3, 2),
           "Bench, back (2)": rows((0x303, 0x305), (0x30B, 0x30D)), "Bench, back (3)": span(0x303, 3, 2),
           "Bench, facing east": span(0x306, 1, 2), "Bench, facing west": span(0x307, 1, 2),
           "Log (2)": rows((0x310, 0x313)), "Log (3)": rows((0x310, 0x312, 0x313)), "Log with branch (3)": rows((0x310, 0x311, 0x313)),
           "Mossy log (2)": rows((0x314, 0x316)), "Mossy log (3)": span(0x314, 3, 1),
           "Stump": span(0x317, 1, 1), "Mossy stump": span(0x31E, 1, 1), "Toadstools": span(0x31F, 1, 1), "Fire ring": span(0x334, 1, 1),
           "Thatched shelter": span(0x350, 5, 4), "Trail map": span(0x355, 2, 2), "Nest box": span(0x357, 1, 2),
           "Lily pads": span(0x330, 1, 1), "Lily in flower": span(0x331, 1, 1), "Reeds and cattails": span(0x332, 1, 1), "Reeds": span(0x333, 1, 1)}

    def walk(ids, ends):
        d = [(i, 0, 15) for i in ids]
        d[0] = d[0][:2] + (4,)
        d[-1] = d[-1][:2] + (4,)
        return [(GRASS, 0, 0)] + d + [(GRASS, 0, 0)] if ends == 2 else [(GRASS, 0, 0)] + d[:-2] + [d[-2][:2] + (4,), d[-1][:2] + (0,)]
    for k, w in enumerate(("river", "pond")):
        r, d = 0x318 + 3 * k, 0x325 + k
        m, q = 0x320 + 8 * k, 0x3A8 + k
        for n in (3, 4):
            out["Rope bridge, %s E-W (%d)" % (w, n)] = [walk([r] + [r + 1] * (n - 2) + [r + 2], 2)]
            out["Mossy bridge, %s E-W (%d)" % (w, n)] = [walk([m] + [m + 1, m + 2][:n - 2] + [m + 4 if n == 3 else m + 3], 2)]
        out["Rope bridge, %s N-S (4)" % w] = [[c] for c in walk([d, d + 8, d + 8, d + 16], 1)]
        out["Mossy bridge, %s N-S (4)" % w] = [[c] for c in walk([q, q + 8, q + 16, q + 24], 1)]
    return {"Reserve: " + k: v for k, v in out.items()}


def variants(t):
    h = [r[::-1] for r in t]
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


def install():
    ts = S.tsio.Tileset("secondary/tosa_reserve")
    general = S.PAIR.p
    old = json.load(open(KIT)) if os.path.exists(KIT) else dict(metatiles=[], tiles=[])
    meta, attrs, tiles = [list(m) for m in ts.metatiles], list(ts.attrs), [[r[:] for r in t] for t in ts.tiles]
    for i in old["metatiles"]:
        meta[i - 512], attrs[i - 512] = [0] * 8, 0
    used = {e & 0x3FF for m in meta for e in m}
    for t in old["tiles"]:
        if t not in used:
            tiles[t - 512] = [[0] * 8 for _ in range(8)]
    pal = list(ts.pals[10])
    if pal[11:] != Q.PAL10_NEW:
        assert all(c == (0, 0, 0) for c in pal[11:]), "palette 10 is no longer free"
        pal[11:] = Q.PAL10_NEW
    pals = {n: list(S.PAIR.pal(n)) for n in range(13)}
    pals[10] = pal
    free = iter([512 + i for i in range(1, LAST_TILE) if not any(map(any, tiles[i])) and 512 + i not in used])
    index = {}
    for i, t in enumerate(tiles):
        if any(map(any, t)):
            index.setdefault(tuple(map(tuple, t)), 512 + i)
    new = []

    def put(px, n):
        t = [[0 if c is None else pals[n].index(c, 1) for c in r] for r in px]
        for v, f in variants(t):
            k = tuple(map(tuple, v))
            if k in index:
                return index[k] | f | n << 12
        i = next(free)
        tiles[i - 512] = t; index[tuple(map(tuple, t))] = i; new.append(i)
        return i | n << 12

    P = pieces()
    for i, p in sorted(P.items()):
        assert not any(meta[i - 512]), "%#x is in use" % i
        g, ents = general.metatiles[p.ground], []
        for q in range(4):
            px = p.art.crop(q % 2 * 8, q // 2 * 8, 8, 8).px
            cols = {c for r in px for c in r if c}
            if not cols:
                ents.append(g[4 + q]); continue
            n = next((n for n in (2, 9, 10, 5, 3) if cols <= set(pals[n][1:])), None)
            assert n is not None, (hex(i), q, cols)
            assert not g[4 + q] & 0x3FF or p.ground in (0x190, 0x192, 0x189, 0x0B8, 0x0BA, 0x0B1), hex(i)
            ents.append(put(px, n))
        meta[i - 512], attrs[i - 512] = list(g[:4]) + ents, p.attr
    src = Image.open(os.path.join(DST, "tiles.png"))
    img = Image.new("P", src.size, 0); img.putpalette(src.getpalette()); dot = img.load()
    for n, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                dot[n % 16 * 8 + x, n // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(DST, "tiles.png"), bits=4)
    open(os.path.join(DST, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (len(meta) * 8), *(e for m in meta for e in m)))
    open(os.path.join(DST, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    open(os.path.join(DST, "palettes/10.pal"), "w", newline="").write(
        "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in pal))
    json.dump(dict(metatiles=sorted(P), tiles=new, prefabs={k: [["%#05x/%d/%d" % c for c in r] for r in v] for k, v in prefabs(P).items()}),
              open(KIT, "w"), indent=1)
    print("metatiles +%d, tiles +%d, tiles still free %d" % (len(P), len(new), len(list(free))))


def write_prefabs():
    data = json.load(open(PREFABS))
    data = [p for p in data if not (p["secondary_tileset"] == NAME and p["name"].startswith("Reserve: "))]
    for name, rows in prefabs(pieces()).items():
        data.append({"name": name, "width": len(rows[0]), "height": len(rows), "primary_tileset": GENERAL, "secondary_tileset": NAME,
                     "metatiles": [{"x": x, "y": y, "metatile_id": i, "collision": c, "elevation": e}
                                   for y, r in enumerate(rows) for x, (i, c, e) in enumerate(r)]})
    json.dump(data, open(PREFABS, "w"), indent=2)
    print(len(data), "prefabs")


def render():
    pair, cells = S.tsio.Pair("primary/general", "secondary/tosa_reserve"), []
    for name, rows in prefabs(pieces()).items():
        im = Image.new("RGB", (16 * len(rows[0]), 16 * len(rows)))
        for y, r in enumerate(rows):
            for x, c in enumerate(r):
                pair.render_meta(im, c[0], x * 16, y * 16)
        cells.append((name[9:], im))
    wide = [(c, i if i.width >= 64 else S.Image.new("RGB", (64, i.height), S.BG)) for c, i in cells]
    for (c, i), (_, w) in zip(cells, wide):
        if w is not i:
            w.paste(i, (0, 0))
    S.page("r3_installed", "Installed props, drawn from the tileset files", "One per Porymap prefab.", wide, 6, 3)


if __name__ == "__main__":
    for flag, f in (("--install", install), ("--prefabs", write_prefabs), ("--render", render)):
        if flag in sys.argv:
            f()
    if len(sys.argv) == 1:
        sys.exit(__doc__)
