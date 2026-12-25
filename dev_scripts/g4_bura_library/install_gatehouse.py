"""Install G4's gatehouse across the East Tosa Reserve / Bura City join, as drawn in gatehouse2.py (mockups/11_gatehouse_split.png),
approved by the owner on 25 Dec 2026 ("Build it").

  * 32 shared block ids: drawn by no map on either tileset, named in no kit (tosa_reserve_tileset/props_kit.json,
    tosa_maps/kit_blocks.json, station_gatehouse/kit.json) and blank in both. Each map draws the other's half with its own
    tileset, so every piece of the building has the same id, and the same picture, in both.
      gTileset_TosaReserve  the 32 blocks copied from the route gatehouse it already has (0x277-0x2BB): no new tiles.
      gTileset_BuraCity     the same 32 blocks, their tiles copied in (48 new; 2 are there already, maybe flipped).
  * The cells of gatehouse2.plan() (33 in the Reserve, 29 in Bura), the kit's ids swapped for the shared ones, collision
    and elevation as the kit has them. They're applied to the live map.bin files, so other cells edited since stay.
  * Warps, appended: East Tosa Reserve 0 at (36, 76) (the back door, a south arrow) -> the gatehouse's 1; Bura City 11 at
    (20, 2) (the front door) -> the gatehouse's 0. BuraCity_EastTosaReserve_Gateway's 0 (4, 9) -> Bura 11 and 1 (4, 1) ->
    the Reserve 0. The connections stay; so does the treeline table in src/fieldmap.c.

Run once. It refuses to run again (the Reserve's warp would already be there).

    .venv/bin/python -B dev_scripts/g4_bura_library/install_gatehouse.py           write
    .venv/bin/python -B dev_scripts/g4_bura_library/install_gatehouse.py --check   the cells, warps and pictures as installed
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
import tsfiles as T  # noqa
from PIL import Image  # noqa
import gatehouse2 as G  # noqa

RES, BURA = "data/tilesets/secondary/tosa_reserve", "data/tilesets/secondary/bura_city"
KITS = ["dev_scripts/tosa_reserve_tileset/props_kit.json", "dev_scripts/tosa_maps/kit_blocks.json",
        "dev_scripts/station_gatehouse/kit.json"]
MARQUEE = range(1, 9)                         # Bura's animated marquee tiles (install_outside.py)
REAR, DOOR = (36, 76), (20, 2)
GATE = "data/maps/BuraCity_EastTosaReserve_Gateway/map.json"
IDS_JSON = os.path.join(HERE, "gatehouse_ids.json")


def kit_ids():
    return sorted({v & 0x3FF for row in G.KIT["rows"] for v in row if v is not None and v & 0x3FF >= 512})


def drawn(sec):
    s = set()
    for l in json.load(open(T.p("data/layouts/layouts.json")))["layouts"]:
        if l.get("secondary_tileset") == sec:
            for f in ("blockdata_filepath", "border_filepath"):
                if os.path.exists(T.p(l[f])):
                    d = open(T.p(l[f]), "rb").read()
                    s |= {v & 0x3FF for v in struct.unpack("<%dH" % (len(d) // 2), d)}
    return s


def in_kits():
    s = set()

    def walk(o):
        if isinstance(o, dict):
            [walk(v) for v in o.values()]
        elif isinstance(o, list):
            [walk(v) for v in o]
        elif isinstance(o, int):
            s.add(o & 0x3FF)
    for f in KITS:
        walk(json.load(open(T.p(f))))
    return s


def pad(metas, attrs):
    return list(metas) + [(0,) * 8] * (512 - len(metas)), list(attrs) + [0] * (512 - len(attrs))


def build():
    rm, ra = pad(T.read_metas(RES), T.read_attrs(RES))
    bm, ba = pad(T.read_metas(BURA), T.read_attrs(BURA))
    rt, bt = T.read_tiles(RES), T.read_tiles(BURA)
    taken = drawn("gTileset_TosaReserve") | drawn("gTileset_BuraCity") | in_kits()
    blank = lambda m, a, i: not any(m[i - 512]) and not a[i - 512]
    free_ids = [i for i in range(512, 1024) if i not in taken and blank(rm, ra, i) and blank(bm, ba, i)]
    kids = kit_ids()
    assert len(free_ids) >= len(kids), (len(free_ids), len(kids))
    sid = dict(zip(kids, free_ids))

    # Bura's tile slots, as install_outside.py counts them
    used = {(e & 0x3FF) - 512 for m in bm for e in m if e & 0x3FF >= 512}
    reserved = set(MARQUEE) | set(range(496, 512)) | {0}
    slot = {}
    for i in sorted(used | set(MARQUEE)):
        if i < len(bt):
            for v, fb in zip(T.flips(bt[i]), T.FLIPBITS):
                slot.setdefault(v, (i, fb))
    free = [i for i in range(1, 496) if i not in used and i not in reserved]
    new_tiles = {}

    def tile(t):
        if t not in slot:
            i = free.pop(0)
            new_tiles[i] = t
            for v, fb in zip(T.flips(t), T.FLIPBITS):
                slot.setdefault(v, (i, fb))
        return slot[t]

    for k, s in sid.items():
        ents = rm[k - 512]
        rm[s - 512], ra[s - 512] = ents, ra[k - 512]
        out = []
        for e in ents:
            t = e & 0x3FF
            if t < 512:
                out.append(e)
                continue
            i, fb = tile(rt[t - 512])
            out.append((512 + i) | ((e & 0xC00) ^ fb) | (e & 0xF000))
        bm[s - 512], ba[s - 512] = tuple(out), ra[k - 512]

    R, B, rg, bg, rch, bch = G.plan()

    def swap(v):
        return sid[v & 0x3FF] | (v & ~0x3FF) if (v & 0x3FF) in sid else v
    rcells = {xy: (a, swap(b)) for xy, (a, b, why) in rch.items()}
    bcells = {xy: (a, swap(b)) for xy, (a, b, why) in bch.items()}
    return dict(rm=rm, ra=ra, bm=bm, ba=ba, bt=bt, new_tiles=new_tiles, free=len(free), sid=sid,
                rcells=rcells, bcells=bcells, spare=len(free_ids) - len(kids), R=R, B=B)


def write_cells(name, w, cells):
    path = T.p("data/layouts/%s/map.bin" % name)
    d = list(struct.unpack("<%dH" % (len(open(path, "rb").read()) // 2), open(path, "rb").read()))
    for (x, y), (was, now) in cells.items():
        assert d[y * w + x] == was, (name, x, y, hex(d[y * w + x]), hex(was))
        d[y * w + x] = now
    open(path, "wb").write(struct.pack("<%dH" % len(d), *d))


def write_tiles(new_tiles):
    im = Image.open(T.p(BURA, "tiles.png"))
    need = max(list(new_tiles) + [im.width // 8 * (im.height // 8) - 1]) + 1
    rows = (need + 15) // 16
    if rows * 8 > im.height:
        big = Image.new("P", (128, rows * 8), 0)
        big.putpalette(im.getpalette())
        big.paste(im, (0, 0))
        im = big
    px = im.load()
    for i, t in new_tiles.items():
        for j in range(8):
            for k in range(8):
                px[i % 16 * 8 + k, i // 16 * 8 + j] = t[j * 8 + k]
    im.save(T.p(BURA, "tiles.png"))


def write_set(d, metas, attrs):
    last = max(i for i, m in enumerate(metas) if any(m) or attrs[i]) + 1
    open(T.p(d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in metas[:last]))
    open(T.p(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % last, *attrs[:last]))


def install():
    res = json.load(open(T.p("data/maps/EastTosaReserve/map.json")))
    assert not any((w["x"], w["y"]) == REAR for w in res["warp_events"]), "already installed"
    r = build()
    write_tiles(r["new_tiles"])
    write_set(RES, r["rm"], r["ra"])
    write_set(BURA, r["bm"], r["ba"])
    write_cells("EastTosaReserve", r["R"].w, r["rcells"])
    write_cells("BuraCity", r["B"].w, r["bcells"])
    res["warp_events"].append({"x": REAR[0], "y": REAR[1], "elevation": 3,
                               "dest_map": "MAP_BURA_CITY_EAST_TOSA_RESERVE_GATEWAY", "dest_warp_id": "1"})
    reserve_warp = len(res["warp_events"]) - 1
    T.dump_json("data/maps/EastTosaReserve/map.json", res)
    bura = json.load(open(T.p("data/maps/BuraCity/map.json")))
    bura["warp_events"].append({"x": DOOR[0], "y": DOOR[1], "elevation": 0,
                                "dest_map": "MAP_BURA_CITY_EAST_TOSA_RESERVE_GATEWAY", "dest_warp_id": "0"})
    bura_warp = len(bura["warp_events"]) - 1
    T.dump_json("data/maps/BuraCity/map.json", bura)
    gate = json.load(open(T.p(GATE)))
    for w in gate["warp_events"]:
        if (w["x"], w["y"]) == (4, 9):
            w["dest_map"], w["dest_warp_id"] = "MAP_BURA_CITY", str(bura_warp)
        elif (w["x"], w["y"]) == (4, 1):
            w["dest_map"], w["dest_warp_id"] = "MAP_EAST_TOSA_RESERVE", str(reserve_warp)
    T.dump_json(GATE, gate)
    json.dump({"shared_ids": {hex(k): hex(v) for k, v in r["sid"].items()}, "reserve_warp": reserve_warp,
               "bura_warp": bura_warp, "rear": REAR, "door": DOOR,
               "reserve_cells": {"%d,%d" % xy: hex(v[1]) for xy, v in sorted(r["rcells"].items())},
               "bura_cells": {"%d,%d" % xy: hex(v[1]) for xy, v in sorted(r["bcells"].items())}},
              open(IDS_JSON, "w"), indent=1)
    print("shared ids %s-%s (%d spare left in both); gTileset_BuraCity: %d new tiles (%d slots left); "
          "Reserve %d cells, Bura %d cells; warps: Reserve %d, Bura %d" % (
              hex(min(r["sid"].values())), hex(max(r["sid"].values())), r["spare"], len(r["new_tiles"]), r["free"],
              len(r["rcells"]), len(r["bcells"]), reserve_warp, bura_warp))


def check():
    import common as C
    k = json.load(open(IDS_JSON))
    sid = {int(a, 16): int(b, 16) for a, b in k["shared_ids"].items()}
    R, B = C.Layout("EastTosaReserve"), C.Layout("BuraCity")
    bad = 0
    for kid, s in sid.items():                       # one picture per piece, in both tilesets
        want = R.ts.metatile(kid).tobytes()
        for ts, name in ((R.ts, "Reserve"), (B.ts, "Bura")):
            if ts.metatile(s).tobytes() != want:
                bad += 1
                print("  0x%X in %s differs from the gatehouse's 0x%X" % (s, name, kid))
    for L, cells in ((R, k["reserve_cells"]), (B, k["bura_cells"])):
        for xy, v in cells.items():
            x, y = map(int, xy.split(","))
            if L.cells[y][x] != int(v, 16):
                bad += 1
                print("  %s (%d, %d) is 0x%04X, not %s" % (L.l["id"], x, y, L.cells[y][x], v))
    ra, ba = T.read_attrs(RES), T.read_attrs(BURA)
    for kid, s in sid.items():
        if not (ra[s - 512] == ba[s - 512] == ra[kid - 512]):
            bad += 1
            print("  behaviour of 0x%X differs" % s)
    print("gatehouse as installed: %d problems (%d pieces in both tilesets, %d + %d cells)" % (
        bad, len(sid), len(k["reserve_cells"]), len(k["bura_cells"])))
    return bad


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(1 if check() else 0)
    install()
