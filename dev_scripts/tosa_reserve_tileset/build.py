"""gTileset_TosaReserve: the outdoor secondary for the Tosa Reserve maps (pairs with gTileset_General).

What is in it, by metatile id:
  same ids as gTileset_TosaPort
    border pieces    every TosaPort metatile within view across a Reserve map's connections (Tosa Port, Bura,
                     Senoko, Timah, Moongrove, Challenger Gate). The game draws a neighbour's edge with the
                     current map's tileset, so these keep TosaPort's ids, tile slots and palettes.
    0x3D8-0x3EB      wooden viewpoint platform (dev_scripts/station_gatehouse): 0x3D8-0x3E1 deck,
                     0x3E2-0x3E6 front on grass, 0x3E7-0x3EB front on rock
    route gatehouse  both versions, north-south and east-west (checkpoint_ns / checkpoint_ew in
                     dev_scripts/station_gatehouse/kit.json); prefabs.py there makes the Porymap prefabs
  new here
    0x2E0-0x2E2, 0x2E8-0x2EA, 0x2F0 / 0x2F2   field nurse's tent, from gTileset_Slateport 0x270-0x27C
    0x2F1                                     the nurse's crate (Slateport 0x33F), now on grass
    0x2E4-0x2E7, 0x2EC-0x2EE                  canopy tops of General's 2-wide tree over pond, pond banks,
                                              pale grass and rock
    0x300-0x334, 0x350-0x36C, 0x3A8-0x3C9     nature reserve props: footbridges, logs, benches, shelter, pond plants...
                                              added by install_props.py (ids in props_kit.json), not by this script
    0x202-0x205, 0x230-0x239, 0x2B5-0x2C6      mossy rocks, hop stones, lapped sea rock, Arcanine statue: install_shrines.py
Everything else is blank, for new Reserve art. Palettes 6-9, 11 and 12 are TosaPort's; 10 is this tileset's own.

usage (.venv/bin/python dev_scripts/tosa_reserve_tileset/build.py ...):
  --build [--force]   write data/tilesets/secondary/tosa_reserve (--force: overwrite, losing Porymap edits;
                      then run install_props.py and install_shrines.py --install, or maps lose them)
  --maps              point the Reserve layouts at it, remapping the Slateport tent (safe to repeat)
  --check             list border pieces a Reserve map can see that the tileset lacks (after editing a city)
"""
import glob, json, os, re, shutil, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts/rail_tileset"))
import tsio  # noqa: E402

P = lambda *a: os.path.join(ROOT, *a)  # noqa: E731
DST = P("data/tilesets/secondary/tosa_reserve")
SRC = P("data/tilesets/secondary/tosa_port")
NAME = "gTileset_TosaReserve"
LOOKOUT = range(0x3D8, 0x3EC)
KIT = P("dev_scripts/station_gatehouse/kit.json")
GRASS = 0x001
OWN_PAL = 10
TENT = {0x270: 0x2E0, 0x271: 0x2E1, 0x272: 0x2E2, 0x278: 0x2E8, 0x279: 0x2E9, 0x27A: 0x2EA,
        0x27B: 0x2F0, 0x27C: 0x2F2, 0x33F: 0x2F1}        # Slateport id -> id here
CRATE = 0x33F
# (ground metatile, canopy half 0 left / 1 right) -> id here
TIPS = {(0x0A1, 0): 0x2E4, (0x0A1, 1): 0x2E5, (0x1D9, 0): 0x2E6, (0x1D9, 1): 0x2E7,
        (0x0B8, 0): 0x2EC, (0x0BA, 1): 0x2ED, (0x16F, 0): 0x2EE}
CANOPY = {0x1D4: 0, 0x1D6: 0, 0x1D5: 1, 0x1D7: 1}
CANOPY_TOP = (0x1CE, 0x1CF)                               # General pieces whose top layer is the canopy top


def layouts():
    return {l["id"]: l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if "id" in l}


def cells(l):
    n = l["width"] * l["height"]
    return list(struct.unpack("<%dH" % n, open(P(l["blockdata_filepath"]), "rb").read()[:n * 2]))


def is_reserve(l):
    return "TosaReserve" in l.get("name", "")


def border_ids():
    """TosaPort metatiles the camera can reach in a Reserve map's neighbours: {id: {(reserve, neighbour)}}."""
    L = layouts()
    maps = {}
    for f in glob.glob(P("data/maps/*/map.json")):
        j = json.load(open(f)); maps[j["id"]] = j
    out = {}
    for k, j in maps.items():
        a = L.get(j["layout"])
        if not a or not is_reserve(a):
            continue
        for c in j.get("connections") or []:
            l = L[maps[c["map"]]["layout"]]
            if l["secondary_tileset"] != "gTileset_TosaPort":
                continue
            w, h, d, o, g = l["width"], l["height"], c["direction"], c["offset"], cells(l)
            if d in ("up", "down"):
                xs = range(max(0, -o - 8), min(w, a["width"] - o + 8)); ys = range(h - 7, h) if d == "up" else range(7)
            else:
                ys = range(max(0, -o - 7), min(h, a["height"] - o + 7)); xs = range(w - 8, w) if d == "left" else range(8)
            for y in ys:
                for x in xs:
                    m = g[y * w + x] & 0x3FF
                    if m >= 512:
                        out.setdefault(m, set()).add((k, c["map"]))
    return out


def gatehouse_ids():
    kit = json.load(open(KIT))["tosa"]
    return {v & 0x3FF for k in ("checkpoint_ns", "checkpoint_ew") for row in kit[k]["rows"] for v in row
            if v is not None and v & 0x3FF >= 512}


def build(force):
    if os.path.exists(DST) and not force:
        sys.exit("%s exists; --force overwrites it (and any Porymap edits)" % os.path.relpath(DST, ROOT))
    port = tsio.Pair("primary/general", "secondary/tosa_port")
    slate = tsio.Pair("primary/general", "secondary/slateport")
    for n in (7, 9):
        assert port.s.pals[n] == slate.s.pals[n], n        # the tent and crate keep their colours
    keep = sorted(set(border_ids()) | set(LOOKOUT) | gatehouse_ids())
    meta, attrs, tiles = [[0] * 8 for _ in range(512)], [0] * 512, {}
    for m in keep:
        meta[m - 512] = list(port.meta(m)); attrs[m - 512] = port.attr(m)
        assert all(e >> 12 != OWN_PAL for e in meta[m - 512] if e & 0x3FF)
        for e in meta[m - 512]:
            if e & 0x3FF >= 512:
                tiles[e & 0x3FF] = port.tile(e & 0x3FF)
    free = (t for t in range(513, 1024) if t not in tiles)
    index = {}

    def variants(t):
        h = [r[::-1] for r in t]
        return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]

    def put(t, pal):
        for v, f in variants(t):
            k = tuple(map(tuple, v))
            if k in index:
                return index[k] | f | pal << 12
        n = next(free)
        tiles[n] = t; index[tuple(map(tuple, t))] = n
        return n | pal << 12

    def place(dst, ents, attr):
        assert dst not in keep and not any(meta[dst - 512]), hex(dst)
        meta[dst - 512] = ents; attrs[dst - 512] = attr

    grass = list(port.meta(GRASS)[:4])
    for s, d in TENT.items():
        ents = [e if e & 0x3FF < 512 else put(slate.tile(e & 0x3FF), e >> 12) ^ (e & 3 << 10) for e in slate.meta(s)] \
            if s != CRATE else grass + [put(slate.tile(e & 0x3FF), e >> 12) ^ (e & 3 << 10) for e in slate.meta(s)[4:]]
        place(d, ents, slate.attr(s) & 0xF000)             # drop Slateport's sand behaviour under the poles

    own = [(0, 0, 0)]
    for (g, half), d in TIPS.items():
        bottom, top = list(port.meta(g)[:4]), list(port.meta(g)[4:])
        if any(top):                                       # two layers of ground: flatten into the bottom one
            im = Image.new("RGB", (16, 16)); port.render_meta(im, g, 0, 0); px = im.load()
            for y in range(16):
                for x in range(16):
                    if px[x, y] not in own[1:]:
                        own.append(px[x, y])
            ix = [[own.index(px[x, y], 1) for x in range(16)] for y in range(16)]
            bottom = [put([r[qx:qx + 8] for r in ix[qy:qy + 8]], OWN_PAL) for qy in (0, 8) for qx in (0, 8)]
        # layer type NORMAL, so the canopy top draws over sprites; the ground keeps its behaviour
        place(d, bottom + list(port.meta(CANOPY_TOP[half])[4:]), port.attr(g) & 0x0FFF)
    assert len(own) <= 16, len(own)

    if os.path.exists(DST):
        shutil.rmtree(DST)
    shutil.copytree(os.path.join(SRC, "palettes"), os.path.join(DST, "palettes"))
    own += [(0, 0, 0)] * (16 - len(own))
    pal = os.path.join(DST, "palettes", "%02d" % OWN_PAL)
    open(pal + ".pal", "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in own))
    if os.path.exists(pal + ".pla"):
        os.remove(pal + ".pla")                            # TosaPort's lit-window list for the palette replaced
    src = Image.open(os.path.join(SRC, "tiles.png"))
    img = Image.new("P", src.size, 0); img.putpalette(src.getpalette()); px = img.load()
    for n, t in tiles.items():
        for y in range(8):
            for x in range(8):
                px[(n - 512) % 16 * 8 + x, (n - 512) // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(DST, "tiles.png"), bits=4)
    open(os.path.join(DST, "metatiles.bin"), "wb").write(struct.pack("<4096H", *(e for m in meta for e in m)))
    open(os.path.join(DST, "metatile_attributes.bin"), "wb").write(struct.pack("<512H", *attrs))
    print("metatiles used %d, tiles used %d of 512, own palette colours %d"
          % (sum(map(any, meta)), len(tiles) + 1, len(set(own)) - 1))


def switch_maps():
    path = P("data/layouts/layouts.json"); text = open(path).read()
    for l in layouts().values():
        if not is_reserve(l):
            continue
        old, c, w = l["secondary_tileset"], cells(l), l["width"]
        if old != NAME:
            blk = re.search(r'"id": "%s",.*?"secondary_tileset": "(\w+)"' % l["id"], text, re.S)
            text = text[:blk.start(1)] + NAME + text[blk.end(1):]
        tent = old != NAME and any(v & 0x3FF in TENT for v in c)
        done = {"tent": 0, "tops": 0, "unknown": 0}
        for i, v in enumerate(c):
            m, hi = v & 0x3FF, v & ~0x3FF
            below = CANOPY.get(c[i + w] & 0x3FF) if i + w < len(c) else None
            if tent and m in TENT:
                c[i] = hi | TENT[m]; done["tent"] += 1
            elif (m, below) in TIPS:
                c[i] = hi | TIPS[m, below]; done["tops"] += 1
        known = struct.unpack("<4096H", open(os.path.join(DST, "metatiles.bin"), "rb").read())
        done["unknown"] = sum(v & 0x3FF >= 512 and not any(known[((v & 0x3FF) - 512) * 8:][:8]) for v in c)
        open(P(l["blockdata_filepath"]), "wb").write(struct.pack("<%dH" % len(c), *c))
        print(l["name"], old, "->", NAME, done)
    open(path, "w").write(text)


def check():
    raw = struct.unpack("<4096H", open(os.path.join(DST, "metatiles.bin"), "rb").read())
    port = tsio.Tileset("secondary/tosa_port")
    bad = {m: w for m, w in border_ids().items() if tuple(raw[(m - 512) * 8:][:8]) != port.metatiles[m - 512]}
    for m, w in sorted(bad.items()):
        print("0x%03X missing or different:" % m, ", ".join("%s from %s" % (b, a) for a, b in sorted(w)))
    print("%d border pieces, %d missing" % (len(border_ids()), len(bad)))


if __name__ == "__main__":
    if "--build" in sys.argv:
        build("--force" in sys.argv)
    if "--maps" in sys.argv:
        switch_maps()
    if "--check" in sys.argv:
        check()
    if len(sys.argv) == 1:
        print(__doc__)
