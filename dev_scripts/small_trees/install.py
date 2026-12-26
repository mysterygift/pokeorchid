"""Install the supplied narrow tree (supplied_trees_2x.png) as General's 1-wide small tree.

The supplied tree is 16 x 37 and left-right symmetric. Sprite rows (0 = sheet row 5):
  0-4    tip: pokes into the cell above the crown
  5-20   crown cell
  21-36  trunk cell (lower crown, trunk, dark base, shadow)
A tree further down a column is in front of the one above it, so a cell can hold three trees at once:
the lower half of the tree above, its own crown, and the tip of the tree below.

Tiles (General / BattleParkPrimary tile slots; General_Snow gets the snowy tree in the same slots):
  6 / 7   crown, top half (7 holds 6 mirrored, so every old "6, 7" entry stays right)
  0x16    crown, bottom half
  27      crown, bottom half, with the tip of the tree below in front          (new)
  236     tip alone, for the ground cell above a column                          (new)
  0xE     trunk cell, top half, over grass (bottom layer)
  0x1E    trunk cell, bottom half, over grass, with the shadow (bottom layer)
  4 / 0x14  baked "body": the tree above's lower half behind a crown (0x14 with the next tip).
          General's own body blocks no longer use them, but other tilesets' mixed blocks do.
Right halves are the left halves h-flipped. Holon and Tiksi share General's tiles and only swap palettes.

Blocks: old ids keep their meaning (0x0E lone crown, 0xC6 crown in a column, 0x16 trunk). New, in blank slots:
  0x0F8-0x0FB crown with the tip of a tree below (over grass, 0x1D's ground, tall grass, 0xCE's rock)
  0x0FC       last crown of a column (its own trunk below, so no tip in front)
  0x0FD, 0x12E, 0x12F, 0x137, 0x143, 0x144, 0x136  the tip over grass, tall grass, long grass, sand,
              a big tree's trunk (left, right), and 0x002 (grass under 0x1D's edging)
  (0x130 and 0x131 look blank but SootopolisCity_LegendsBattle places them, so they are left alone)

Usage: install.py [--write] [--maps]   (dry run without --write)
"""
import glob, json, os, struct, sys
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
SHEET = os.path.join(HERE, "supplied_trees_2x.png")

# sheet colour -> palette 2 index, 1:1, shading untouched
SHADOW = (0x3d, 0x3d, 0x41)
GREEN = {(0xf0, 0xf8, 0x88): 1, (0xb8, 0xd0, 0x60): 2, (0x68, 0x90, 0x30): 3, (0x58, 0x54, 0x10): 4,
         (0x40, 0x38, 0x30): 8, (0x60, 0x40, 0x48): 6, (0x80, 0x68, 0x50): 7, SHADOW: 13,
         (0x58, 0x60, 0x30): 4}          # the bush's one extra olive
SNOW = {(0xe8, 0xe8, 0xf0): 12, (0xc8, 0xe0, 0xe8): 13, (0xb0, 0xc8, 0xe8): 14, (0x88, 0x98, 0xb8): 15,
        (0x68, 0x90, 0x30): 3, (0x58, 0x54, 0x10): 4, (0x40, 0x38, 0x30): 8, (0x60, 0x40, 0x48): 6,
        (0x80, 0x68, 0x50): 7, SHADOW: 14}
PAL = 2
GRASS = 0x001

T_CR_T, T_CR_T_R, T_CR_B, T_CR_B_TIP, T_TIP = 6, 7, 0x16, 27, 236
T_BODY_T, T_BODY_B, T_TR_T, T_TR_B = 4, 0x14, 0xE, 0x1E

TOPB = {0x0E: 0x0F8, 0x0F: 0x0F8, 0x1D: 0x0F9, 0x25: 0x0FA, 0xCE: 0x0FB}
BODY, BODY_LAST = (0xC6, 0xC7), 0x0FC
TIP = {0x001: 0x0FD, 0x00D: 0x12E, 0x015: 0x12F, 0x129: 0x137, 0x1DC: 0x143, 0x1DD: 0x144,
       0x002: 0x136}
NEW_IDS = sorted(set(TOPB.values()) | {BODY_LAST} | set(TIP.values()))
# BattleParkPrimary is a trimmed copy of General: tiles 27 and 236 are taken there, and most grounds are blank
TILE_SLOTS = {"general": {T_CR_B_TIP: 27, T_TIP: 236}, "general_snow": {T_CR_B_TIP: 27, T_TIP: 236},
              "battle_park": {T_CR_B_TIP: 492, T_TIP: 493}}

GEN = {"gTileset_General", "gTileset_General_Holon", "gTileset_General_Snow", "gTileset_General_Tiksi"}
PRIMARIES = {"gTileset_BattleParkPrimary": "battle_park"}   # own copy of General's tree blocks
for _g in GEN:
    PRIMARIES[_g] = "general"


def sheet1x():
    return np.array(Image.open(SHEET).convert("RGBA"))[::2, ::2]


def sprite(cmap, y0, x0=112, h=37, w=16):
    a = sheet1x()[y0:y0 + h, x0:x0 + w]
    out = [[cmap[tuple(int(c) for c in p[:3])] if p[3] else 0 for p in row] for row in a]
    assert all(r == r[::-1] for r in out), "tree must be symmetric"
    return out


def tree(variant):
    return sprite(GREEN if variant == "green" else SNOW, 5 if variant == "green" else 229)


def bush():
    return sprite(GREEN, 896, 48, 16, 16)


# ---- tiles ----------------------------------------------------------------------------------------
def left(spr, k0, k1):
    """sprite rows k0..k1-1, left half, as an 8-row list (shorter spans pad at the top)."""
    rows = [r[:8] for r in spr[k0:k1]]
    return [[0] * 8] * (8 - len(rows)) + rows


def over(*layers):
    out = [r[:] for r in layers[0]]
    for l in layers[1:]:
        for y in range(8):
            for x in range(8):
                if l[y][x]:
                    out[y][x] = l[y][x]
    return out


def build_tiles(spr, grass_tl, grass_bl):
    tip = left(spr, 0, 5)                                  # rows 0-4 at tile rows 3-7
    t = {
        T_CR_T: left(spr, 5, 13),
        T_CR_B: left(spr, 13, 21),
        T_CR_B_TIP: over(left(spr, 13, 21), tip),
        T_TIP: tip,
        T_TR_T: over(grass_tl, left(spr, 21, 29)),
        T_TR_B: over(grass_bl, left(spr, 29, 37)),
        T_BODY_T: over(left(spr, 21, 29), left(spr, 5, 13)),
        T_BODY_B: over(left(spr, 29, 37), left(spr, 13, 21), tip),
    }
    t[T_CR_T_R] = [r[::-1] for r in t[T_CR_T]]
    return t


def slots(d):
    m = TILE_SLOTS[d]
    return lambda n: m.get(n, n)


def read_tiles(path):
    img = Image.open(path)
    assert img.mode == "P", path
    return img


def get_tile(img, n):
    px, tw = img.load(), img.size[0] // 8
    return [[px[(n % tw) * 8 + x, (n // tw) * 8 + y] & 15 for x in range(8)] for y in range(8)]


def put_tiles(img, tiles):
    out = img.copy()
    px, tw = out.load(), out.size[0] // 8
    for n, t in tiles.items():
        for y in range(8):
            for x in range(8):
                px[(n % tw) * 8 + x, (n // tw) * 8 + y] = t[y][x]
    out.putpalette(img.getpalette())
    return out


# ---- blocks ---------------------------------------------------------------------------------------
E = lambda tile, flip=0: tile | flip << 10 | PAL << 12
CROWN_A_TOP = [E(T_CR_T), E(T_CR_T_R), E(T_CR_B), E(T_CR_B, 1)]
TRUNK_BOT = [E(T_TR_T), E(T_TR_T, 1), E(T_TR_B), E(T_TR_B, 1)]


def read_blocks(d):
    m = os.path.join(d, "metatiles.bin"); a = os.path.join(d, "metatile_attributes.bin")
    meta = list(struct.unpack("<%dH" % (os.path.getsize(m) // 2), open(m, "rb").read()))
    attrs = list(struct.unpack("<%dH" % (os.path.getsize(a) // 2), open(a, "rb").read()))
    return meta, attrs


def build_blocks(meta, attrs, sl):
    blk = lambda n: meta[n * 8:n * 8 + 8]
    CROWN_B_TOP = [E(T_CR_T), E(T_CR_T_R), E(sl(T_CR_B_TIP)), E(sl(T_CR_B_TIP), 1)]
    TIP_TOP = [0, 0, E(sl(T_TIP)), E(sl(T_TIP), 1)]
    made = []

    def setb(n, bottom, top, attr):
        cur = blk(n)
        if n in NEW_IDS:
            assert not any(cur) or cur == bottom + top, "slot 0x%X is not blank" % n
        meta[n * 8:n * 8 + 8] = bottom + top
        attrs[n] = attr
        made.append(n)

    for base, n in TOPB.items():
        b = blk(base)
        if base == 0x0F or not any(b):
            continue                       # 0x0F is 0x0E again; BattleParkPrimary lacks most of these
        assert b[4:] == CROWN_A_TOP, "0x%X top is not the small-tree crown" % base
        setb(n, b[:4], CROWN_B_TOP, attrs[base])
    setb(BODY_LAST, TRUNK_BOT, CROWN_A_TOP, attrs[0xC6])
    for ground, n in TIP.items():
        g = blk(ground)
        if not any(g):
            continue
        assert not any(g[4:]), "0x%X has a top layer" % ground
        setb(n, g[:4], TIP_TOP, attrs[ground])
    print("  blocks", " ".join("0x%03X" % n for n in made))
    return meta, attrs, made


AVAILABLE = {}          # primary folder -> the new block ids it now has


def install_primary(d, variant, write, blocks=True):
    d = os.path.join(ROOT, "data/tilesets/primary", d)
    img = read_tiles(os.path.join(d, "tiles.png"))
    # grass under the trunk: the left column of General's grass block (tiles 2 over 3)
    sl = slots(os.path.basename(d))
    tiles = {sl(n): t for n, t in build_tiles(tree(variant), get_tile(img, 2), get_tile(img, 3)).items()}
    out = put_tiles(img, tiles)
    print(os.path.relpath(d, ROOT), "tiles", sorted(tiles))
    if blocks:
        meta, attrs = read_blocks(d)
        meta, attrs, AVAILABLE[os.path.basename(d)] = build_blocks(meta, attrs, sl)
    if write:
        out.save(os.path.join(d, "tiles.png"))
        if blocks:
            open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(meta), *meta))
            open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))


# ---- maps -----------------------------------------------------------------------------------------
CROWN_ALL = set(TOPB) | set(TOPB.values()) | set(BODY) | {BODY_LAST}
TOPB_BACK = {v: k for k, v in TOPB.items() if k != 0x0F}
TIP_BACK = {v: k for k, v in TIP.items()}
BUSH_GROUND = {0x001, 0x00D, 0x015}


def neighbour_rows(layouts, maps):
    """layout id -> {x: metatile} of the row just south, from the map connected below."""
    by_id = {l["id"]: l for l in layouts if "id" in l}
    out = {}
    for j in maps.values():
        for c in j.get("connections") or []:
            l = by_id.get(maps.get(c["map"], {}).get("layout"))
            if c["direction"] != "down" or not l or l.get("primary_tileset") not in PRIMARIES:
                continue
            row = struct.unpack("<%dH" % l["width"], open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()[:l["width"] * 2])
            for x, v in enumerate(row):
                out.setdefault(j["layout"], {})[x + c["offset"]] = v & 0x3FF
    return out


def fix_grid(cells, w, h, wrap, south, ctx, stats):
    """ctx: crown ids, A->B, body->last, ground->tip, bushes, blocks this primary has, near(x, y), sec."""
    crown, ab, last, tips, bushes = ctx["crown"], ctx["ab"], ctx["last"], TIP, ctx["bushes"]
    ab_back, last_back = {}, {}
    for k, v in ab.items():
        ab_back.setdefault(v, k)              # 0x0E before 0x0F
    for k, v in last.items():
        last_back.setdefault(v, k)            # 0xC6 before 0xC7

    def at(x, y):
        if wrap:
            return cells[(y % h) * w + (x % w)] & 0x3FF
        if 0 <= y < h:
            return cells[y * w + x] & 0x3FF
        return south.get(x) if y == h else None

    bushy = set(bushes) | set(bushes.values()) | {ab[k] for k in bushes if k in ab} \
        | {last[k] for k in bushes if k in last}

    def is_bush(x, y):
        """a crown in a run of brush crowns with ground under the run and no other crown above it:
        a tree needs a trunk, so a trunkless run is overgrowth"""
        if at(x, y) not in bushy or wrap:
            return False
        if ctx["all_brush"]:
            return True
        dy = y
        while at(x, dy + 1) in bushy:
            dy += 1
        if at(x, dy + 1) not in BUSH_GROUND:
            return False
        uy = y
        while at(x, uy - 1) in bushy:
            uy -= 1
        return at(x, uy - 1) not in crown

    def crown_below(x, y):
        b = at(x, y + 1)
        return None if b is None else (b in crown and not is_bush(x, y + 1))

    out = list(cells)
    for y in range(h):
        for x in range(w):
            v = cells[y * w + x]; m = v & 0x3FF; hi = v & ~0x3FF
            want = m
            cb = crown_below(x, y)
            if m in bushy and is_bush(x, y):
                want = bushes.get(ab_back.get(m, last_back.get(m, m)), m)
                stats["bush"] += want != m
            elif cb is None:
                pass
            elif m in ab or m in ab_back or ctx["kind"].get(m) == "A":
                base = ab_back.get(m, m)
                want = ctx["variant"](base, "B") if cb else base
            elif m in last or m in last_back or ctx["kind"].get(m) == "body":
                base = last_back.get(m, m)
                want = base if cb else ctx["variant"](base, "last")
            elif m in tips or m in TIP_BACK:
                base = TIP_BACK.get(m, m)
                want = tips[base] if cb else base
            if want is None or (want in NEW_IDS and want not in ctx["avail"]):
                stats["missing"] = stats.get("missing", 0) + 1
                want = m
            # the bush blocks share ids and tiles across Pinestamp's three joined tilesets (bushes.py)
            if want != m and want >= 512 and want not in bushes.values() and not wrap and ctx["near"](x, y):
                stats["seam"] = stats.get("seam", 0) + 1
                want = m
            if want != m:
                out[y * w + x] = hi | want
                stats["changed"] += 1
                stats["by"][(hex(m), hex(want))] = stats["by"].get((hex(m), hex(want)), 0) + 1
    return out


GEN_AB = {k: v for k, v in TOPB.items()}
GEN_LAST = {0xC6: BODY_LAST, 0xC7: BODY_LAST}


def fix_maps(write, bush_ids=None, all_brush=()):
    import secpieces
    bush_ids = bush_ids or {}
    layouts = json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
    by_id = {l["id"]: l for l in layouts if "id" in l}
    maps = {}
    for f in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")):
        j = json.load(open(f)); maps[j["id"]] = j
    south = neighbour_rows(layouts, maps)
    # joins to a map with another secondary: (layout id) -> set of directions
    joins = {}
    for j in maps.values():
        me = by_id.get(j["layout"])
        for c in j.get("connections") or []:
            other = by_id.get(maps.get(c["map"], {}).get("layout"))
            if me and other and other.get("secondary_tileset") != me.get("secondary_tileset"):
                joins.setdefault(j["layout"], set()).add(c["direction"])
    used = {}
    for l in layouts:
        for key in ("blockdata_filepath", "border_filepath"):
            p = os.path.join(ROOT, l.get(key, ""))
            if l.get(key) and os.path.exists(p):
                raw = open(p, "rb").read()
                used.setdefault(l["secondary_tileset"], set()).update(
                    v & 0x3FF for v in struct.unpack("<%dH" % (len(raw) // 2), raw))
    S = secpieces.Secondaries()
    stats = {"changed": 0, "bush": 0, "files": 0, "by": {}}
    for l in layouts:
        if l.get("primary_tileset") not in PRIMARIES:
            continue
        sym = l["secondary_tileset"]
        sc, sab, slast = S.context(sym)
        blocks = S.blocks(sym)
        kind = secpieces.classify(blocks[0]) if blocks else {}
        W, H, dirs = l["width"], l["height"], joins.get(l.get("id"), set())
        near = lambda x, y: (("up" in dirs and y < 7) or ("down" in dirs and y >= H - 7) or
                             ("left" in dirs and x < 7) or ("right" in dirs and x >= W - 7))

        def variant(base, k, sym=sym, sab=sab, slast=slast):
            if base < 512:
                return (GEN_AB if k == "B" else GEN_LAST).get(base, base)
            return S.want(sym, base, k, used.get(sym, set()))

        ctx = {"crown": CROWN_ALL | sc, "ab": {**GEN_AB, **sab}, "last": {**GEN_LAST, **slast},
               "bushes": bush_ids.get(sym, {}), "all_brush": sym in all_brush, "avail": set(AVAILABLE[PRIMARIES[l["primary_tileset"]]]),
               "near": near, "kind": kind, "variant": variant}
        for key, wrap, (w, h) in (("blockdata_filepath", False, (W, H)),
                                  ("border_filepath", True, (l.get("border_width", 2), l.get("border_height", 2)))):
            p = os.path.join(ROOT, l[key])
            if not os.path.exists(p):
                continue
            raw = open(p, "rb").read(); n = len(raw) // 2
            if n != w * h:
                continue
            cells = list(struct.unpack("<%dH" % n, raw))
            new = fix_grid(cells, w, h, wrap, {} if wrap else south.get(l.get("id"), {}), ctx, stats)
            if new != cells:
                stats["files"] += 1
                if write:
                    open(p, "wb").write(struct.pack("<%dH" % n, *new))
    S.save(write)
    print("maps: %d files, %d cells changed (%d bushes); %d left (no variant), %d left at joins"
          % (stats["files"], stats["changed"], stats["bush"], stats.get("missing", 0), stats.get("seam", 0)))
    for k, c in sorted(stats["by"].items(), key=lambda kv: -kv[1]):
        print("  %s -> %s: %d" % (k[0], k[1], c))


if __name__ == "__main__":
    write = "--write" in sys.argv
    install_primary("general", "green", write)
    install_primary("battle_park", "green", write)
    install_primary("general_snow", "snow", write, blocks=False)
    import bushes, garden, kantu
    bushes.install(write)
    garden.install(write)
    kantu.install(write)
    if "--maps" in sys.argv:
        fix_maps(write, bushes.BUSH_IDS, bushes.ALL_BRUSH)
        kantu.fix_maps(write)
