"""Install G4's outside: option C (the arched hall between two corner pavilions, 13 x 6, the owner's pick of 25 Dec 2026)
in Bura City's north-west corner, from the code that drew the approved sheet (grand.build("C", 2), outside2.scene("C")).
Close Porymap first.

  gTileset_BuraCity   the building's tiles go into free slots (none any Bura block uses, the marquee's 1-8 and the door
                      graphics' 496-511 kept clear); every colour is the set's own palette 9, so no palette changes. One
                      block per cell, COVERED, in ids that are blank and drawn by neither map on the set (Bura City,
                      Route 309); cells the building only partly covers keep the ground's bottom layer
                      under the building in the top layer. The door cell (8, 6) is MB_NON_ANIMATED_DOOR.
  BuraCity            the building's cells, the trees it replaces, the path x 8-9 down to the road, the Gym sign moved
                      from (9, 11) to (16, 11) (its sign event too), and warp 10 at the door to the library's warp 0.

It reads ref/ copies of the set and the map as they were before the install, so a rerun gives the same files; never
rerun --write after Porymap edits to Bura City (it would undo them). --check is always safe.

    .venv/bin/python -B dev_scripts/g4_bura_library/install_outside.py           write
    .venv/bin/python -B dev_scripts/g4_bura_library/install_outside.py --check   render back from the files and compare
"""
import json
import os
import shutil
import struct
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
G3 = os.path.join(HERE, "..", "g3_city_hall")
sys.path.insert(0, G3)
sys.path.insert(0, HERE)
from PIL import Image  # noqa: E402

import tsfiles as T  # noqa: E402

BURA = "data/tilesets/secondary/bura_city"
REF = os.path.join(HERE, "ref")
KIND = "C"
DOOR = (8, 6)
PAL = 9
BLOCK = 0x0400
MB_NON_ANIMATED_DOOR = 0x60
LAYER_COVERED = 1
MARQUEE = range(1, 9)
LIBRARY_WARP = 10                   # Bura's eleventh warp; the library's two door warps point here
SIGN_FROM, SIGN_TO = (9, 11), (16, 11)


def snapshot():
    """the set and the map as they were before the first install"""
    os.makedirs(REF, exist_ok=True)
    pairs = [(T.p(BURA, f), os.path.join(REF, "bura_" + f)) for f in ("tiles.png", "metatiles.bin", "metatile_attributes.bin")]
    pairs += [(T.p("data/layouts/BuraCity/map.bin"), os.path.join(REF, "BuraCity_map.bin")),
              (T.p("data/maps/BuraCity/map.json"), os.path.join(REF, "BuraCity_map.json"))]
    for src, dst in pairs:
        if not os.path.exists(dst):
            shutil.copy(src, dst)


def ref_tiles():
    im = Image.open(os.path.join(REF, "bura_tiles.png"))
    px = im.load()
    n = im.width // 8 * (im.height // 8)
    return [tuple(px[i % 16 * 8 + x, i // 16 * 8 + y] & 15 for y in range(8) for x in range(8)) for i in range(n)], im


def ref_metas():
    raw = open(os.path.join(REF, "bura_metatiles.bin"), "rb").read()
    return [tuple(struct.unpack("<8H", raw[i:i + 16])) for i in range(0, len(raw), 16)]


def ref_attrs():
    raw = open(os.path.join(REF, "bura_metatile_attributes.bin"), "rb").read()
    return list(struct.unpack("<%dH" % (len(raw) // 2), raw))


def ref_grid():
    w, h = 40, 34
    return w, h, list(struct.unpack("<%dH" % (w * h), open(os.path.join(REF, "BuraCity_map.bin"), "rb").read()[:w * h * 2]))


def build():
    import grand
    import outside2 as O
    snapshot()
    tiles, tiles_im = ref_tiles()
    metas, attrs = ref_metas(), ref_attrs()
    pal = T.read_pals(BURA)[PAL]
    w, h, raw = ref_grid()
    usual = {}
    for v in raw:
        usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    bits = lambda mid: usual[mid].most_common(1)[0][0] << 10 if mid in usual else 0

    # the map as the approved sheet draws it, before the building goes on
    O.BURA.cells = [[v & 0x3FF for v in raw[y * w:(y + 1) * w]] for y in range(h)]    # the map before the install
    scene_im, b, _, _ = O.scene(KIND, 2)          # scene() edits a copy; the same edits on ours below
    grid = [v & 0x3FF for v in raw]
    bx, by, W, H = O.place(KIND)
    foot = {(x, y) for x in range(bx, bx + W) for y in range(by, by + H)}
    for (tx, ty), rows in O.TREES:
        tc = {(tx + i, ty + j) for i in (0, 1) for j in range(rows)}
        if tc & foot:
            for x, y in tc:
                grid[y * w + x] = 0x001
    for y in range(h):
        for x in range(w):
            m = grid[y * w + x]
            below = grid[(y + 1) * w + x] if y + 1 < h else None
            if m in (0x1E4, 0x1E5) and below not in (0x1D4, 0x1D5):
                grid[y * w + x] = 0x1DC + (m - 0x1E4)
    for x, y in foot:
        if y >= 2:
            grid[y * w + x] = 0x001
    for y in range(7, 12):
        grid[y * w + 8] = 0x208 if y == 7 else 0x210
        grid[y * w + 9] = 0x20A if y == 7 else 0x212
    grid[12 * w + 8] = grid[12 * w + 9] = 0x211
    if grid[SIGN_FROM[1] * w + SIGN_FROM[0]] == 0x003:
        grid[SIGN_FROM[1] * w + SIGN_FROM[0]] = 0x001
    grid[SIGN_TO[1] * w + SIGN_TO[0]] = 0x003

    # tile slots: keep every tile a Bura block uses, the marquee's and the doors'
    used = {(e & 0x3FF) - 512 for m in metas for e in m if e & 0x3FF >= 512}
    reserved = set(MARQUEE) | set(range(496, 512)) | {0}
    slot = {}
    for i in sorted(used | set(MARQUEE)):
        if i < len(tiles):
            for v, fb in zip(T.flips(tiles[i]), T.FLIPBITS):
                slot.setdefault(v, (i, fb))
    free = [i for i in range(1, 496) if i not in used and i not in reserved]
    new_tiles = {}

    def tile(t):
        if t in slot:
            i, fb = slot[t]
            return 512 + i | fb
        i = free.pop(0)
        new_tiles[i] = t
        for v, fb in zip(T.flips(t), T.FLIPBITS):
            slot.setdefault(v, (i, fb))
        return 512 + i

    def quant(q):
        out = []
        for c in q:
            if c[3] == 0:
                out.append(0)
            else:
                assert c[:3] in pal[1:], ("colour outside palette 9", c)
                out.append(pal.index(c[:3], 1))
        return tuple(out)

    prim = T.read_metas("data/tilesets/primary/general")
    new_ids, cache = {}, {}
    metas, attrs = list(metas) + [(0,) * 8] * (512 - len(metas)), list(attrs) + [0] * (512 - len(attrs))
    taken = set()                                   # blocks either map on the set draws (Bura City, Route 309)
    for l in json.load(open(T.p("data/layouts/layouts.json")))["layouts"]:
        if l.get("secondary_tileset") == "gTileset_BuraCity":
            for f in ("blockdata_filepath", "border_filepath"):
                path = os.path.join(REF, "BuraCity_map.bin") if l["id"] == "LAYOUT_BURA_CITY" and f[0] == "b" else T.p(l[f])
                d = open(path, "rb").read()
                taken |= {v & 0x3FF for v in struct.unpack("<%dH" % (len(d) // 2), d)}
    spare = [0x200 + i for i in range(512) if 0x200 + i not in taken and not any(metas[i]) and not attrs[i]]
    for (x, y) in sorted(foot):
        cx, cy = x - bx, y - by
        cell = b.crop((cx * 16, cy * 16, cx * 16 + 16, cy * 16 + 16))
        qs = [tuple(cell.crop(((q & 1) * 8, (q >> 1) * 8, (q & 1) * 8 + 8, (q >> 1) * 8 + 8)).getdata()) for q in range(4)]
        ground = grid[y * w + x]
        if all(p[3] for q in qs for p in q):
            ents = [tile(quant(q)) | PAL << 12 for q in qs] + [0] * 4
        else:
            g = prim[ground] if ground < 512 else metas[ground - 512]
            assert not any(e & 0x3FF for e in g[4:]) or ground in (0x1DC, 0x1DD, 0x1D4, 0x1D5), hex(ground)
            top = [tile(quant(q)) | PAL << 12 if any(p[3] for p in q) else 0 for q in qs]
            ents = list(g[:4]) + top
            for k in range(4):                                 # the ground's own top layer, where the building leaves room
                if not top[k] and g[4 + k] & 0x3FF:
                    ents[4 + k] = g[4 + k]
        attr = LAYER_COVERED << 12 | (MB_NON_ANIMATED_DOOR if (x, y) == DOOR else 0)
        k = (tuple(ents), attr)
        if k not in cache:
            cache[k] = spare.pop(0)
            metas[cache[k] - 512], attrs[cache[k] - 512] = tuple(ents), attr
        new_ids[(x, y)] = cache[k]
        grid[y * w + x] = cache[k]
    while metas and not any(metas[-1]) and not attrs[-1] and len(metas) > len(ref_metas()):
        metas.pop(), attrs.pop()
    cellbits = []
    for i, m in enumerate(grid):
        x, y = i % w, i // w
        if (x, y) in foot:
            cellbits.append(m | (0 if (x, y) == DOOR else BLOCK))
        elif m == raw[i] & 0x3FF:
            cellbits.append(raw[i])
        else:
            cellbits.append(m | bits(m))
    return dict(tiles=tiles, tiles_im=tiles_im, new_tiles=new_tiles, metas=metas, attrs=attrs, grid=cellbits, w=w, h=h,
                foot=foot, scene=scene_im, free=len(free), spare=len(spare), new_ids=new_ids, bx=bx, by=by, W=W, H=H)


def write(r):
    im = r["tiles_im"].copy()
    need = max(list(r["new_tiles"]) + [len(r["tiles"]) - 1]) + 1
    rows = (need + 15) // 16
    if rows * 8 > im.height:
        big = Image.new("P", (128, rows * 8), 0)
        big.putpalette(im.getpalette())
        big.paste(im, (0, 0))
        im = big
    px = im.load()
    for i, t in r["new_tiles"].items():
        for j in range(8):
            for k in range(8):
                px[i % 16 * 8 + k, i // 16 * 8 + j] = t[j * 8 + k]
    im.save(T.p(BURA, "tiles.png"))
    open(T.p(BURA, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in r["metas"]))
    open(T.p(BURA, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(r["attrs"]), *r["attrs"]))
    open(T.p("data/layouts/BuraCity/map.bin"), "wb").write(struct.pack("<%dH" % len(r["grid"]), *r["grid"]))
    m = json.load(open(os.path.join(REF, "BuraCity_map.json")))
    assert len(m["warp_events"]) == LIBRARY_WARP, len(m["warp_events"])
    m["warp_events"].append({"x": DOOR[0], "y": DOOR[1], "elevation": 0, "dest_map": "MAP_BURA_CITY_LIBRARY",
                             "dest_warp_id": "0"})
    sign = next(e for e in m["bg_events"] if e.get("script") == "BuraCity_EventScript_GymSign")
    assert (sign["x"], sign["y"]) == SIGN_FROM
    sign["x"], sign["y"] = SIGN_TO
    T.dump_json("data/maps/BuraCity/map.json", m)


def check():
    """render the corner back from the installed files and compare with the approved sheet's scene"""
    import outside2 as O
    import common as C
    r = build()
    w = r["w"]
    live = list(struct.unpack("<%dH" % (w * r["h"]), open(T.p("data/layouts/BuraCity/map.bin"), "rb").read()))
    assert live == r["grid"], "map.bin differs from a fresh build (edited since?)"
    x0, y0, x1, y1 = O.VIEW
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    fresh = C.Layout("BuraCity").ts                # read again, from the files just written
    for y in range(y0, y1):
        for x in range(x0, x1):
            im.alpha_composite(fresh.metatile(live[y * w + x] & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    a, b = im.load(), r["scene"].load()
    diff = sum(1 for y in range(im.height) for x in range(im.width) if a[x, y][:3] != b[x, y][:3])
    os.makedirs(os.path.join(HERE, "mockups", "installed"), exist_ok=True)
    im.resize((im.width * 3, im.height * 3), Image.NEAREST).save(os.path.join(HERE, "mockups", "installed", "BuraCity_outside.png"))
    print("BuraCity corner rendered back from the files: %d px differ from the approved scene" % diff)
    return diff


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(1 if check() else 0)
    r = build()
    write(r)
    print("gTileset_BuraCity: %d new tiles (%d slots left), %d new blocks (%d spare ids left); door block 0x%X" % (
        len(r["new_tiles"]), r["free"], len(set(r["new_ids"].values())), r["spare"], r["new_ids"][DOOR]))
