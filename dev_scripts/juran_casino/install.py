"""Packs the approved art into two tilesets and lays out the casino's rooms: gTileset_JuranCasino (the floor and the rigged machines) and
gTileset_JuranCasinoBack (the stores, the counting room and the office). What stands where is in layouts.py.

Run:   .venv/bin/python -B dev_scripts/juran_casino/install.py            checks everything and writes nothing
       ... install.py --tiles [--force]    the tilesets, their labels and src/data/juran_casino.h
       ... install.py --maps [--force]     the layouts. Close Porymap first, and rm build/emerald/data/maps.o before make
Once installed, the files in data/ are the ones to edit, so it won't write over anything that's changed since unless it's told to (--force)."""
import json
import os
import struct
import sys

from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import art_depth  # noqa: E402
import layouts as L  # noqa: E402
import scene  # noqa: E402
import tsio  # noqa: E402

ROOT = scene.ROOT
FIRST, LIMIT = 512, 496                                            # 496 to 511 of a secondary are the opening doors'
NORMAL, COVERED = 0, 1 << 12
WALK_BEHIND = {"crate", "crate_plain", "meowth", "safe"}           # the rows of these that aren't solid are drawn over people
FRONT = {"cashier"}                                                # over the people inside, down to the counter
COUNTERS = {"bar": 0, "cashier": 3}                                # the row you talk across
SETS = {"JuranCasino": ["floor", "floor_open", "rigged"], "JuranCasinoBack": ["stores", "counting", "office"]}
ROOMS = {                                                          # name: the plan, its layout, and other pictures of it whose blocks are wanted
    "floor": (L.floor(), "JuranCasino", ()),
    "floor_open": (L.floor(True), "JuranCasino_Open", ()),
    "rigged": (L.rigged(win=()), "JuranCasino_Machines", (L.rigged(win=range(16)),)),
    "stores": (L.stores(), "JuranCasino_Stores", ()),
    "counting": (L.counting(), "JuranCasino_CountingRoom", ()),
    "office": (L.office(), "JuranCasino_Office", ()),
}
# door cells by room: (cells, how they start, the label their open blocks get)
LOCKED = {"rigged": ([(13, 1), (14, 1)], "MachinesDoor"), "stores": ([(21, 1), (22, 1)], "StoresDoor"), "counting": ([(8, 2)], "VaultDoor")}
SHUT = {"floor": [(13, 17), (14, 17)]}                             # no way through at all, in that layout
BASE_PALS = {i: list(scene.BASE.pal(i)) for i in range(16)}


def behaviour(name):
    out = [l.split(",")[0].split("=")[0].strip() for l in open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")) if l.startswith("    MB_")]
    return out.index(name)


MB = {k: behaviour(v) for k, v in dict(exit="MB_SOUTH_ARROW_WARP", door="MB_NON_ANIMATED_DOOR", counter="MB_COUNTER").items()}
MB["plain"] = 0


class Set:
    def __init__(self):
        self.pals = dict(BASE_PALS)
        self.pals[6] = list(scene.NIGHT)
        for i, c in art_depth.PALETTES.items():
            self.pals[i] = ([(0, 0, 0)] + list(c.values()) + [(0, 0, 0)] * 16)[:16]
        self.tiles = {tuple((0,) * 8 for _ in range(8)): 0}
        self.blocks = {}                                           # (entries, attribute) -> id

    def entry(self, px, pal=None):
        """one 8x8 of colours (None = see-through) -> its tile, flips and palette"""
        cols = {c for r in px for c in r if c}
        if not cols:
            return 0
        for p in ([pal] if pal else [6, 12, 11, 10, 8, 7, 9, 0, 1, 2, 3, 4, 5]):
            have = self.pals[p]
            if cols <= set(have[1:]):
                break
        else:
            raise SystemExit("no palette holds %s" % cols)
        t = tuple(tuple(have.index(c, 1) if c else 0 for c in r) for r in px)
        for f in range(4):
            q = tuple(r[::-1] for r in t) if f & 1 else t
            q = q[::-1] if f & 2 else q
            if q in self.tiles:
                return FIRST + self.tiles[q] | f << 10 | p << 12
        self.tiles[t] = len(self.tiles)
        return FIRST + self.tiles[t] | p << 12

    def old(self, e):
        """one of Mauville's own tiles, in the colours it has after hours"""
        if e & 0x3FF == 0 or e & 0x3FF < FIRST:
            return e
        p = scene.NIGHT if e >> 12 == 6 else BASE_PALS[e >> 12]
        t = scene.BASE.tile(e & 0x3FF)
        return self.entry([[p[t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]] if t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x] else None for x in range(8)] for y in range(8)], e >> 12)

    def block(self, entries, attr):
        return self.blocks.setdefault((entries, attr), FIRST + len(self.blocks))


def cells(st, plan, room):
    """grid of (entries, attribute) for a plan"""
    r = plan.room(False)
    r.done(1)
    g = r.ground.load()
    solid = plan.solid()
    over = {}                                                      # 8x8 -> [(piece's name, its row, palette, colours)], back to front
    pieces = sorted((i for i in zip([p for p in plan.pieces], [q for q in r.later if q[0] == "art"])), key=lambda i: i[1][3] * 16 + i[1][1].h + getattr(i[1][1], "z", 0))
    for (name, x, y, _), (_, a, _, _) in pieces:
        for ty in range(a.h // 8):
            for tx in range(a.w // 8):
                t = tuple(tuple(a.px[ty * 8 + j][tx * 8 + i] for i in range(8)) for j in range(8))
                if any(any(q) for q in t):
                    over.setdefault((x * 2 + tx, y * 2 + ty), []).append((name, ty // 2, a.pal, t))
    out, theirs = {}, {(x + i, y + j): n for rows, x, y in plan.vanilla for j, r_ in enumerate(rows) for i, n in enumerate(r_) if n}
    for y in range(plan.h):
        for x in range(plan.w):
            if (x, y) in theirs:                                   # the Game Corner's own blocks keep their two layers
                assert not any(over.get((x * 2 + i, y * 2 + j)) for i in (0, 1) for j in (0, 1)), (plan.name, x, y)
                out[x, y] = (tuple(st.old(e) for e in scene.BASE.meta(theirs[x, y])), MB["plain"] | COVERED)
                continue
            here = [over.get((x * 2 + i, y * 2 + j), []) for j in (0, 1) for i in (0, 1)]
            names = {(q[0], q[1]) for h in here for q in h}
            in_front = any(n in FRONT and row < COUNTERS[n] for n, row in names) or ((x, y) not in solid and y > 1 and any(n in WALK_BEHIND for n, _ in names))
            low, high = [], []
            for k, h in enumerate(here):
                i, j = k % 2, k // 2
                floor = tuple(tuple(g[x * 16 + i * 8 + a, y * 16 + j * 8 + b] for a in range(8)) for b in range(8))
                bottom, pal, h = floor, None, list(h)
                if in_front:
                    back = [q for q in h if q[0] not in FRONT and q[0] not in WALK_BEHIND]
                    h = [q for q in h if q not in back]
                    for q in back:
                        assert all(all(r_) for r_ in q[3]), (plan.name, x, y, q[0])
                        bottom, pal = q[3], q[2]
                else:
                    full = [n for n, q in enumerate(h) if all(all(r_) for r_ in q[3])]
                    if full:
                        bottom, pal, h = h[full[-1]][3], h[full[-1]][2], h[full[-1] + 1:]
                while len(h) > 1 and all(all(r_) for r_ in h[-1][3]):
                    h = h[-1:]
                if len(h) > 1 and h[0][2] == h[1][2]:              # two of one palette can share a layer
                    h = [(h[0][0], 0, h[0][2], tuple(tuple(q or p for p, q in zip(a, b)) for a, b in zip(h[0][3], h[1][3])))] + h[2:]
                assert len(h) < 2, (plan.name, x, y, [q[0] for q in h])
                low.append(st.entry(bottom, pal)), high.append(st.entry(h[0][3], h[0][2]) if h else 0)
            kind = "plain"
            if any(n in COUNTERS and row == COUNTERS[n] for n, row in names):
                kind = "counter"
            for doors, _ in plan.doors:
                if (x, y) in doors:
                    kind = "exit" if y == plan.h - 1 else "door"
            if in_front:
                high = [h or 0 for h in high]
            out[x, y] = (tuple(low + high), MB[kind] | (NORMAL if in_front else COVERED))
    return out


def build():
    sets, maps, labels, machines, art = {}, {}, {}, [], {}
    for ts, rooms in SETS.items():
        st = sets[ts] = Set()
        for n in rooms:
            plan, layout, extra = ROOMS[n]
            grid, solid, rows = cells(st, plan, n), plan.solid(), []
            for y in range(plan.h):
                row = []
                for x in range(plan.w):
                    e, attr = grid[x, y]
                    wall = (x, y) in solid
                    if (x, y) in SHUT.get(n, []) or (n in LOCKED and (x, y) in LOCKED[n][0]):
                        shut, wall = st.block(e, attr & ~0x1FF), True
                        if n in LOCKED:
                            i = LOCKED[n][0].index((x, y))
                            labels.setdefault(ts, {})[LOCKED[n][1] + ("_Left", "_Right")[i] if len(LOCKED[n][0]) > 1 else LOCKED[n][1]] = st.block(e, attr)
                        row.append(shut | 1 << 10)
                        continue
                    row.append(st.block(e, attr) | (1 << 10 if wall else 3 << 12))
                rows.append(row)
            maps[layout] = (ts, rows)
            art[layout] = plan.room(False).done(1)
            for other in extra:                                    # every machine, paying out
                won = cells(st, other, n)
                for x, y in L.MACHINES:
                    machines.append((x, y, [rows[y + k][x] & 1023 for k in (0, 1)], [st.block(*won[x, y + k]) for k in (0, 1)]))
        assert len(st.tiles) <= LIMIT, (ts, len(st.tiles))
        assert len(st.blocks) <= 512
        print(f"{ts}: {len(st.tiles)} tiles of {LIMIT}, {len(st.blocks)} blocks")
    return sets, maps, labels, machines, art


def png(st):
    n = len(st.tiles)
    im = Image.new("P", (128, (n + 15) // 16 * 8))
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    for t, i in st.tiles.items():
        for y in range(8):
            for x in range(8):
                im.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), t[y][x])
    return im


def check(sets, maps, art):
    """what was packed must draw the rooms as they were drawn"""
    for layout, (ts, rows) in maps.items():
        st = sets[ts]
        tiles, blocks = {i: t for t, i in st.tiles.items()}, {i: b for b, i in st.blocks.items()}
        im = Image.new("RGB", (len(rows[0]) * 16, len(rows) * 16))
        for y, r in enumerate(rows):
            for x, v in enumerate(r):
                for k, e in enumerate(blocks[v & 1023][0]):
                    t, p = scene.BASE.tile(e & 1023) if e & 1023 < FIRST else tiles[(e & 1023) - FIRST], st.pals[e >> 12]
                    for j in range(8):
                        for i in range(8):
                            c = t[7 - j if e >> 11 & 1 else j][7 - i if e >> 10 & 1 else i]
                            if c:
                                im.putpixel((x * 16 + k % 2 * 8 + i, y * 16 + k % 4 // 2 * 8 + j), p[c])
        same = im.tobytes() == art[layout].convert("RGB").tobytes()
        print(" ", layout, f"{len(rows[0])} x {len(rows)}", "draws back the same" if same else "IS DIFFERENT")
        if not same:
            im.save(f"/tmp/{layout}.png")


def once(path, marker, where, text, after=False):
    s = open(path).read()
    if marker in s:
        return
    assert s.count(where) == 1, (path, where, s.count(where))
    open(path, "w").write(s.replace(where, where + text if after else text + where))


def write(files):
    for p, b in files.items():
        p = os.path.join(ROOT, p)
        if os.path.exists(p) and open(p, "rb").read() != b and "--force" not in sys.argv:
            sys.exit("%s isn't what this would write. If it's been edited since, leave it alone" % p)
    for p, b in files.items():
        p = os.path.join(ROOT, p)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, "wb").write(b)


FOLDER = {"JuranCasino": "juran_casino", "JuranCasinoBack": "juran_casino_back"}
WHAT = {"JuranCasino": "The casino in Juran City: the floor, and the rigged machines", "JuranCasinoBack": "Behind them: the stores, the counting room and the office"}


def install_tiles(sets, labels, machines):
    src = os.path.join(ROOT, "src/data/tilesets")
    for ts, st in sets.items():
        d = "data/tilesets/secondary/" + FOLDER[ts]
        blocks = sorted((i, b) for b, i in st.blocks.items())
        files = {d + "/metatiles.bin": b"".join(struct.pack("<8H", *b[0]) for _, b in blocks),
                 d + "/metatile_attributes.bin": struct.pack("<%dH" % len(blocks), *[b[1] for _, b in blocks])}
        for i in range(16):
            files[d + "/palettes/%02d.pal" % i] = ("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in st.pals[i])).encode()
        write(files)
        png(st).save(os.path.join(ROOT, d, "tiles.png"))
        once(os.path.join(src, "graphics.h"), f"gTilesetTiles_{ts}[]", "const u32 gTilesetTiles_MauvilleGameCorner[]",
             f'const u32 gTilesetTiles_{ts}[] = INCGFX_U32("{d}/tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_{ts}[][16] =\n{{\n'
             + "".join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (d, i) for i in range(16)) + "};\n\n")
        once(os.path.join(src, "metatiles.h"), f"gMetatiles_{ts}[]", "const u16 gMetatiles_MauvilleGameCorner[]",
             f'const u16 gMetatiles_{ts}[] = INCBIN_U16("{d}/metatiles.bin");\nconst u16 gMetatileAttributes_{ts}[] = INCBIN_U16("{d}/metatile_attributes.bin");\n\n')
        once(os.path.join(src, "headers.h"), f"gTileset_{ts} =", "const struct Tileset gTileset_MauvilleGameCorner =",
             f"// {WHAT[ts]}\nconst struct Tileset gTileset_{ts} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_{ts},\n"
             f"    .palettes = gTilesetPalettes_{ts},\n    .metatiles = gMetatiles_{ts},\n    .metatileAttributes = gMetatileAttributes_{ts},\n    .callback = NULL,\n}};\n\n")
        once(os.path.join(ROOT, "include/tilesets.h"), f"gTileset_{ts};", "extern const struct Tileset gTileset_PinestampAllotments;\n", f"extern const struct Tileset gTileset_{ts};\n", after=True)
    p = os.path.join(ROOT, "include/constants/metatile_labels.h")
    lines = [l for l in open(p).read().split("\n") if "METATILE_JuranCasino" not in l and not l.startswith("// gTileset_JuranCasino")]
    i = lines.index("// end of gTileset_Pinestamp*") + 1
    lines[i:i] = [q for ts, d in labels.items() for q in [f"// gTileset_{ts}"] + ["#define METATILE_%s_%-20s 0x%x" % (ts, n, v) for n, v in d.items()]]
    open(p, "w").write("\n".join(lines))

    rows = ["    {%2d, %d, {0x%03x, 0x%03x}, {0x%03x, 0x%03x}}," % (x, y, *a, *b) for x, y, a, b in machines]
    caged = ", ".join(n for _, _, n in L.CAGED)
    write({"src/data/juran_casino.h": ("""// Written by dev_scripts/juran_casino/install.py from its layouts

// The rigged machines, in MAP_JURAN_CASINO_MACHINES: where each one's top half is, and its two blocks with and without a win showing
static const struct
{
    u8 x, y;
    u16 idle[2];
    u16 win[2];
} sCasinoMachines[CASINO_MACHINE_COUNT] =
{
%s
};
""" % "\n".join(rows)).encode()})
    return caged


def install_maps(maps):
    files = {}
    for layout, (_, rows) in maps.items():
        files[f"data/layouts/{layout}/map.bin"] = b"".join(struct.pack("<%dH" % len(r), *r) for r in rows)
        files[f"data/layouts/{layout}/border.bin"] = struct.pack("<4H", 1, 1, 1, 1)
    write(files)
    p = os.path.join(ROOT, "data/layouts/layouts.json")
    s = open(p).read()
    for layout, (ts, rows) in maps.items():
        u = "LAYOUT_" + "".join("_" + c if c.isupper() and i and layout[i - 1] != "_" else c for i, c in enumerate(layout)).upper()
        if f'"{u}"' in s:
            continue
        new = json.dumps(dict(id=u, name=layout + "_Layout", width=len(rows[0]), height=len(rows), primary_tileset="gTileset_Building", secondary_tileset="gTileset_" + ts,
                              border_filepath=f"data/layouts/{layout}/border.bin", blockdata_filepath=f"data/layouts/{layout}/map.bin", layout_version="emerald"), indent=2)
        k = s.rindex("}", 0, s.rindex("]")) + 1                     # at the end, so nothing else is renumbered
        s = s[:k] + ",\n    " + new.replace("\n", "\n    ") + s[k:]
    json.loads(s)
    open(p, "w").write(s)


if __name__ == "__main__":
    sets, maps, labels, machines, art = build()
    check(sets, maps, art)
    print(labels)
    if "--tiles" in sys.argv:
        install_tiles(sets, labels, machines)
    if "--maps" in sys.argv:
        install_maps(maps)
