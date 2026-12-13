#!/usr/bin/env python3
"""
Install the approved underground station dungeon tiles into gTileset_UrbanPlatform.

Approved art (rounds 1-9): option A throughout (poured concrete panels, slab floor, lattice
drain, amber skirting LEDs, sewer-green water), option B's dripping pipe, plain black void, faded
Pokemon graffiti (round 2), and the round 8 stairs (FRLG size and slope, our greys and amber
bannister), and both round 9 wall grates the sewer water runs into (A: 1x1 inlet; B: 2x2
arched outfall, no rust).  Every cell is drawn by the mockup scripts, so the art here is exactly what was
approved.

Palettes: UrbanPlatform's own slots 6-12 are all in use, so the art uses two gTileset_Building
primary slots that nothing placed on a Building map draws with (checked before install):
  * Building pal 2 "concrete": every wall, floor, drip, graffiti, grate, stair, mat and LED tile;
  * Building pal 3 "murky water": General's calm-water tiles recoloured by palette alone (same
    indices), animated by InitTilesetAnim_UrbanPlatform from General's water frames.

Tiles are converted to 4bpp, deduplicated (flips included) and appended after the tileset's own
tiles; metatiles are appended after its own, in Porymap rows of 8 (each group starts a new row).
kit.json records the base counts, so re-running replaces this install rather than adding to it,
and names every metatile id.

usage: .venv/bin/python dev_scripts/station_dungeon/install.py
"""
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402  (sets the final concrete palette in round1)
import round8 as r8  # noqa: E402
import round9 as r9  # noqa: E402
from round1 import C3  # noqa: E402
from tsio import Tileset  # noqa: E402

P = lambda *a: os.path.join(ROOT, *a)  # noqa: E731
TS = P("data", "tilesets", "secondary", "urban_platform")
BPAL = P("data", "tilesets", "primary", "building", "palettes")
KIT = os.path.join(HERE, "kit.json")

# behaviours (checked against the compiler: see check_mb)
# water is interior deep water, not pond water: it surfs and fishes the same but never reflects sprites
MB_NORMAL, MB_INTERIOR_DEEP_WATER = 0x00, 0x11
MB_UP_RIGHT_STAIR_WARP, MB_UP_LEFT_STAIR_WARP = 0xEB, 0xEC
MB_DOWN_RIGHT_STAIR_WARP, MB_DOWN_LEFT_STAIR_WARP = 0xED, 0xEE
LAYER_COVERED = 1
PAL_CONCRETE, PAL_WATER = 2, 3
WATER_SRC = (454, 455)               # General's calm-water tiles (metatile 0x170)


def check_mb():
    import subprocess
    import tempfile
    names = ["MB_NORMAL", "MB_INTERIOR_DEEP_WATER", "MB_UP_RIGHT_STAIR_WARP", "MB_UP_LEFT_STAIR_WARP",
             "MB_DOWN_RIGHT_STAIR_WARP", "MB_DOWN_LEFT_STAIR_WARP"]
    with tempfile.TemporaryDirectory() as td:
        src = os.path.join(td, "mb.c")
        open(src, "w").write('#include "constants/metatile_behaviors.h"\n' + "".join(
            "char v%d[%s + 1];\n" % (i, n) for i, n in enumerate(names)))
        subprocess.check_call(["cc", "-c", "-I", P("include"), "-o", os.path.join(td, "mb.o"), src])
        out = subprocess.check_output(["nm", os.path.join(td, "mb.o")]).decode()
    sizes = {}
    for line in out.split("\n"):
        f = line.split()
        if len(f) == 3 and f[1] == "C":
            sizes[int(f[2].lstrip("_v"))] = int(f[0], 16) - 1
    for i, n in enumerate(names):
        assert sizes[i] == globals()[n], (n, sizes[i], globals()[n])


# ------------------------------------------------------------------------------------ the cells
F = False


def floor():
    return d1.floor(1, 1, "A")                       # plain slab (no joints)


def paint(base, art, ox=0, oy=0):
    """Overlay a sub-rectangle of art (None = keep) onto a 16x16 base."""
    for y in range(16):
        for x in range(16):
            v = art[oy + y][ox + x]
            if v is not None:
                base[y][x] = v
    return base


def lower(w=F, e=F, led=True):
    t = d1.face(1, w, e, "A", 0)
    if led:
        d1.led_face(t, 1)
    return t


def cells():
    """Porymap groups: name -> list of rows (8 wide max) of (name, art16, behaviour, top16)."""
    G = []

    def g(title, rows):
        G.append((title, rows))
    fl = [("floor_joint_both", d1.floor(0, 0, "A")), ("floor_joint_top", d1.floor(1, 0, "A")),
          ("floor_joint_left", d1.floor(0, 1, "A")), ("floor", floor()),
          ("grate", d1.grate(floor(), "A")),
          ("puddle_ripple", d1.puddle(floor(), [(8, 6, 5, 3)], "B")),
          ("puddle_wide_l", d1.puddle(floor(), [(16, 8, 9, 4)], "A", ox=0)),
          ("puddle_wide_r", d1.puddle(floor(), [(16, 8, 9, 4)], "A", ox=16))]
    shadow_r, shadow_l = floor(), floor()
    for y in range(16):
        shadow_r[y][0] = shadow_r[y][1] = C3
        shadow_l[y][15] = shadow_l[y][14] = C3
    mat = paint(floor(), r8.mat_art())
    fl2 = [("puddle_splash", d1.puddle(floor(), [(7, 9, 5, 3), (12, 4, 2, 2)], "A")),
           ("stair_shadow_right", shadow_r), ("stair_shadow_left", shadow_l)]
    mats = [("mat_up_right", mat, MB_UP_RIGHT_STAIR_WARP), ("mat_up_left", mat, MB_UP_LEFT_STAIR_WARP),
            ("mat_down_left", mat, MB_DOWN_LEFT_STAIR_WARP), ("mat_down_right", mat, MB_DOWN_RIGHT_STAIR_WARP)]
    g("floor", [[(n, a, MB_NORMAL, None) for n, a in fl],
                [(n, a, MB_NORMAL, None) for n, a in fl2] + [(n, a, b, None) for n, a, b in mats]])
    voids = [("void_n", (1, 0, 0)), ("void_w", (0, 1, 0)), ("void_e", (0, 0, 1)), ("void_nw", (1, 1, 0)),
             ("void_ne", (1, 0, 1)), ("void_we", (0, 1, 1)), ("void_nwe", (1, 1, 1))]
    g("void rims (plain black void: the tileset's own 0x200)",
      [[(n, r2.void(*map(bool, c)), MB_NORMAL, None) for n, c in voids]])
    ends = [("", F, F), ("_w", True, F), ("_e", F, True), ("_we", True, True)]
    up = [("wall_upper" + s, d1.face(0, w, e, "A", 0)) for s, w, e in ends]
    up += [("wall_upper_cracked", d1.face_damage(d1.face(0, F, F, "A", 0), 0, "A")),
           ("wall_upper_drip", d1.drip_face(d1.face(0, F, F, "A", 0), 0, "B"))]
    lo = [("wall_lower" + s, lower(w, e)) for s, w, e in ends]
    lo += [("wall_lower_drip", d1.drip_face(lower(), 1, "B"))]
    lo2 = [("wall_lower_noled" + s, lower(w, e, led=False)) for s, w, e in ends]
    lo2 += [("wall_lower_noled_drip", d1.drip_face(lower(led=False), 1, "B"))]
    g("walls", [[(n, a, MB_NORMAL, None) for n, a in rr] for rr in (up, lo, lo2)])
    gu, gl = [], []
    for kind, seed in (("koffing", 1), ("poison", 2), ("aqua", 3)):
        gu.append(("graffiti_%s_upper" % kind, r2.faded(d1.face(0, F, F, "A", 0), r2.GRAFFITI[kind](), seed)))
        gl.append(("graffiti_%s_lower" % kind, r2.faded(lower(), r2.GRAFFITI[kind](), seed)))
    for i, side in enumerate(("l", "r")):
        gu.append(("graffiti_script_%s_upper" % side,
                   r2.faded(d1.face(0, F, F, "A", i), r2.script_line(i), 10 + i, wear=0.22)))
        gl.append(("graffiti_script_%s_lower" % side, r2.faded(lower(), r2.script_line(i), 10 + i, wear=0.22)))
    g("graffiti", [[(n, a, MB_NORMAL, None) for n, a in gu], [(n, a, MB_NORMAL, None) for n, a in gl]])
    # stairs: up (2x4) | up mirrored (2x4) | down (2x2) | down mirrored (2x2), side by side
    upa, dna = r8.up_art(), r8.down_art()
    bases = lambda r: d1.face(0, F, F, "A", 0) if r == 0 else lower(led=False) if r == 1 else floor()  # noqa
    rows = []
    for r in range(4):
        row = []
        for name, art in (("up", upa), ("up_mirrored", r8.mirror(upa))):
            for cx in range(2):
                row.append(("stairs_%s_%d_%d" % (name, cx, r), paint(bases(r), art, cx * 16, r * 16),
                            MB_NORMAL, None))
        for name, art in (("down", dna), ("down_mirrored", r8.mirror(dna))):
            for cx in range(2):
                row.append(("stairs_%s_%d_%d" % (name, cx, r), paint(floor(), art, cx * 16, r * 16), MB_NORMAL, None)
                           if r < 2 else None)
        rows.append(row)
    g("stairs", rows)
    # murky water: bottom layer = General's calm water recoloured, top layer = the concrete lip
    names = {(1, 1, 0, 0): "nw", (1, 0, 0, 0): "n", (1, 0, 1, 0): "ne", (0, 1, 0, 0): "w", (0, 0, 0, 0): "c",
             (0, 0, 1, 0): "e", (0, 1, 0, 1): "sw", (0, 0, 0, 1): "s", (0, 0, 1, 1): "se"}
    grid = [[(1, 1, 0, 0), (1, 0, 0, 0), (1, 0, 1, 0)], [(0, 1, 0, 0), (0, 0, 0, 0), (0, 0, 1, 0)],
            [(0, 1, 0, 1), (0, 0, 0, 1), (0, 0, 1, 1)]]
    extra = [c for c in ((a, b, cc, dd) for a in (0, 1) for b in (0, 1) for cc in (0, 1) for dd in (0, 1))
             if c not in names]
    wrows = []
    for i in range(3):
        row = []
        for c in grid[i]:
            row.append(water_cell("water_" + names[c], c))
        for c in extra[i * 3:i * 3 + 3] if i < 2 else extra[6:]:
            row.append(water_cell("water_" + "".join(k for k, v in zip("nwes", c) if v), c))
        wrows.append(row)
    g("murky water (surfable)", wrows)
    # wall grates the water runs into: bottom layer = the animated water where it shows (None in
    # the art), top layer = bars and frame.  Outfall 2x2, then the 1x1 inlet beside its lower row.
    out = r9.grate_b()
    part = lambda cx, cy: [row[cx * 16:cx * 16 + 16] for row in out[cy * 16:cy * 16 + 16]]  # noqa: E731
    g("water grates (solid wall cells)",
      [[("grate_outfall_%d_0" % cx, part(cx, 0), MB_NORMAL, None) for cx in (0, 1)],
       [("grate_outfall_%d_1" % cx, part(cx, 1), MB_NORMAL, None) for cx in (0, 1)]
       + [("grate_inlet", r9.grate_a(), MB_NORMAL, None)]])
    return G


def water_cell(name, c):
    n, w, e, s = map(bool, c)
    top = d1.pool_lip([[None] * 16 for _ in range(16)], n, w, e, s)
    return (name, "WATER", MB_INTERIOR_DEEP_WATER, top)


# --------------------------------------------------------------------------------------- packing
def jasc(path, cols):
    cols = list(cols) + [(0, 0, 0)] * (16 - len(cols))
    open(path, "w").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))


def canon_variants(t):
    return {(0, 0): t, (1, 0): tuple(r[::-1] for r in t), (0, 1): t[::-1], (1, 1): tuple(r[::-1] for r in t[::-1])}


def water_palette():
    """Building pal 3: General pal 4's water indices, recoloured to the round-1 sewer ramp by
    brightness (the same mapping the mockup used)."""
    g = Tileset("primary/general")
    pal4 = g.pals[4]
    frames = [Image.open(P("data", "tilesets", "primary", "general", "anim", "water", "%d.png" % i)) for i in range(8)]
    used = set()
    for im in frames:
        px = im.load()
        for t in (22, 23):
            for y in range(8):
                for x in range(8):
                    used.add(px[(t % 2) * 8 + x, (t // 2) * 8 + y] & 15)
    cols = sorted({pal4[i] for i in used}, key=sum)
    ramp = d1.WATER_A
    m = {c: ramp[min(len(ramp) - 1, round(i * (len(ramp) - 1) / max(1, len(cols) - 1)))] for i, c in enumerate(cols)}
    out = [(0, 0, 0)] * 16
    for i in used:
        out[i] = m[pal4[i]]
    return out, [tuple(tuple(v) for v in g.tiles[t]) for t in WATER_SRC]


def main():
    check_mb()
    kit = json.load(open(KIT)) if os.path.exists(KIT) else {}
    meta = list(struct.unpack("<%dH" % (os.path.getsize(os.path.join(TS, "metatiles.bin")) // 2),
                              open(os.path.join(TS, "metatiles.bin"), "rb").read()))
    attr = list(struct.unpack("<%dH" % (os.path.getsize(os.path.join(TS, "metatile_attributes.bin")) // 2),
                              open(os.path.join(TS, "metatile_attributes.bin"), "rb").read()))
    base_m = kit.get("base_metatiles", len(attr))
    img = Image.open(os.path.join(TS, "tiles.png"))
    assert img.mode == "P"
    tw = img.size[0] // 8
    base_t = kit.get("base_tiles", (img.size[1] // 8) * tw)
    assert base_t % tw == 0
    meta, attr = meta[:base_m * 8], attr[:base_m]
    pal_img = img.getpalette()
    img = img.crop((0, 0, img.size[0], base_t // tw * 8))

    concrete = r2.CONCRETE
    wpal, wtiles = water_palette()
    tiles = list(wtiles)                             # slots base_t, base_t + 1: animated water
    water_slot = base_t
    bank = {}

    def entry(t, pal):
        for (hf, vf), v in canon_variants(t).items():
            if (v, pal) in bank:
                return (bank[(v, pal)] + 512) | hf << 10 | vf << 11 | pal << 12
        slot = base_t + len(tiles)
        tiles.append(t)
        bank[(t, pal)] = slot
        return (slot + 512) | pal << 12

    def quads(art, transparent):
        out = []
        for q in range(4):
            qx, qy = (q & 1) * 8, (q >> 1) * 8
            px = [[art[qy + y][qx + x] for x in range(8)] for y in range(8)]
            if all(v is None for r in px for v in r):
                out.append(0)
                continue
            assert transparent or all(v is not None for r in px for v in r)
            t = tuple(tuple(0 if v is None else concrete.index(v) + 1 for v in r) for r in px)
            out.append(entry(t, PAL_CONCRETE))
        return out
    water_bottom = [(water_slot + 512 + i) | PAL_WATER << 12 for i in (0, 1, 1, 0)]   # as General 0x170

    new_meta, names, sheet_rows = [], {}, []
    for title, rows in cells():
        for row in rows:
            row = list(row) + [None] * (8 - len(row))
            sheet_rows.append(title)
            for c in row:
                mid = 0x200 + base_m + len(new_meta)
                if c is None:
                    new_meta.append(([0] * 8, 0))
                    continue
                name, art, beh, top = c
                if art == "WATER":
                    ents = water_bottom + quads(top, True)
                elif any(v is None for r in art for v in r):     # grate over the water
                    bot, topq = [], []
                    for q in range(4):
                        qx, qy = (q & 1) * 8, (q >> 1) * 8
                        wet = any(art[qy + y][qx + x] is None for y in range(8) for x in range(8))
                        sub = [[None] * 16 for _ in range(16)]
                        for y in range(8):
                            for x in range(8):
                                sub[qy + y][qx + x] = art[qy + y][qx + x]
                        e = quads(sub, True)[q]
                        bot.append(water_bottom[q] if wet else e)
                        topq.append(e if wet else 0)
                    ents = bot + topq
                else:
                    ents = quads(art, False) + [0, 0, 0, 0]
                new_meta.append((ents, beh | LAYER_COVERED << 12))
                names[name] = mid
    assert len(tiles) + base_t <= 512, "out of secondary tile slots"
    assert base_m + len(new_meta) <= 512, "out of secondary metatiles"

    # write tiles.png (appended rows), metatiles, attributes, palettes
    total = base_t + len(tiles)
    h = (total + tw - 1) // tw * 8
    out = Image.new("P", (img.size[0], h), 0)
    out.putpalette(pal_img)
    out.paste(img, (0, 0))
    px = out.load()
    for i, t in enumerate(tiles):
        s = base_t + i
        for y in range(8):
            for x in range(8):
                px[(s % tw) * 8 + x, (s // tw) * 8 + y] = t[y][x]
    out.save(os.path.join(TS, "tiles.png"))
    for ents, a in new_meta:
        meta.extend(ents)
        attr.append(a)
    open(os.path.join(TS, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(meta), *meta))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attr), *attr))
    jasc(os.path.join(BPAL, "%02d.pal" % PAL_CONCRETE), [(0, 0, 0)] + concrete)
    jasc(os.path.join(BPAL, "%02d.pal" % PAL_WATER), wpal)

    kit = {"base_tiles": base_t, "base_metatiles": base_m, "water_tile_slot": water_slot,
           "water_src_tiles": list(WATER_SRC), "first_metatile": "0x%03X" % (0x200 + base_m),
           "metatiles": {n: "0x%03X" % m for n, m in names.items()},
           "notes": {"stairs": "stair cells solid (collision 1); the mat beside the entry end is the "
                               "warp (collision 0, warp event on it): mat_up_right left of 'up', "
                               "mat_up_left right of 'up_mirrored', mat_down_left right of 'down', "
                               "mat_down_right left of 'down_mirrored'",
                     "water": "collision 0, MB_INTERIOR_DEEP_WATER (surf, fish, no reflections); lips are drawn in the top layer",
                     "void": "plain black void is the tileset's own 0x200",
                     "grates": "solid wall cells (collision 1). grate_outfall_* is 2x2 across both wall "
                               "rows, over a 2-wide channel (water_w | water_e); grate_inlet replaces a "
                               "lower wall cell over a 1-wide channel (water_we). The water in them is "
                               "the animated channel water"}}
    json.dump(kit, open(KIT, "w"), indent=1)
    open(KIT, "a").write("\n")
    print("UrbanPlatform: %d new tiles (%d -> %d of 512), %d metatiles (0x%03X-0x%03X, %d -> %d of 512)"
          % (len(tiles), base_t, total, len(new_meta), 0x200 + base_m, 0x200 + base_m + len(new_meta) - 1,
             base_m, base_m + len(new_meta)))


if __name__ == "__main__":
    main()
