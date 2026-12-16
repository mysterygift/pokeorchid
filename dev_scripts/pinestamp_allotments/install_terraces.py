"""Pack what terraces3.py draws into gTileset_PinestampTerraces, and lay out the five maps the terraces are put together from.

PinestampTerraces (nothing rebuilt yet) and PinestampTerraces_Rebuilt1 to 4. src/allotment.c copies the one that fits and adds the
rice: each rice block is four in a row, bare, seedlings, young and ripe, from METATILE_PinestampTerraces_Paddies on.

Once the owner has edited the tileset or a map in Porymap, what's in data/ is the source: don't run --install again.

usage (.venv/bin/python -B dev_scripts/pinestamp_allotments/install_terraces.py ...; close Porymap first):
  (nothing)    pack it and check it, and write nothing
  --install    the tileset, the five layouts, the label and the contour table in src/data/allotment_terraces.h
  --render     draw the installed maps back out and compare them with the art
"""
import json, os, shutil, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import terraces3 as A
from terraces3 import W, H, SL, SR, TOP, DYKE, LINES, N, PALS, PROPS, KIT, ROOT, Image, tsio

NAME, REL = "PinestampTerraces", "pinestamp_terraces"
SEC = os.path.join(ROOT, "data/tilesets/secondary")
LAYOUTS = [NAME] + ["%s_Rebuilt%d" % (NAME, n) for n in (1, 2, 3, 4)]
STAGES = (None, "Seedling", "Young", "Ripe")
NORMAL, COVERED = 0x0000, 0x1000
SOLID = {0x1d4, 0x1d5, 0x1dc, 0x1dd, 0x1e4, 0x1e5, 0x00d, 0x00e, 0x015, 0x0e0}                         # as on the farm
FARM = tsio.Tileset("secondary/pinestamp_allotments")
# Crossing to the farm, the screen already holds its first seven rows, drawn with this tileset's blocks, and only its tiles change. So any
# block of the farm's own in those rows is copied here under the same id, entries and all (it never shows while this tileset is loaded)
AHEAD = sorted({v & 1023 for n in ("", "_Cleared", "_Built") for y in range(7) for x in range(SL - 8, SR + 10)
                for v in struct.unpack_from("<H", open(os.path.join(ROOT, "data/layouts/PinestampAllotments%s/map.bin" % n), "rb").read(), (y * 48 + x) * 2) if v & 1023 > 511})
SLOT = {}                                                                   # palette letter -> slot


def behaviour(name):
    src = '#include "constants/metatile_behaviors.h"\nint v = %s;\n' % name
    out = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-std=gnu17", "-iquote", "include", "-Iinclude", "-S", "-o", "-", "-x", "c", "-"], input=src, capture_output=True, text=True, cwd=ROOT,
                         env=dict(os.environ, PATH=os.environ["PATH"] + ":/opt/devkitpro/devkitARM/bin")).stdout
    return int(out.split(".word")[1].split()[0])


class Pack:
    def __init__(self):
        self.tiles, self.index = [((0,) * 8,) * 8], {}
        self.meta, self.attr, self.ids = [(0,) * 8], [COVERED], {}

    def tile(self, rows):
        for v, f in ((rows, 0), (tuple(r[::-1] for r in rows), 1 << 10), (rows[::-1], 1 << 11), (tuple(r[::-1] for r in rows[::-1]), 3 << 10)):
            if v in self.index:
                return self.index[v] | f
        self.index[rows] = 512 + len(self.tiles); self.tiles.append(rows)
        return self.index[rows]

    def entry(self, e):
        if e is None:
            return 0
        if e[0] == "g":
            assert e[1] & 1023 < 512
            return e[1]
        if e[0] == "f":
            return e[1] | SLOT["s"] << 12
        return self.tile(tuple(tuple(PALS[e[0]].index(c) + 1 if c else 0 for c in r) for r in e[1])) | SLOT[e[0]] << 12

    def prop(self, e):
        """a farm piece's own tile, colours and slot"""
        return e if e & 1023 < 512 else self.tile(tuple(map(tuple, FARM.tiles[(e & 1023) - 512]))) ^ (e & 0xC00) | e & 0xF000

    def block(self, entries, attr):
        k = (tuple(entries), attr)
        if k not in self.ids:
            while 512 + len(self.meta) in AHEAD:
                m = 512 + len(self.meta); self.meta.append(tuple(FARM.metatiles[m - 512])); self.attr.append(FARM.attrs[m - 512])
            self.ids[k] = 512 + len(self.meta); self.meta.append(k[0]); self.attr.append(attr)
        return self.ids[k]


def build():
    used = {e >> 12 for n in PROPS for r in KIT["pinestamp_allotments"]["prefabs"][n] for c in r for e in tsio.Pair.meta(A.terraces(0).pair, int(c.split("/")[0], 16)) if e & 1023 > 511}
    free = [n for n in range(6, 13) if n not in used]
    print("the props use palettes", sorted(used), "and the terraces", free[:4])
    SLOT.update(zip("wbrs", free))
    P, wading = Pack(), behaviour("MB_SHALLOW_WATER")
    worlds = {s: A.terraces(4, {(k, i): s for k in range(4) for i in (0, 1)}) for s in STAGES}
    packs = {s: w.hill.pack(w) for s, w in worlds.items()}
    bare = worlds[None].hill.cells

    def attr(hill, cell, bt):
        kind = hill.cells.get(cell, ("",))[0]
        if kind == "wade":
            return (NORMAL if any(e and e[0] == "r" for e in bt[1]) else COVERED) | wading
        return COVERED

    def entries(bt):
        return [P.entry(e) for e in bt[0] + bt[1]]

    # the rice, four blocks to a kind, before anything else. A kind is whatever one bare block turns into
    rice, first = {}, len(P.meta)
    for cell in sorted(bare):
        if bare[cell][0] == "bank":
            continue
        kind = tuple((packs[s][cell], attr(worlds[s].hill, cell, packs[s][cell])) for s in STAGES)
        if len({k[0] for k in kind}) == 1:
            continue                                                        # a bend, or the wade row under nothing
        rice.setdefault(kind, []).append(cell)
    while (len(P.meta)) % 8:                                                # 8 to a row in Porymap
        P.meta.append((0,) * 8); P.attr.append(COVERED)
    first = len(P.meta)
    blocks = {}
    for kind, cells in sorted(rice.items(), key=lambda kv: kv[1][0]):
        blocks[kind] = 512 + len(P.meta)
        for bt, a in kind:
            P.meta.append(tuple(entries(bt))); P.attr.append(a)
        P.ids[P.meta[blocks[kind] - 512], P.attr[blocks[kind] - 512]] = blocks[kind]                    # the same thing on a half-rebuilt hillside
    last = len(P.meta)
    assert len({P.meta[b - 512] for b in blocks.values()}) == len(blocks), "two kinds of rice look the same when they're bare"
    print(len(blocks), "kinds of rice block, from %#x" % (512 + first))

    maps, ground = [], {}
    for n in range(5):
        w = A.terraces(n); h, out = w.hill, w.hill.pack(w)
        assert not h.clash, h.bad
        grid = {}
        for (x, y), m in w.g.items():
            solid, kind = m in SOLID, h.cells.get((x, y), ("",))[0]
            if (x, y) in out:
                assert w.pair.attr(m) >> 12 == 1 or not any(w.pair.meta(m)[4:]), (x, y, hex(m))
                b = P.block(entries(out[x, y]), attr(h, (x, y), out[x, y]))
                stair = x in (SL, SR) and TOP[0] - 2 <= y <= TOP[3] + 3
                solid = not (kind == "wade" or stair and not solid)
            elif m >= 512:
                e = tuple(P.prop(v) for v in FARM.metatiles[m - 512])
                b, solid = P.block(e, FARM.attrs[m - 512]), m != 0x249      # you can walk behind the scarecrow's hat
            else:
                solid |= y < 26 and not 8 <= x <= 41                        # between the wall and the first trees
                b, solid = m, solid or y < TOP[3] + 3 and x not in (SL, SR) or y < TOP[0] - 2
            grid[x, y] = b | (0x400 if solid else 0) | (0 if solid else 3) << 12
        maps.append(grid)
    return P, maps, worlds, (512 + first, 512 + last)


def reach(grid):
    seen, todo = set(), [(SL, H - 1)]
    while todo:
        c = todo.pop()
        if c in seen or c not in grid or grid[c] & 0xC00:
            continue
        seen.add(c); todo += [(c[0] + a, c[1] + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))]
    return seen


def contour():
    """rows each column's terraces stand above the middle of the map"""
    up = {SL: 0, SR: 0}
    for side in (0, 1):
        for d in range(N):
            up[SL - 1 - d if side == 0 else SR + 1 + d] = sum(LINES[side][:d])
    return [up[x] for x in range(W)]


def check(P, maps, worlds, paddies):
    assert all(P.meta[m - 512] == tuple(FARM.metatiles[m - 512]) for m in AHEAD), AHEAD
    assert len(P.tiles) <= 496 and len(P.meta) <= 512, (len(P.tiles), len(P.meta))
    print(len(P.tiles), "tiles of 496,", len(P.meta), "blocks of 512")
    up = contour()
    for n, g in enumerate(maps):
        r = reach(g)
        xs, ys = {x for x, y in r}, {y for x, y in r}
        assert min(xs) >= 7 and max(xs) <= 42 and min(ys) == (6 if n == 4 else TOP[4 - n - 1] + 3 if n else TOP[3] + 3), (n, min(xs), max(xs), min(ys))
        assert all(y >= 28 or 7 <= x <= 42 for x, y in r) and all(y <= 31 or 21 <= x <= 28 for x, y in r)
        assert all(g[x, y] & 1023 < 512 for x in range(W) for y in range(H - 7, H)), "the farm draws these rows with its own tileset"
        for (x, y), v in g.items():                                         # what src/allotment.c works out from the contour
            k, row = divmod(y + up[x] - TOP[0], 4)
            if paddies[0] <= v & 1023 < paddies[1]:
                assert 0 <= k < 4 and row < 3 and 3 - k < n and x not in (SL, SR), (n, x, y)
                assert (v & 1023) - paddies[0] & 3 == 0
                kind = worlds[None].hill.cells[x, y]
                assert kind[1] == k and kind[2] == (x > SR) and (kind[0] == "rice") == (row != 1), (x, y, kind, k, row)
            elif worlds[None].hill.cells.get((x, y), ("",))[0] == "rice":
                assert 3 - k >= n, (n, x, y)
    print("everywhere the player can stand is checked: the map's edge is never on the screen")


def picture(g, meta, tileset):
    im = Image.new("RGB", (W * 16, H * 16))
    for (x, y), v in g.items():
        tileset.render_meta(im, v & 1023, x * 16, y * 16)
    return im


def write(P, maps, paddies):
    d = os.path.join(SEC, REL); shutil.rmtree(d, ignore_errors=True); os.makedirs(d + "/palettes")
    im = Image.new("P", (128, 256), 0); im.putpalette([v for i in range(16) for v in (i * 17,) * 3]); dot = im.load()
    for n, t in enumerate(P.tiles):
        for y in range(8):
            for x in range(8):
                dot[n % 16 * 8 + x, n // 16 * 8 + y] = t[y][x]
    im.save(d + "/tiles.png", bits=4)
    meta, attrs = P.meta + [(0,) * 8] * (512 - len(P.meta)), P.attr + [0] * (512 - len(P.attr))
    open(d + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in meta for e in m)))
    open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *attrs))
    for n in range(16):
        l = next((l for l, s in SLOT.items() if s == n), None)
        p = (([FARM.pals[n][0]] + PALS[l] + [(0, 0, 0)] * 15)[:16]) if l else FARM.pals[n]
        assert len(p) == 16, (n, len(p))
        open(d + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in p))
    for name, g in zip(LAYOUTS, maps):
        d = os.path.join(ROOT, "data/layouts", name); os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % (W * H), *(g[x, y] for y in range(H) for x in range(W))))
        shutil.copy(os.path.join(ROOT, "data/layouts/PinestampAllotments/border.bin"), d)
    path = os.path.join(ROOT, "data/layouts/layouts.json"); s = open(path).read(); have = json.loads(s)
    new = [{"id": "LAYOUT_PINESTAMP_TERRACES" + n[len(NAME):].upper(), "name": n + "_Layout", "width": W, "height": H, "primary_tileset": "gTileset_General",
            "secondary_tileset": "gTileset_" + NAME, "border_filepath": "data/layouts/%s/border.bin" % n, "blockdata_filepath": "data/layouts/%s/map.bin" % n, "layout_version": "emerald"} for n in LAYOUTS]
    for l in new:
        if l["id"] not in {x.get("id") for x in have["layouts"]}:
            have["layouts"].append(l)
    t = json.dumps(have, indent=2, ensure_ascii=False) + ("\n" if s.endswith("\n") else "")
    assert len(t) >= len(s); open(path, "w").write(t)
    path = os.path.join(ROOT, "include/constants/metatile_labels.h"); s = open(path).read()
    a, b = "// gTileset_PinestampTerraces: written by dev_scripts/pinestamp_allotments/install_terraces.py\n", "// end of gTileset_PinestampTerraces\n"
    text = a + "#define METATILE_PinestampTerraces_Paddies     %#05x // each rice block four times over: bare, seedlings, young, ripe\n#define METATILE_PinestampTerraces_PaddiesEnd  %#05x\n" % paddies + b
    s = s[:s.index(a)] + text + s[s.index(b) + len(b):] if a in s else s.replace("\n#endif // GUARD_METATILE_LABELS_H", text + "\n#endif // GUARD_METATILE_LABELS_H")
    assert text in s; open(path, "w").write(s)
    up = contour()
    open(os.path.join(ROOT, "src/data/allotment_terraces.h"), "w").write(
        "// How many rows each column of the terraces stands above the middle of the map, as the hillside winds.\n// Written by dev_scripts/pinestamp_allotments/install_terraces.py, which draws it\nstatic const s8 sTerraceRise[%d] =\n{\n%s};\n"
        % (W, "".join("    " + " ".join("%d," % v for v in up[i:i + 10]) + "\n" for i in range(0, W, 10))))
    print("written")


def compare(P, maps, worlds):
    """the installed files, drawn the way the game will, against the art"""
    pair = tsio.Pair("primary/general", "secondary/" + REL)
    for n, name in enumerate(LAYOUTS):
        v = struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, "data/layouts", name, "map.bin"), "rb").read())
        got = picture({(i % W, i // W): e for i, e in enumerate(v)}, None, pair)
        assert got.tobytes() == A.terraces(n).draw().convert("RGB").tobytes(), name
        if n == 4:
            for s, stage in enumerate(STAGES):
                lo, hi = [int(l.split()[2], 16) for l in open(os.path.join(ROOT, "include/constants/metatile_labels.h")) if "PinestampTerraces_Paddies" in l]
                got = picture({(i % W, i // W): (e & 1023) + (s if lo <= e & 1023 < hi else 0) for i, e in enumerate(v)}, None, pair)
                assert got.tobytes() == worlds[stage].draw().convert("RGB").tobytes(), stage
    print("the installed maps match the art, at every stage")


if __name__ == "__main__":
    P, maps, worlds, paddies = build()
    check(P, maps, worlds, paddies)
    if "--install" in sys.argv:
        write(P, maps, paddies)
    if "--install" in sys.argv or "--render" in sys.argv:
        compare(P, maps, worlds)
