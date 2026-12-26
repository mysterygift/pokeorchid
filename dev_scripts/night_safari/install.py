"""Builds the redrawn Night Safari into the game: gTileset_NightSafari and the five trails' layouts.

    .venv/bin/python -B dev_scripts/night_safari/install.py            # check only: counts, and a render back
    .venv/bin/python -B dev_scripts/night_safari/install.py --write    # writes the tileset, map.bins and layouts.json

The maps come from maps.py, the new pieces from art_v2.chosen() (the owner's picks). Every cell is a stack of metatiles
(General's, Tosa Port's, the Battle Garden's, Tosa Reserve's) and new pieces; a cell that is just one of General's own
blocks keeps its number, and every other stack becomes one block of the new secondary tileset. Each 8x8 corner of a block has
two layers in the game, so layers that share a palette are painted together and, where three palettes meet, the top ones are
moved onto the nearest colours of one palette. Water's animated tiles are always kept as they are.

Smugglers' Grove keeps its own map and Tosa Port's tileset. Its crates within sight of the Rainforest (Tosa Port's blocks
0x32E, 0x32F, 0x336, 0x337) are carried into the new tileset at their own numbers, so the Rainforest draws them right.
"""
import json
import os
import struct
import sys
from collections import Counter

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art  # noqa: E402
import art_v2  # noqa: E402
import maps  # noqa: E402
import ns  # noqa: E402

ROOT = ns.ROOT
OUT = os.path.join(ROOT, "data", "tilesets", "secondary", "night_safari")
LAYOUTS = {"Plaza": "LAYOUT_NIGHT_SAFARI_PLAZA", "Riverbank": "LAYOUT_NIGHT_SAFARI_RIVERBANK_TRAIL",
           "Rainforest": "LAYOUT_NIGHT_SAFARI_RAINFOREST_TRAIL", "Grassland": "LAYOUT_NIGHT_SAFARI_GRASSLAND_TRAIL",
           "Ridge": "LAYOUT_NIGHT_SAFARI_RIDGE_TRAIL"}
KEEP = (0x32E, 0x32F, 0x336, 0x337, 0x2DC, 0x251)   # the Grove's crates, and the Gate's and Rest House's doors
ANIMATED = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}
NORMAL, COVERED = 0, 1
MB_BEAM_ACROSS, MB_BEAM_ACROSS_WINDY = 0xD7, 0xD8
BEAM_DECK_ELEVATION = 4      # include/beams.h
OVER = {"lamp_head", "feeder_top", "feeder_top_full", "bridge_ew_below"}      # new pieces drawn over people
OVER_BORROWED = {("tr", 0x355), ("tr", 0x356)}                                 # the trail map's top row
BLANK = ((0,) * 8,) * 8
FLOWER = {1: 1, 3: 8, 6: 9, 7: 14, 8: 10, 10: 15, 12: 15}
CRATE = {4: 14, 5: 15, 7: 5, 8: 6, 9: 4, 14: 9, 15: 14}
GROVE_CRATES = (0x32E, 0x32F, 0x336, 0x337)
CRATE6 = {4: 1, 5: 2, 7: 3, 8: 8, 9: 9, 14: 10, 15: 15}   # Tosa Port palette 7's crate colours -> palette 6's unused indexes

# palette slots of the new tileset: General's own 0-5, then
SLOTS = {("g", 6): 6, ("g", 11): 11, ("bg", 8): 8, ("tr", 9): 9, ("tr", 10): 10}
NEW_SLOT = {id(art.P11): 12, id(art.P12): 7}


def flips(t):
    h = tuple(r[::-1] for r in t)
    return (t, 0), (h, 0x400), (t[::-1], 0x800), (h[::-1], 0xC00)


def opaque(t):
    return all(all(r) for r in t)


def empty(t):
    return not any(any(r) for r in t)


class Layer:
    """one 8x8 layer of a corner: indexes in a palette slot; `entry` set when the game's own entry can be kept as it is"""

    def __init__(self, idx, slot, rgb, entry=None, anim=False):
        self.idx, self.slot, self.rgb, self.entry, self.anim = idx, slot, rgb, entry, anim


class Packer:
    def __init__(self):
        self.tp = ns.pair("g")
        self.pals = [list(p) for p in (self.tp.pal(n) for n in range(16))]
        self.pals[7] = list(art.P12)
        self.pals[8] = [ns.BG_WATER.get(tuple(c), tuple(c)) for c in ns.pair("bg").pal(8)]
        self.pals[9] = list(ns.pair("tr").pal(9))
        self.pals[10] = list(ns.pair("tr").pal(10))
        self.pals[12] = list(art.P11)
        self.pals = [[tuple(c) for c in p] for p in self.pals]
        self.tiles = {512: BLANK}
        self.index = {BLANK: 512}
        self.meta, self.attr, self.ids = {}, {}, {}
        self.bent = Counter()
        self.where = None

    # ---- layers out of a stack
    def layers(self, ref, q):
        src, mid = ref
        if src == "n":
            canvas, cx, cy = art.TILES[mid]
            X, Y = cx * 16 + q % 2 * 8, cy * 16 + q // 2 * 8
            idx = tuple(tuple(canvas.px[Y + j][X + i] for i in range(8)) for j in range(8))
            slot = NEW_SLOT[id(canvas.pal)]
            rgb = tuple(tuple(canvas.pal[c] if c else 0 for c in r) for r in idx)
            return [] if empty(idx) else [Layer(idx, slot, rgb)]
        p = ns.pair(src)
        es = list(p.meta(mid))
        if src == "bg" and [e & 0x3FF for e in es[:4]] == [454, 455, 455, 454]:
            es[:4] = ns.pair("g").meta(0x0A1)[:4]   # willows stand in the pond's own water, not the Garden's sea
        out = []
        for L in (0, 1):
            e = es[L * 4 + q]
            t, pal = e & 0x3FF, e >> 12
            raw = p.tile(t)
            idx = tuple(tuple(raw[7 - j if e & 0x800 else j][7 - i if e & 0x400 else i] for i in range(8)) for j in range(8))
            if empty(idx):
                continue
            cols = p.pal(pal)
            if src == "bg" and pal == 8:
                cols = [ns.BG_WATER.get(tuple(c), tuple(c)) for c in cols]
            rgb = tuple(tuple(tuple(cols[c]) if c else 0 for c in r) for r in idx)
            slot = pal if pal < 6 else SLOTS.get((src, pal))
            if src == "bg" and pal == 7:                   # the Garden's orchid beds onto the feeder palette's purple and white
                idx = tuple(tuple(FLOWER[c] if c else 0 for c in r) for r in idx)
                slot, rgb = 7, tuple(tuple(art.P12[c] if c else 0 for c in r) for r in idx)
            elif src == "g" and pal == 7 and t >= 512:       # the Grove's crates: Tosa Port's crate palette onto Tosa Reserve's wood
                idx = tuple(tuple(CRATE[c] if c else 0 for c in r) for r in idx)
                slot, rgb = 9, tuple(tuple(tuple(ns.pair("tr").pal(9)[c]) if c else 0 for c in r) for r in idx)
            keep = e if (t < 512 and slot is not None) else None
            if keep is not None and slot != pal:
                keep = (e & 0x0FFF) | slot << 12
            out.append(Layer(idx, slot, rgb, keep, t in ANIMATED))
        return out

    @staticmethod
    def dist(c, k):
        return (c[0] - k[0]) ** 2 * 3 + (c[1] - k[1]) ** 2 * 6 + (c[2] - k[2]) ** 2

    def best(self, rgb, slots):
        """(error, slot, indexes): the slot whose colours come nearest rgb; error 0 when it holds them exactly"""
        cols = {c for r in rgb for c in r if c}
        out = None
        for s in slots:
            pal = self.pals[s]
            near = {c: min(range(1, 16), key=lambda k: self.dist(c, pal[k])) for c in cols}
            err = sum(self.dist(c, pal[near[c]]) for c in cols)
            if out is None or err < out[0]:
                out = (err, s, tuple(tuple(near[c] if c else 0 for c in r) for r in rgb))
            if err == 0:
                break
        return out

    def fit(self, rgb, slots=range(6, 13)):
        err, s, idx = self.best(rgb, list(slots) + [k for k in range(13) if k not in slots])
        if err:
            self.bent[self.where] += 1
            self.worst = max(getattr(self, "worst", (0, None)), (max(
                min(self.dist(c, k) for k in self.pals[s][1:]) for r in rgb for c in r if c), self.where))
        return s, idx

    def resolve(self, ly):
        if ly.slot is None:
            ly.slot, ly.idx = self.fit(ly.rgb)
            ly.entry = None
        return ly

    @staticmethod
    def over(a, b):
        return tuple(tuple(b[j][k] or a[j][k] for k in range(8)) for j in range(8))

    def corner(self, stack, q):
        ls = [self.resolve(ly) for ref in stack for ly in self.layers(ref, q)]
        for i in range(len(ls) - 1, 0, -1):           # nothing under a solid layer shows
            if opaque(ls[i].idx):
                ls = ls[i:]
                break
        if not ls:
            return [Layer(BLANK, 0, BLANK)]
        while len(ls) > 2:
            # paint two neighbours together: the pair, and the palette, that lose the least colour; never an animated one
            best = None
            for i in range(len(ls) - 1):
                a, b = ls[i], ls[i + 1]
                if a.anim or b.anim:
                    continue
                rgb = self.over(a.rgb, b.rgb)
                if a.slot == b.slot:
                    cand = (0, i, Layer(self.over(a.idx, b.idx), a.slot, rgb))
                else:
                    err, s, idx = self.best(rgb, sorted({a.slot, b.slot}) + list(range(13)))
                    cand = (err, i, Layer(idx, s, rgb))
                if best is None or cand[0] < best[0]:
                    best = cand
            err, i, ly = best
            if err:
                self.bent[self.where] += 1
                self.worst = max(getattr(self, "worst", (0, None)), (err, self.where))
            ls[i:i + 2] = [ly]
        return ls

    def entry(self, ly):
        if ly.entry is not None:
            return ly.entry
        for v, f in flips(ly.idx):
            if v in self.index:
                return self.index[v] | f | ly.slot << 12
        n = next(i for i in range(513, 1008) if i not in self.tiles)
        self.tiles[n] = ly.idx
        self.index[ly.idx] = n
        return n | ly.slot << 12

    def block(self, stack, attr, at=None):
        es = [[], []]
        for q in range(4):
            ls = self.corner(stack, q)
            es[0].append(self.entry(ls[0]))
            es[1].append(self.entry(ls[1]) if len(ls) > 1 else 0)
        key = (tuple(es[0] + es[1]), attr)
        if at is not None:
            self.meta[at], self.attr[at] = key
            return at
        if key not in self.ids:
            i = next(i for i in range(513, 1024) if i not in self.meta and i not in KEEP)
            self.ids[key] = i
            self.meta[i], self.attr[i] = key
        return self.ids[key]

    # ---- a whole map
    def behaviour(self, stack, note):
        if note == "beam":
            return MB_BEAM_ACROSS
        if note == "beam_windy":
            return MB_BEAM_ACROSS_WINDY
        for src, mid in reversed(stack):
            if src != "n":
                b = ns.pair(src).attr(mid) & 0xFF
                if b:
                    return b
        return 0

    def layer_type(self, stack):
        if any(r[0] == "n" and r[1] in OVER for r in stack) or any(r in OVER_BORROWED for r in stack):
            return NORMAL
        for src, mid in stack:
            if src != "n" and ns.pair(src).attr(mid) >> 12 == NORMAL and src == "g" and mid < 512:
                return NORMAL
        return COVERED

    @staticmethod
    def crossings(b, cells):
        """bridge cells with walkable path on both sides, across the bridge: people on the path go underneath"""
        def walk(x, y):
            return 0 <= y < len(cells) and 0 <= x < len(cells[0]) and cells[y][x][1] == ns.WALK \
                and not str(b.notes.get((x, y), "")).startswith("beam")
        out = set()
        for d, a0, a1, fixed, windy in getattr(b, "beams", []):
            for t in range(a0, a1 + 1):
                x, y = (t, fixed) if d == "ew" else (fixed, t)
                side = [(x, y - 1), (x, y + 1)] if d == "ew" else [(x - 1, y), (x + 1, y)]
                if all(walk(*c) for c in side):
                    assert t not in (a0, a1), (b.name, "a crossing next to a landing", x, y)
                    out.add((x, y))
        return out

    def compile(self, b):
        rows = []
        cells = b.cells()
        crossing = self.crossings(b, cells)
        b.crossings = crossing
        for y, row in enumerate(cells):
            out = []
            for x, (stack, kind) in enumerate(row):
                self.where = (b.name, x, y)
                stack = [r for r in stack if r != "+"]
                coll, elev = {ns.WALK: (0, 3), ns.BLOCK: (1, 3), ns.WATER: (0, 1)}.get(kind, (0, 3))
                note = b.notes.get((x, y))
                # bridges: off the landings (0) up on to the deck (4); over a path, 15, so the path's walkers pass under
                if note == "landing":
                    elev = 0
                elif note in ("beam", "beam_windy"):
                    elev = 15 if (x, y) in crossing else BEAM_DECK_ELEVATION
                if len(stack) == 1 and stack[0][0] == "g" and (stack[0][1] < 512 or stack[0][1] in KEEP):
                    mid = stack[0][1]
                else:
                    layer = NORMAL if (x, y) in crossing else self.layer_type(stack)
                    attr = self.behaviour(stack, note) | layer << 12
                    mid = self.block(stack, attr)
                out.append(mid | coll << 10 | elev << 12)
            rows.append(out)
        return rows

    def keep_grove(self):
        for mid in KEEP:
            self.where = ("kept", mid, 0)
            if mid in GROVE_CRATES:
                self.copy_crate(mid)
            else:
                self.block([("g", mid)], self.tp.attr(mid), at=mid)

    def copy_crate(self, mid):
        """Tosa Port's block as it is, in the same tile slots, so the Grove's crates draw the same seen from the trail
        and while crossing; its palette 7 (the crate's wood) goes into palette 6's spare colours"""
        out = []
        for e in self.tp.meta(mid):
            t, pal = e & 0x3FF, e >> 12
            if t >= 512:
                idx = tuple(tuple(r) for r in self.tp.tile(t))
                if pal == 7:
                    idx = tuple(tuple(CRATE6[c] if c else 0 for c in r) for r in idx)
                    pal = 6
                assert pal == 6, (hex(mid), hex(e))
                assert self.tiles.get(t, idx) == idx, ("tile slot taken", hex(mid), t)
                self.tiles[t] = idx
                self.index.setdefault(idx, t)
            out.append((e & 0x0FFF) | pal << 12)
        self.meta[mid], self.attr[mid] = tuple(out), self.tp.attr(mid)

    # ---- files
    def write(self):
        os.makedirs(os.path.join(OUT, "palettes"), exist_ok=True)
        used6 = {c for i, m in self.meta.items() if i not in GROVE_CRATES for e in m if e and e >> 12 == 6
                 for r in (self.tiles.get(e & 0x3FF) or self.tp.tile(e & 0x3FF)) for c in r}
        assert not used6 & set(CRATE6.values()), sorted(used6)
        for a, b in CRATE6.items():           # after packing, so no other tile was fitted to these colours
            self.pals[6][b] = tuple(self.tp.pal(7)[a])
        im = Image.new("P", (128, 256), 0)
        im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
        px = im.load()
        for n, t in self.tiles.items():
            n -= 512
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i]
        im.save(os.path.join(OUT, "tiles.png"), bits=4)
        ids = range(512, 1024)
        open(os.path.join(OUT, "metatiles.bin"), "wb").write(
            struct.pack("<4096H", *(e for i in ids for e in self.meta.get(i, (0,) * 8))))
        open(os.path.join(OUT, "metatile_attributes.bin"), "wb").write(
            struct.pack("<512H", *(self.attr.get(i, 0) for i in ids)))
        for n in range(16):
            open(os.path.join(OUT, "palettes", "%02d.pal" % n), "w", newline="").write(
                "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in self.pals[n]))
        src = os.path.join(ROOT, "data", "tilesets", "secondary", "tosa_port", "palettes", "11.pla")
        open(os.path.join(OUT, "palettes", "11.pla"), "w").write(open(src).read())
        open(os.path.join(OUT, "palettes", "12.pla"), "w").write("# lamp glass (dev_scripts/night_safari/install.py)\n0\n5\n6\n")


def declare():
    """the tileset's three declarations, once"""
    files = {
        "src/data/tilesets/graphics.h": (
            "gTilesetTiles_NightSafari",
            "\n// The Night Safari's trails (dev_scripts/night_safari/install.py)\n"
            "const u32 gTilesetTiles_NightSafari[] = INCGFX_U32(\"data/tilesets/secondary/night_safari/tiles.png\", \".4bpp.fastSmol\");\n\n"
            "const u16 gTilesetPalettes_NightSafari[][16] =\n{\n" +
            "".join("    INCGFX_U16(\"data/tilesets/secondary/night_safari/palettes/%02d.pal\", \".gbapal\"),\n" % n for n in range(16)) +
            "};\n"),
        "src/data/tilesets/metatiles.h": (
            "gMetatiles_NightSafari",
            "\n// The Night Safari's trails (dev_scripts/night_safari/install.py)\n"
            "const u16 gMetatiles_NightSafari[] = INCBIN_U16(\"data/tilesets/secondary/night_safari/metatiles.bin\");\n"
            "const u16 gMetatileAttributes_NightSafari[] = INCBIN_U16(\"data/tilesets/secondary/night_safari/metatile_attributes.bin\");\n"),
        "src/data/tilesets/headers.h": (
            "gTileset_NightSafari",
            "\n// The Night Safari's trails (dev_scripts/night_safari/install.py)\n"
            "const struct Tileset gTileset_NightSafari =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n"
            "    .tiles = gTilesetTiles_NightSafari,\n    .palettes = gTilesetPalettes_NightSafari,\n"
            "    .metatiles = gMetatiles_NightSafari,\n    .metatileAttributes = gMetatileAttributes_NightSafari,\n"
            "    .callback = NULL,\n};\n"),
    }
    for rel, (name, text) in files.items():
        path = os.path.join(ROOT, rel)
        s = open(path).read()
        if name not in s:
            open(path, "w").write(s.rstrip("\n") + "\n" + text)


def render_back(rows):
    """the map as the game will draw it, from the files just written"""
    from tsio import Pair
    p = Pair("primary/general", "secondary/night_safari")
    im = Image.new("RGBA", (len(rows[0]) * 16, len(rows) * 16), (255, 0, 255, 255))
    seen = {}
    for y, r in enumerate(rows):
        for x, v in enumerate(r):
            m = v & 0x3FF
            if m not in seen:
                c = Image.new("RGBA", (16, 16), (255, 0, 255, 255))
                p.render_meta(c, m, 0, 0)
                seen[m] = c
            im.paste(seen[m], (x * 16, y * 16))
    return im


TRAILS = ["Riverbank", "Rainforest", "Grassland", "Ridge"]   # feeders are numbered in this order, two a trail
MAPC = {"Riverbank": "MAP_NIGHT_SAFARI_RIVERBANK_TRAIL", "Rainforest": "MAP_NIGHT_SAFARI_RAINFOREST_TRAIL",
        "Grassland": "MAP_NIGHT_SAFARI_GRASSLAND_TRAIL", "Ridge": "MAP_NIGHT_SAFARI_RIDGE_TRAIL"}
GRASS = (2, 3)   # MB_TALL_GRASS, MB_LONG_GRASS


def behaviour_at(pk, v):
    m = v & 0x3FF
    return (ns.pair("g").attr(m) if m < 512 else pk.attr[m]) & 0xFF


RARE_CLIP = {"Riverbank": lambda x, y: y <= 12}   # the far bank: rare at the knoll's foot, the feeder's grass below


def patches(pk, b, rows):
    """each rare mark's 4-connected grass (clipped where a feeder shares it), then each feeder's grass within four steps,
    less any rare cells: as ((x0, y0, x1, y1), cells)"""
    grass = {(x, y) for y, r in enumerate(rows) for x, v in enumerate(r) if behaviour_at(pk, v) in GRASS}

    def box(cells):
        xs, ys = [p[0] for p in cells], [p[1] for p in cells]
        return (min(xs), min(ys), max(xs), max(ys)), len(cells)

    rare, rare_cells = [], set()
    for x, y, k, _ in b.marks:
        if k != "rare":
            continue
        seen, todo = {(x, y)}, [(x, y)]
        while todo:
            px, py = todo.pop()
            for n in ((px + 1, py), (px - 1, py), (px, py + 1), (px, py - 1)):
                if n in grass and n not in seen and RARE_CLIP.get(b.name, lambda *_: True)(*n):
                    seen.add(n)
                    todo.append(n)
        rare.append(box(seen))
        rare_cells |= seen
    feeders = []
    for fx, fy in b.feeders:
        cells = {(x, y) for x, y in grass if max(abs(x - fx), abs(y - fy)) <= 4} - rare_cells
        bx = box(cells)
        (x0, y0, x1, y1), _ = bx
        assert not any(x0 <= x <= x1 and y0 <= y <= y1 for x, y in rare_cells), (b.name, fx, fy, "feeder's patch runs into a rare one")
        feeders.append(bx)
    return feeders, rare


def stocked(pk, b, rows):
    """each feeder: (x, y of its post, empty tray block, stocked tray block), packing the stocked one"""
    out = []
    c = b.cells()
    for x, y in b.feeders:
        stack = [("n", "feeder_top_full") if r == ("n", "feeder_top") else r for r in c[y - 1][x][0] if r != "+"]
        empty = rows[y - 1][x] & 0x3FF
        pk.where = (b.name, x, y - 1)
        full = pk.block(stack, pk.attr[empty])
        out.append((x, y, empty, full))
    return out


def feeder_header(found):
    lines = ["// Written by dev_scripts/night_safari/install.py: don't edit by hand.", "// The berry feeders: the post's cell, the tray's",
             "// block empty and stocked, and the grass patch it draws to. Then each trail's rare patch (always stocked).", "",
             "static const struct NightSafariFeeder sNightSafariFeeders[NIGHT_SAFARI_FEEDER_COUNT] =", "{"]
    for name in TRAILS:
        for (x, y, e, f), ((x0, y0, x1, y1), n) in zip(*found[name][:2]):
            lines.append("    {%s, %2d, %2d, 0x%03X, 0x%03X, {%2d, %2d, %2d, %2d}}, // %d cells of grass" % (MAPC[name], x, y, e, f, x0, y0, x1, y1, n))
    lines += ["};", "", "static const struct NightSafariPatch sNightSafariRarePatches[] =", "{"]
    for name in TRAILS:
        for (x0, y0, x1, y1), n in found[name][2]:
            lines.append("    {%s, {%2d, %2d, %2d, %2d}}, // %d cells of grass" % (MAPC[name], x0, y0, x1, y1, n))
    lines += ["};", ""]
    return "\n".join(lines)


def main():
    write = "--write" in sys.argv
    art_v2.chosen()
    pk = Packer()
    pk.keep_grove()
    boards, rows = {}, {}
    for name in LAYOUTS:
        b = maps.MAPS[name]()
        b.name = name
        boards[name] = b
        rows[name] = pk.compile(b)
    found = {}
    for name in TRAILS:
        fp, rare = patches(pk, boards[name], rows[name])
        found[name] = (stocked(pk, boards[name], rows[name]), fp, rare)
        boxes = [r[0] for r in fp] + [r[0] for r in rare]
        for i, a in enumerate(boxes):
            for bb in boxes[i + 1:]:
                assert a[2] < bb[0] or bb[2] < a[0] or a[3] < bb[1] or bb[3] < a[1], (name, "patches overlap", a, bb)
    header = feeder_header(found)
    print(header)
    print("tiles %d of 496, blocks %d of 511" % (len(pk.tiles) - 1, len(pk.meta)))
    print("corners moved onto another palette's colours: %d" % sum(pk.bent.values()),
          dict(Counter(w[0] for w in pk.bent)), "worst:", getattr(pk, "worst", None))
    if not write:
        return
    pk.write()
    declare()
    open(os.path.join(ROOT, "src", "data", "night_safari_feeders.h"), "w").write(header)
    lay_path = os.path.join(ROOT, "data", "layouts", "layouts.json")
    lj = json.load(open(lay_path))
    for name, lid in LAYOUTS.items():
        b = boards[name]
        lay = next(l for l in lj["layouts"] if l.get("id") == lid)
        lay["width"], lay["height"], lay["secondary_tileset"] = b.w, b.h, "gTileset_NightSafari"
        open(os.path.join(ROOT, lay["blockdata_filepath"]), "wb").write(
            struct.pack("<%dH" % (b.w * b.h), *(v for r in rows[name] for v in r)))
    open(lay_path, "w").write(json.dumps(lj, indent=2, ensure_ascii=False) + "\n")
    os.makedirs(os.path.join(HERE, "installed"), exist_ok=True)
    for name in LAYOUTS:
        back = render_back(rows[name])
        back.save(os.path.join(HERE, "installed", "%s.png" % name))
        drawn = ns.render(boards[name].cells())
        a, c = back.load(), drawn.convert("RGBA").load()
        diff = sum(1 for y in range(back.height) for x in range(back.width) if a[x, y][:3] != c[x, y][:3])
        print("%-10s %dx%d  pixels unlike the mockup: %d" % (name, boards[name].w, boards[name].h, diff))


if __name__ == "__main__":
    main()
