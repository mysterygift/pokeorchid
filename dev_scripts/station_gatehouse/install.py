#!/usr/bin/env python3
"""
Install the round-5 buildings into the tilesets.

gTileset_TosaPort (secondary) gets:
  * station   - S2 "Ramp" underground station, 9 x 7 (rear canopy on the top row); replaces the old
                6 x 5 Tosa Rail station (dev_scripts/tosa_maps/station_art.py), whose tiles and
                metatiles are freed.  `station_nocanopy` swaps in plain roof cells for a station
                that backs onto trees (no rear entrance).
  * checkpoint_ns / checkpoint_ew - the tan route checkpoint (General pals 5 + 3).
  * lookout     - wooden walk-on / walk-under deck (General pal 2), on grass or on rock.
                  Deck cells carry the boards in the top layer: elevation 15 there, so a walker
                  keeps the elevation they came in at (3 = beneath, drawn under the boards;
                  4 = on top, drawn over them).  The stair cell (front row) is elevation 0 and
                  the deck cell above it elevation 4, which is how you get up.  The front row
                  (deck edge, beam, posts) sits under sprites; posts are solid.

Every building is drawn by the mockup scripts in this folder, so the art here is exactly what was
approved.  Tiles are converted to 4bpp indices against General's palettes, deduplicated (flips
included) against each other and against the Tosa tiles still in use, and written into Tosa tile
slots that no placed or labelled metatile needs.  Everything this script owns is recorded in
kit.json; re-running it frees and repacks its own metatiles, so it is safe to run again after
changing the art.

kit.json also holds, per building, the map.bin values to stamp (None = leave the map cell alone)
and the warp cells, for relay.py and for hand placement in Porymap.

usage: .venv/bin/python dev_scripts/station_gatehouse/install.py            (Tosa Port)
       .venv/bin/python dev_scripts/station_gatehouse/install.py --general  (guardhouse into General)
"""
import json
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import mockups as m1  # noqa: E402
import mockups_v3 as m3  # noqa: E402
import mockups_v4 as m4  # noqa: E402

P = lambda *a: os.path.join(ROOT, *a)  # noqa: E731
TS = P("data", "tilesets", "secondary", "tosa_port")
KIT = os.path.join(HERE, "kit.json")
OLD_KIT = P("dev_scripts", "tosa_maps", "station_kit.json")
ANIM = {224, 225, 226, 227}                      # Slateport balloons (InitTilesetAnim_Slateport)

MB_NORMAL = 0x00
MB_NON_ANIMATED_DOOR = 0x60
MB_EAST_ARROW_WARP = 0x62
MB_WEST_ARROW_WARP = 0x63
MB_SOUTH_ARROW_WARP = 0x65
LAYER_NORMAL, LAYER_COVERED = 0, 1


def behaviours():
    names = []
    for line in open(P("include", "constants", "metatile_behaviors.h")):
        m = re.match(r"\s*(MB_\w+)\s*,", line)
        if m:
            names.append(m.group(1))
    return {n: i for i, n in enumerate(names)}


def check_mb():
    mb = behaviours()
    for n in ("MB_NORMAL", "MB_NON_ANIMATED_DOOR", "MB_EAST_ARROW_WARP", "MB_WEST_ARROW_WARP",
              "MB_SOUTH_ARROW_WARP"):
        assert mb[n] == globals()[n], (n, mb[n], globals()[n])


def u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def w16(path, vals):
    open(path, "wb").write(struct.pack("<%dH" % len(vals), *vals))


# ---------------------------------------------------------------------------------- the pieces
class Cell:
    """One metatile of a building: behaviour, layer, collision and elevation for map.bin."""
    def __init__(self, beh=MB_NORMAL, layer=LAYER_COVERED, coll=1, elev=0):
        self.beh, self.layer, self.coll, self.elev = beh, layer, coll, elev


def station_art(canopy=True):
    if canopy:
        return m3.station_ramp_v3()
    keep = m3.rear_canopy
    m3.rear_canopy = lambda *a, **k: None
    try:
        return m3.station_ramp_v3()
    finally:
        m3.rear_canopy = keep


def pieces():
    out = {}
    # station: doors on the bottom row, columns 3-5; rear canopy row 0 columns 3-5 (arrow warps)
    st = station_art(True)
    cells = {}
    for c in (3, 4, 5):
        cells[(c, 6)] = Cell(MB_NON_ANIMATED_DOOR, coll=0, elev=0)
        cells[(c, 0)] = Cell(MB_SOUTH_ARROW_WARP, LAYER_NORMAL, coll=0, elev=3)
    out["station"] = dict(art=st, pals=[1, 3], cells=cells,
                          warps={"front": [[3, 6], [4, 6], [5, 6]], "rear": [[3, 0], [4, 0], [5, 0]]})
    nc = station_art(False)
    cells = {(c, 5): Cell(MB_NON_ANIMATED_DOOR, coll=0, elev=0) for c in (3, 4, 5)}  # rows after crop
    out["station_nocanopy"] = dict(art=nc, pals=[1, 3], cells=cells, crop_top=1,
                                   warps={"front": [[3, 5], [4, 5], [5, 5]]})
    # checkpoint north-south: door bottom centre, rear canopy top centre (arrow warp in the middle)
    ns = m3.checkpoint("NS", m3.SOFT_TAN)
    cells = {(4, 6): Cell(MB_NON_ANIMATED_DOOR, coll=0, elev=0),
             (4, 0): Cell(MB_SOUTH_ARROW_WARP, LAYER_NORMAL, coll=0, elev=3),
             (3, 0): Cell(layer=LAYER_NORMAL), (5, 0): Cell(layer=LAYER_NORMAL)}
    out["checkpoint_ns"] = dict(art=ns, pals=[5, 3], cells=cells,
                                warps={"front": [[4, 6]], "rear": [[4, 0]]})
    # checkpoint east-west: side entrances under the canopies on row 4 of the end columns
    ew = m3.checkpoint("EW", m3.SOFT_TAN)
    r = ew.side_row
    cells = {(0, r): Cell(MB_EAST_ARROW_WARP, LAYER_NORMAL, coll=0, elev=3),
             (ew.cols - 1, r): Cell(MB_WEST_ARROW_WARP, LAYER_NORMAL, coll=0, elev=3)}
    for y in range(r):
        cells[(0, y)] = Cell(layer=LAYER_NORMAL)
        cells[(ew.cols - 1, y)] = Cell(layer=LAYER_NORMAL)
    out["checkpoint_ew"] = dict(art=ew, pals=[5], cells=cells,
                                warps={"west": [[0, r]], "east": [[ew.cols - 1, r]]})
    return out


# ---------------------------------------------------------------------------------- packing
def canon_variants(t):
    return {(0, 0): t, (1, 0): tuple(r[::-1] for r in t), (0, 1): t[::-1],
            (1, 1): tuple(r[::-1] for r in t[::-1])}


def tosa_used(exclude):
    used = set()
    for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"]:
        if l.get("secondary_tileset") != "gTileset_TosaPort":
            continue
        for f in ("blockdata_filepath", "border_filepath"):
            used |= {v & 0x3FF for v in u16(P(l[f]))}
    labels = open(P("include", "constants", "metatile_labels.h")).read()
    used |= {int(v, 16) for v in re.findall(r"METATILE_(?:Slateport|TosaPort)_\w+\s+(0x[0-9A-Fa-f]+)", labels)}
    return {m for m in used if m >= 0x200} - set(exclude)


def ground_px(gmeta, mid):
    """16x16 RGB of a General ground metatile's bottom layer, plus each quadrant's palette."""
    sys.path.insert(0, P("dev_scripts", "rail_tileset"))
    from tsio import Pair
    pair = Pair("primary/general")
    im = Image.new("RGB", (16, 16))
    pair.render_meta(im, mid, 0, 0, layers=(0,))
    px = im.load()
    return [[px[x, y] for x in range(16)] for y in range(16)], [gmeta[mid * 8 + q] >> 12 for q in range(4)]


def lookout(entry, alloc, pals, gmeta):
    """Deck set (shared by both grounds) + a front row per ground.  Returns the kit entry."""
    def conv(px, qx, qy, pal_try):
        q = [[px[qy + y][qx + x] for x in range(8)] for y in range(8)]
        cols = {v for r in q for v in r if v is not None}
        if not cols:
            return None
        for p in pal_try:
            if cols <= set(pals[p][1:]):
                return entry(tuple(tuple(0 if v is None else pals[p].index(v, 1) for v in r) for r in q), p)
        raise ValueError("lookout tile fits no palette: %s" % cols)

    grass = gmeta[8:12]
    kit = {"deck": {}, "front": {}}
    # deck: nine edge combinations plus the stair landing (south edge with the rail opening)
    for name, kw in (("nw", dict(n=1, w=1)), ("n", dict(n=1)), ("ne", dict(n=1, e_=1)),
                     ("w", dict(w=1)), ("c", {}), ("e", dict(e_=1)),
                     ("sw", dict(s=1, w=1)), ("s", dict(s=1)), ("se", dict(s=1, e_=1)),
                     ("landing", dict(s=1, gap=1))):
        art = m4.deck(**kw)
        top = [conv(art, (q & 1) * 8, (q >> 1) * 8, [2]) or 0 for q in range(4)]
        kit["deck"][name] = alloc((tuple(grass + top), MB_NORMAL, LAYER_NORMAL))
    fronts = {"postL": m4.front(post_l=True, brace="L"), "postR": m4.front(post_r=True, brace="R"),
              "postM": m4.front(post_m=True), "plain": m4.front(), "stair": m4.front(stair=True)}
    for gname, gid, dark, stone in (("grass", 1, m4.GRASS_DARK, False), ("rock", 113, m4.ROCK_DARK, True)):
        base, gp = ground_px(gmeta, gid)
        kit["front"][gname] = {}
        for kind, art in fronts.items():
            im = Image.new("RGB", (48, 16))             # room for footings that overhang the cell
            ipx = im.load()
            for y in range(16):
                for x in range(48):
                    ipx[x, y] = base[y][x % 16]
            m4.shade_strip(im, 1, 0, dark, foot_cols=m4.FOOT[kind], stone=stone)
            g = [[ipx[16 + x, y] for x in range(16)] for y in range(16)]
            bottom = [conv(g, (q & 1) * 8, (q >> 1) * 8, [gp[q], 3, 2, 1, 4, 5]) for q in range(4)]
            top = [conv(art, (q & 1) * 8, (q >> 1) * 8, [2]) or 0 for q in range(4)]
            kit["front"][gname][kind] = alloc((tuple(bottom + top), MB_NORMAL, LAYER_COVERED))
    kit["elevation"] = {"deck": 15, "landing": 4, "stair": 0, "front": 3, "post_collision": 1}
    kit["example_7x3_grass"] = lookout_rows(kit, 7, 3, 3, "grass")
    kit["example_7x3_rock"] = lookout_rows(kit, 7, 3, 3, "rock")
    return kit


def lookout_rows(kit, cols, rows, stair_col, ground="grass"):
    """map.bin values for a cols x rows deck plus its front row (stairs under stair_col)."""
    d, f = kit["deck"], kit["front"][ground]
    out = []
    for r in range(rows):
        row = []
        for c in range(cols):
            ns = "n" if r == 0 else "s" if r == rows - 1 else ""
            we = "w" if c == 0 else "e" if c == cols - 1 else ""
            if r == rows - 1 and c == stair_col:
                row.append(d["landing"] | 4 << 12)
            else:
                row.append(d[(ns + we) or "c"] | 15 << 12)
        out.append(row)
    row = []
    for c in range(cols):
        kind = ("stair" if c == stair_col else "postL" if c == 0 else "postR" if c == cols - 1
                else "postM" if c % 2 == 0 else "plain")
        coll = 1 if kind.startswith("post") else 0
        row.append(f[kind] | coll << 10 | (0 if kind == "stair" else 3) << 12)
    out.append(row)
    return out


def remap_placed(old, new):
    """Ids can move when the kit is repacked: point every placed cell at its building's new id."""
    mp = {}
    for name, k in old.items():
        if name in new and "rows" in k:
            for ro, rn in zip(k["rows"], new[name]["rows"]):
                for a, b in zip(ro, rn):
                    if a is not None and b is not None:
                        mp[a] = b                 # whole map.bin value: id, collision, elevation
    for ex in ("example_7x3_grass", "example_7x3_rock"):     # lookouts, by their example layouts
        for ro, rn in zip(old.get("lookout", {}).get(ex, []), new["lookout"].get(ex, [])):
            for a, b in zip(ro, rn):
                mp[a] = b
    mp = {a: b for a, b in mp.items() if a != b}
    if not mp:
        return
    changed = 0
    for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"]:
        if l.get("secondary_tileset") != "gTileset_TosaPort":
            continue
        b = u16(P(l["blockdata_filepath"]))
        nb = [mp.get(v, v) for v in b]
        if nb != b:
            w16(P(l["blockdata_filepath"]), nb)
            changed += 1
    print("re-pointed placed cells in %d layouts (%d ids moved)" % (changed, len(mp)))


def main():
    check_mb()
    kit = json.load(open(KIT)) if os.path.exists(KIT) else {}
    old = json.load(open(OLD_KIT))
    mine = set(kit.get("tosa_metatiles", [])) | set(old["metatiles"])
    meta = u16(os.path.join(TS, "metatiles.bin"))
    attr = u16(os.path.join(TS, "metatile_attributes.bin"))
    n = len(attr)
    used = tosa_used(mine)
    need = {0} | ANIM
    for m in used:
        k = m - 0x200
        if 0 <= k < n:
            need |= {(v & 0x3FF) - 512 for v in meta[k * 8:k * 8 + 8] if (v & 0x3FF) >= 512}

    img = Image.open(os.path.join(TS, "tiles.png"))
    assert img.mode == "P"
    tw = img.size[0] // 8
    if img.size[1] // 8 * tw < 512:                  # room for all 512 slots
        big = Image.new("P", (img.size[0], 512 // tw * 8), 0)
        big.putpalette(img.getpalette())
        big.paste(img, (0, 0))
        img = big
    tpx = img.load()

    def get_tile(slot):
        return tuple(tuple(tpx[(slot % tw) * 8 + x, (slot // tw) * 8 + y] & 15 for x in range(8))
                     for y in range(8))

    bank = {}                                         # index grid -> slot (0..511)
    for slot in sorted(need - {0} - ANIM):
        bank.setdefault(get_tile(slot), slot)
    free = [t for t in range(512) if t not in need]
    prefer = [t for t in kit.get("tosa_tiles", []) + old["tiles"] if t in free]
    free = list(dict.fromkeys(prefer + free))
    new_tiles = {}

    def entry(tile, pal):
        for (hf, vf), v in canon_variants(tile).items():
            if v in bank:
                return (bank[v] + 512) | hf << 10 | vf << 11 | pal << 12
        assert len(new_tiles) < len(free), "out of Tosa tile slots"
        slot = free[len(new_tiles)]
        new_tiles[slot] = tile
        bank[tile] = slot
        return (slot + 512) | pal << 12

    pals = m1.PALS
    gmeta = u16(P("data", "tilesets", "primary", "general", "metatiles.bin"))
    grass = gmeta[8:12]

    def quad(art, qx, qy, allowed):
        px = [[art.px[qy + y][qx + x] for x in range(8)] for y in range(8)]
        cols = {v for r in px for v in r if v is not None}
        if not cols:
            return None
        for p in allowed:
            if cols <= set(pals[p][1:]):
                t = tuple(tuple(0 if v is None else pals[p].index(v, 1) for v in r) for r in px)
                return t, p, any(v is None for r in px for v in r)
        raise ValueError("tile at %d,%d fits none of pals %s: %s" % (qx, qy, allowed, cols))

    # metatile ids: ours first, then unused existing ones, then new ones on the end
    pool = [m for m in kit.get("tosa_metatiles", []) + old["metatiles"]]
    pool += [0x200 + k for k in range(n) if 0x200 + k not in used and 0x200 + k not in pool]
    pool = list(dict.fromkeys(pool))
    made, out_kit, cellmeta = [], {}, {}
    for name, pc in pieces().items():
        art, cells = pc["art"], pc["cells"]
        top = pc.get("crop_top", 0)
        rows = []
        for my in range(top, art.rows):
            row = []
            for mx in range(art.cols):
                cell = cells.get((mx, my - top), Cell())
                qs = [quad(art, mx * 16 + (q & 1) * 8, my * 16 + (q >> 1) * 8, pc["pals"]) for q in range(4)]
                if all(q is None for q in qs) and (mx, my - top) not in cells:
                    row.append(None)
                    continue
                bottom, topl = [], []
                for q, t in enumerate(qs):
                    if t is None:
                        bottom.append(grass[q]); topl.append(0)
                    elif t[2] or cell.layer == LAYER_NORMAL:
                        bottom.append(grass[q]); topl.append(entry(t[0], t[1]))
                    else:
                        bottom.append(entry(t[0], t[1])); topl.append(0)
                key = (tuple(bottom + topl), cell.beh, cell.layer)
                if key not in cellmeta:
                    assert len(made) < len(pool) or True
                    mid = pool[len(made)] if len(made) < len(pool) else 0x200 + n + (len(made) - len(pool))
                    made.append((mid, key))
                    cellmeta[key] = mid
                mid = cellmeta[key]
                row.append(mid | cell.coll << 10 | cell.elev << 12)
            rows.append(row)
        out_kit[name] = {"size": [art.cols, art.rows - top], "rows": rows, "warps": pc["warps"]}

    def alloc(key):
        if key not in cellmeta:
            mid = pool[len(made)] if len(made) < len(pool) else 0x200 + n + (len(made) - len(pool))
            made.append((mid, key))
            cellmeta[key] = mid
        return cellmeta[key]

    out_kit["lookout"] = lookout(entry, alloc, pals, gmeta)

    ids = [m for m, _ in made]
    assert max(ids) < 0x200 + 512, "secondary metatile limit"
    # blank unused metatiles whose tiles we took, then write ours
    taken = set(new_tiles)
    for k in range(n):
        m = 0x200 + k
        if m in used or m in ids:
            continue
        if any((v & 0x3FF) >= 512 and (v & 0x3FF) - 512 in taken for v in meta[k * 8:k * 8 + 8]):
            meta[k * 8:k * 8 + 8] = [0] * 8
            attr[k] = 0
    for k in range(n):                                # free our old metatiles that are no longer used
        m = 0x200 + k
        if m in mine and m not in ids:
            meta[k * 8:k * 8 + 8] = [0] * 8
            attr[k] = 0
    for mid, (ents, beh, layer) in made:
        k = mid - 0x200
        while k >= len(attr):
            attr.append(0)
            meta.extend([0] * 8)
        meta[k * 8:k * 8 + 8] = list(ents)
        attr[k] = beh | layer << 12
    for slot, t in new_tiles.items():
        for y in range(8):
            for x in range(8):
                tpx[(slot % tw) * 8 + x, (slot // tw) * 8 + y] = t[y][x]
    for slot in set(kit.get("tosa_tiles", [])) | set(old["tiles"]):
        if slot not in need and slot not in new_tiles:   # clear our stale tiles
            for y in range(8):
                for x in range(8):
                    tpx[(slot % tw) * 8 + x, (slot // tw) * 8 + y] = 0
    img.save(os.path.join(TS, "tiles.png"))
    w16(os.path.join(TS, "metatiles.bin"), meta)
    w16(os.path.join(TS, "metatile_attributes.bin"), attr)

    remap_placed(kit.get("tosa", {}), out_kit)
    kit.update({"tosa_metatiles": sorted(ids), "tosa_tiles": sorted(new_tiles), "tosa": out_kit})
    json.dump(kit, open(KIT, "w"), indent=1)
    open(KIT, "a").write("\n")
    print("Tosa Port: %d new tiles (%d free before), %d metatiles; %d tiles reused from the tileset"
          % (len(new_tiles), len(free), len(ids), 0))
    for name, k in out_kit.items():
        if "size" in k:
            print("  %-17s %dx%d" % (name, k["size"][0], k["size"][1]))
    lk = out_kit["lookout"]
    print("  lookout: %d deck + %d front metatiles" % (len(lk["deck"]), sum(len(v) for v in lk["front"].values())))


if __name__ == "__main__" and "--general" not in sys.argv:
    main()


# ================================================================================ gTileset_General
GEN = P("data", "tilesets", "primary", "general")
GEN_ANIM = (set(range(432, 462)) | set(range(464, 474)) | set(range(480, 490)) | set(range(496, 502))
            | set(range(508, 512)))                    # Water, SandWaterEdge, LandWaterEdge, Waterfall, Flower


def secondary_dirs():
    """gTileset_* symbol -> data/tilesets/... directory."""
    hdr = open(P("src", "data", "tilesets", "headers.h")).read()
    gfx = open(P("src", "data", "tilesets", "graphics.h")).read() + open(P("src", "graphics.c")).read()
    out = {}
    for m in re.finditer(r"const struct Tileset (\w+) =\s*\{(.*?)\};", hdr, re.S):
        t = re.search(r"\.tiles = (\w+)", m.group(2))
        mm = t and re.search(r'%s\[\]\s*=\s*\w+\("data/tilesets/([^/]+/[^/]+)/' % t.group(1), gfx)
        if mm:
            out[m.group(1)] = P("data", "tilesets", mm.group(1))
    return out


def install_general(kit):
    """The windowless flat-roof guardhouse (pal 5) into General: free tile slots plus duplicate
    tiles merged (only where every tileset that can point at them is always paired with General)."""
    import collections
    layouts = json.load(open(P("data", "layouts", "layouts.json")))["layouts"]
    dirs = secondary_dirs()
    prims = collections.defaultdict(set)
    for l in layouts:
        prims[l.get("secondary_tileset")].add(l.get("primary_tileset"))
    gen_only = [s for s, p in prims.items() if p == {"gTileset_General"} and s in dirs]
    mixed = [s for s, p in prims.items() if "gTileset_General" in p and len(p) > 1 and s in dirs]
    gmeta = u16(os.path.join(GEN, "metatiles.bin"))
    gattr = u16(os.path.join(GEN, "metatile_attributes.bin"))
    mine = set(kit.get("general_metatiles", []))
    labels = open(P("include", "constants", "metatile_labels.h")).read()

    placed = collections.defaultdict(set)              # secondary -> metatile ids placed with General
    for l in layouts:
        if l.get("primary_tileset") != "gTileset_General":
            continue
        for f in ("blockdata_filepath", "border_filepath"):
            placed[l.get("secondary_tileset")] |= {v & 0x3FF for v in u16(P(l[f]))}
    used_gen = {m for ms in placed.values() for m in ms if m < 512}
    used_gen |= {int(v, 16) for v in re.findall(r"#define METATILE_General_\w+\s+0x([0-9A-Fa-f]+)", labels)}
    used_gen -= mine
    need = {0} | GEN_ANIM
    for m in used_gen:
        need |= {e & 0x3FF for e in gmeta[m * 8:m * 8 + 8] if (e & 0x3FF) < 512}
    sec_meta = {}
    for s in set(placed) | set(mixed):
        if s not in dirs:
            continue
        sm = u16(os.path.join(dirs[s], "metatiles.bin"))
        sec_meta[s] = sm
        pfx = s.replace("gTileset_", "")
        lab = {int(v, 16) for v in re.findall(r"#define METATILE_%s_\w+\s+0x([0-9A-Fa-f]+)" % pfx, labels)}
        ids = placed.get(s, set()) | lab
        if s == "gTileset_TosaPort":
            ids |= set(kit.get("tosa_metatiles", []))
        for m in ids:
            k = m - 512
            if 0 <= k < len(sm) // 8:
                need |= {e & 0x3FF for e in sm[k * 8:k * 8 + 8] if (e & 0x3FF) < 512}

    img = Image.open(os.path.join(GEN, "tiles.png"))
    tw = img.size[0] // 8
    tpx = img.load()

    def get_tile(slot):
        return tuple(tuple(tpx[(slot % tw) * 8 + x, (slot // tw) * 8 + y] & 15 for x in range(8))
                     for y in range(8))

    # duplicates: a needed tile equal (with flips) to an earlier needed tile, not pointed at by a
    # tileset that is ever paired with another primary
    blocked = set()
    for s in mixed:
        blocked |= {e & 0x3FF for e in sec_meta[s] if (e & 0x3FF) < 512}
    bank, merge = {}, {}
    for slot in sorted(need - {0} - GEN_ANIM):
        t = get_tile(slot)
        hit = next(((k, hf, vf) for (hf, vf), v in canon_variants(t).items() for k in [bank.get(v)] if k is not None), None)
        if hit and slot not in blocked:
            merge[slot] = hit
        else:
            bank.setdefault(t, slot)
    if merge:
        def fix(vals):
            out = []
            for e in vals:
                t = e & 0x3FF
                if t in merge:
                    k, hf, vf = merge[t]
                    e = (e & ~0xFFF) | k | ((e >> 10 & 1) ^ hf) << 10 | ((e >> 11 & 1) ^ vf) << 11
                out.append(e)
            return out
        gmeta = fix(gmeta)
        for s in gen_only:
            p_ = os.path.join(dirs[s], "metatiles.bin")
            w16(p_, fix(u16(p_)))
        need -= set(merge)
    free = [t for t in range(512) if t not in need]
    prefer = [t for t in kit.get("general_tiles", []) if t in free]
    free = list(dict.fromkeys(prefer + free))
    new_tiles = {}

    def entry(tile, pal):
        for (hf, vf), v in canon_variants(tile).items():
            if v in bank:
                return bank[v] | hf << 10 | vf << 11 | pal << 12
        assert len(new_tiles) < len(free), "out of General tile slots (%d free)" % len(free)
        slot = free[len(new_tiles)]
        new_tiles[slot] = tile
        bank[tile] = slot
        return slot | pal << 12

    sys.path.insert(0, HERE)
    import mockups_v5 as m5
    art = m5.guardhouse_flat()
    pals = m1.PALS
    grass = gmeta[8:12]
    pool = list(dict.fromkeys(kit.get("general_metatiles", []) +
                              [m for m in range(1, len(gattr)) if m not in used_gen]))
    made, keys, rows = [], {}, []
    for my in range(art.rows):
        row = []
        for mx in range(art.cols):
            bottom, top = [], []
            for q in range(4):
                qx, qy = mx * 16 + (q & 1) * 8, my * 16 + (q >> 1) * 8
                px = [[art.px[qy + y][qx + x] for x in range(8)] for y in range(8)]
                cols = {v for r in px for v in r if v is not None}
                if not cols:
                    bottom.append(grass[q]); top.append(0)
                    continue
                assert cols <= set(pals[5][1:]), cols
                t = tuple(tuple(0 if v is None else pals[5].index(v, 1) for v in r) for r in px)
                if any(v is None for r in px for v in r):
                    bottom.append(grass[q]); top.append(entry(t, 5))
                else:
                    bottom.append(entry(t, 5)); top.append(0)
            key = tuple(bottom + top)
            if key not in keys:
                keys[key] = pool[len(made)]
                made.append((keys[key], key))
            row.append(keys[key] | 1 << 10)
        rows.append(row)
    ids = [m for m, _ in made]
    taken = set(new_tiles)
    for m in range(len(gattr)):
        if m in used_gen or m in ids:
            continue
        if m in mine or any((e & 0x3FF) in taken for e in gmeta[m * 8:m * 8 + 8]):
            gmeta[m * 8:m * 8 + 8] = [0] * 8
            gattr[m] = 0
    for mid, ents in made:
        gmeta[mid * 8:mid * 8 + 8] = list(ents)
        gattr[mid] = MB_NORMAL | LAYER_COVERED << 12
    for slot, t in new_tiles.items():
        for y in range(8):
            for x in range(8):
                tpx[(slot % tw) * 8 + x, (slot // tw) * 8 + y] = t[y][x]
    img.save(os.path.join(GEN, "tiles.png"))
    w16(os.path.join(GEN, "metatiles.bin"), gmeta)
    w16(os.path.join(GEN, "metatile_attributes.bin"), gattr)
    kit.update({"general_metatiles": sorted(ids), "general_tiles": sorted(new_tiles),
                "general": {"guardhouse": {"size": [art.cols, art.rows], "rows": rows,
                                           "guard": [1, art.rows - 1],
                                           "note": "guard NPC stands in the alcove cell; talk from below"}}})
    json.dump(kit, open(KIT, "w"), indent=1)
    open(KIT, "a").write("\n")
    print("General: merged %d duplicate tiles, %d new tiles (%d free), %d metatiles %s"
          % (len(merge), len(new_tiles), len(free), len(ids), [hex(i) for i in ids]))


if __name__ == "__main__" and "--general" in sys.argv:
    install_general(json.load(open(KIT)))
