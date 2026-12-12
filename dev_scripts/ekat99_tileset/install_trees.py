"""Install ekat99's 2-wide tree (sheet metatiles 0x16/0x17, 0x1E/0x1F, 0x26/0x27) into gTileset_General.

The tree is 2x3 in ekat99's sheet: canopy top (Ct), canopy (Cm), trunk (Tr). General's maps lay trees out
as 2x2 (canopy 0x1D4/0x1D5 over trunk 0x1E4/0x1E5 or 0x1DC/0x1DD), with a "tip" cell above each canopy.
So, by role:
  canopy     0x1D4/0x1D5, 0x1D6/0x1D7                          -> Cm (bottom layer, over grass)
  trunk      0x1DC/0x1DD, 0x1DE/0x1DF, 0x1E6/0x1E7            -> Tr (nothing below)
  stacked    0x1E4/0x1E5, 0x1EC/0x1ED                          -> Tr + Ct of the tree below (top layer)
  staggered  0x1F3/0x1F2 -> Tr + the OTHER half of Ct (the tree below is one cell to the side)
  tip        0x1CE/0x1CF (grass), 0x1C6/0x1C7 (tall grass),
             0x1E8/0x1E9, 0x1EE/0x1EF (other ground)           -> ground + Ct (top layer)
The right half of every piece is the left half h-flipped (ekat99's tree is symmetric), so the tree needs
11 tiles. General has no free tiles, so they go into tiles that only the old tree metatiles, or metatiles no
map / label / secondary uses, point at (see FREE). Colours map onto palette 2 (all already there).

Run with --maps as well to fix the layouts so each trunk / tip cell matches what is below it.
Usage: .venv/bin/python dev_scripts/ekat99_tileset/install_trees.py [--maps] [--dry-run]
"""
import glob, json, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
TS = os.path.join(ROOT, "data/tilesets/primary/general")
SRC = os.path.join(HERE, "src/ekat99_exterior_1x.png")

PAL = 2
GRASS = 13
# tiles freed: only the old tree metatiles use 8, 11, 43, 59, 384, 385, 400, 401; 203 / 408 / 502 are
# used only by metatiles 0x24, 0x2D, 0x44, 0x8F, 0x98, which no map, label or General-paired secondary uses.
FREE = [8, 11, 43, 59, 384, 385, 400, 401, 203, 408, 502]
UNUSED_META = {0x24: 203, 0x2D: 203, 0x44: 203, 0x8F: 408, 0x98: 502}

CANOPY = {0x1D4: 0, 0x1D6: 0, 0x1D5: 1, 0x1D7: 1}
TRUNK = {0x1DC: 0, 0x1DE: 0, 0x1E6: 0, 0x1DD: 1, 0x1DF: 1, 0x1E7: 1}
STACKED = {0x1E4: 0, 0x1EC: 0, 0x1E5: 1, 0x1ED: 1}
# by trunk half; the canopy top is the other half. 0x1D3 / 0x1E3 are the same pieces, added by hand in Porymap
STAGGERED = {0x1F3: 0, 0x1F2: 1, 0x1D3: 0, 0x1E3: 1}
TIP = {0x1CE: 0, 0x1C6: 0, 0x1E8: 0, 0x1EE: 0, 0x1CF: 1, 0x1C7: 1, 0x1E9: 1, 0x1EF: 1}
GEN = ("gTileset_General", "gTileset_General_Holon", "gTileset_General_Snow")
# new "ground + canopy top" pieces, in blank, unlabelled, unplaced metatile slots (no new tiles):
# ground -> (left, right)
EXTRA_TIPS = {0x129: (0x1EA, 0x1EB), 0x128: (0x1F4, 0x1F5), 0x07C: (0x1F8, 0x1F9),
              0x0A9: (0x1FA, 0x1FB), 0x002: (0x0F0, 0x0F1)}
for _g, (_l, _r) in EXTRA_TIPS.items():
    TIP[_l] = 0; TIP[_r] = 1


def load_pal(path):
    v = open(path).read().split()
    n = int(v[2]); v = list(map(int, v[3:3 + n * 3]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(n)]


def piece(src, n, pal, fill):
    """16x16 index grid of sheet metatile n; transparent -> fill."""
    px = src.load(); ox, oy = (n % 8) * 16, (n // 8) * 16
    out = []
    for y in range(16):
        row = []
        for x in range(16):
            p = px[ox + x, oy + y]
            row.append(fill if p[3] == 0 else
                       min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(pal[i], p[:3]))))
        out.append(row)
    return out


def quads(g):
    return [[row[qx:qx + 8] for row in g[qy:qy + 8]] for qy in (0, 8) for qx in (0, 8)]


def hflip(t):
    return [r[::-1] for r in t]


def build_tiles(pal):
    src = Image.open(SRC).convert("RGBA")
    parts = {"Ct": piece(src, 0x16, pal, 0), "Cm": piece(src, 0x1E, pal, GRASS), "Tr": piece(src, 0x26, pal, GRASS)}
    # sanity: ekat99's right halves are mirrors of the left
    for name, n in (("Ct", 0x17), ("Cm", 0x1F), ("Tr", 0x27)):
        r = piece(src, n, pal, 0 if name == "Ct" else GRASS)
        assert all(r[y] == parts[name][y][::-1] for y in range(16)), name
    tiles, slot, entries = [], {}, {}
    for name, g in parts.items():
        ents = []
        for q in quads(g):
            if not any(any(r) for r in q):
                ents.append(0)  # blank (top layer only)
                continue
            key = tuple(map(tuple, q))
            if key not in slot:
                slot[key] = FREE[len(tiles)]
                tiles.append(q)
            ents.append(slot[key] | PAL << 12)
        entries[name] = ents  # left cell: TL TR BL BR
    assert len(tiles) <= len(FREE), len(tiles)
    return tiles, entries


def right(ents):
    """h-flipped right cell from left-cell entries TL TR BL BR."""
    f = lambda e: 0 if e == 0 else e ^ (1 << 10)
    return [f(ents[1]), f(ents[0]), f(ents[3]), f(ents[2])]


def install_tileset(dry):
    pal = load_pal(os.path.join(TS, "palettes/%02d.pal" % PAL))
    tiles, E = build_tiles(pal)
    img = Image.open(os.path.join(TS, "tiles.png")); assert img.mode == "P"
    out = img.copy(); px = out.load(); tw = out.size[0] // 8
    for t, n in zip(tiles, FREE):
        for y in range(8):
            for x in range(8):
                px[(n % tw) * 8 + x, (n // tw) * 8 + y] = t[y][x]
    mpath = os.path.join(TS, "metatiles.bin")
    meta = list(struct.unpack("<%dH" % (os.path.getsize(mpath) // 2), open(mpath, "rb").read()))

    def setm(n, bottom, top):
        meta[n * 8:n * 8 + 8] = bottom + top

    side = lambda s, ents: ents if s == 0 else right(ents)
    for n, s in CANOPY.items():
        setm(n, side(s, E["Cm"]), [0] * 4)
    for n, s in TRUNK.items():
        setm(n, side(s, E["Tr"]), [0] * 4)
    for n, s in STACKED.items():
        setm(n, side(s, E["Tr"]), side(s, E["Ct"]))
    for n, s in STAGGERED.items():
        setm(n, side(s, E["Tr"]), side(1 - s, E["Ct"]))
    apath = os.path.join(TS, "metatile_attributes.bin")
    attrs = list(struct.unpack("<%dH" % (os.path.getsize(apath) // 2), open(apath, "rb").read()))
    for ground, pair in EXTRA_TIPS.items():
        for n in pair:
            cur = meta[n * 8:n * 8 + 8]
            assert not any(cur) or cur[:4] == meta[ground * 8:ground * 8 + 4], hex(n)  # blank, or ours already
            meta[n * 8:n * 8 + 4] = meta[ground * 8:ground * 8 + 4]
            attrs[n] = attrs[ground]
    for n, s in TIP.items():
        setm(n, meta[n * 8:n * 8 + 4], side(s, E["Ct"]))  # keep the ground
    for n, t in UNUSED_META.items():
        for i in range(8):
            if meta[n * 8 + i] & 0x3FF == t:
                meta[n * 8 + i] = 0
    print("tiles used:", FREE[:len(tiles)])
    if not dry:
        out.putpalette(img.getpalette()); out.save(os.path.join(TS, "tiles.png"))
        open(mpath, "wb").write(struct.pack("<%dH" % len(meta), *meta))
        open(apath, "wb").write(struct.pack("<%dH" % len(attrs), *attrs))


# ---- maps ---------------------------------------------------------------------------------------
CAN_ALL = set(CANOPY)
TRUNKISH = set(TRUNK) | set(STACKED) | set(STAGGERED)
TO_STACKED = {0: 0x1E4, 1: 0x1E5}
TO_STAGGERED = {0: 0x1F3, 1: 0x1F2}
TO_TRUNK = {0: 0x1DC, 1: 0x1DD}
TIP_FOR_GROUND = {0x001: (0x1CE, 0x1CF), 0x00D: (0x1C6, 0x1C7), **EXTRA_TIPS}


def side_of(m):
    for d in (CANOPY, TRUNK, STACKED, STAGGERED, TIP):
        if m in d:
            return d[m]


def fix_grid(cells, w, h, wrap, stats, south=None):
    """south: {x: metatile} of the connected map's first row, for what is below the last row."""
    out = list(cells)
    at = lambda x, y: cells[(y % h) * w + x] & 0x3FF if wrap else (cells[y * w + x] & 0x3FF if 0 <= y < h else None)
    for y in range(h):
        for x in range(w):
            v = cells[y * w + x]; m = v & 0x3FF; hi = v & ~0x3FF
            below = (south or {}).get(x) if y == h - 1 and not wrap else at(x, y + 1)
            if m in TRUNKISH:
                s = side_of(m)
                if below not in CAN_ALL:
                    ok, want = m in TRUNK, TO_TRUNK[s]
                elif CANOPY[below] == s:
                    ok, want = m in STACKED, TO_STACKED[s]
                else:
                    ok, want = m in STAGGERED, TO_STAGGERED[s]
                if not ok and below is not None:  # None: map edge with no neighbour, leave it
                    out[y * w + x] = hi | want; stats["trunk"] += 1
            elif below in CAN_ALL and m in TIP_FOR_GROUND:
                want = TIP_FOR_GROUND[m][CANOPY[below]]
                out[y * w + x] = hi | want; stats["tip"] += 1
            elif below in CAN_ALL and m not in TIP and m not in TRUNKISH:
                stats["no_top"] += 1; stats["no_top_by"][hex(m)] = stats["no_top_by"].get(hex(m), 0) + 1
    return out


def south_rows(layouts):
    """layout id -> {x: metatile id of the cell just south, in the map connected below}."""
    by_id = {l["id"]: l for l in layouts if "id" in l}
    maps = {}
    for f in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")):
        j = json.load(open(f)); maps[j["id"]] = j
    out = {}
    for j in maps.values():
        for c in j.get("connections") or []:
            l = by_id.get(maps.get(c["map"], {}).get("layout"))
            if c["direction"] != "down" or not l or l.get("primary_tileset") not in GEN:
                continue
            row = struct.unpack("<%dH" % l["width"], open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()[:l["width"] * 2])
            for x, v in enumerate(row):
                out.setdefault(j["layout"], {})[x + c["offset"]] = v & 0x3FF
    return out


def fix_maps(dry):
    layouts = json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
    south = south_rows(layouts)
    stats = {"trunk": 0, "tip": 0, "no_top": 0, "no_top_by": {}, "files": 0}
    for l in layouts:
        if l.get("primary_tileset") not in GEN:
            continue
        for key, wrap, (w, h) in (("blockdata_filepath", False, (l["width"], l["height"])),
                                  ("border_filepath", True, (l.get("border_width", 2), l.get("border_height", 2)))):
            p = os.path.join(ROOT, l[key])
            if not os.path.exists(p):
                continue
            raw = open(p, "rb").read()
            n = len(raw) // 2
            if n != w * h:
                continue
            cells = list(struct.unpack("<%dH" % n, raw))
            new = fix_grid(cells, w, h, wrap, stats, south.get(l.get("id")))
            if new != cells:
                stats["files"] += 1
                if not dry:
                    open(p, "wb").write(struct.pack("<%dH" % n, *new))
    print("maps:", {k: v for k, v in stats.items() if k != "no_top_by"})
    print("  canopy with no top above, by cell:", sorted(stats["no_top_by"].items(), key=lambda x: -x[1])[:12])


if __name__ == "__main__":
    dry = "--dry-run" in sys.argv
    install_tileset(dry)
    if "--maps" in sys.argv:
        fix_maps(dry)
