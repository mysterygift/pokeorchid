"""Put the ranch that ranch_map.py draws (layout B, the farmyard) into gTileset_PinestampRanch, and lay out its two maps.

PinestampRanch is the ranch before there's a paddock and PinestampRanch_Paddock the one after. src/ranch.c copies the second over the first.
The rest of the farmyard (the buildings of phases 10 to 12) is layout_b(t, "full"): their blocks are in the tileset already, and in kit.json.

Once the owner has edited the tileset or a map in Porymap, what's in data/ is the source: don't run --install again.

usage (.venv/bin/python -B dev_scripts/pinestamp_allotments/install_ranch.py ...; close Porymap first):
  (nothing)    pack it and check it, and write nothing
  --install    the tileset, the two layouts and kit.json
  --render     draw the installed maps
"""
import json, os, re, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ranch_map as R
from world import KIT, ROOT, Image, tsio

NAME, REL, W, H = "PinestampRanch", "pinestamp_ranch", 48, 42
LAYOUTS = {"open": NAME, "first": NAME + "_Paddock"}
SOLID = {0x1d4, 0x1d5, 0x1dc, 0x1dd, 0x1e4, 0x1e5, 0x003, 0x00d, 0x00e, 0x015, 0x0e0}
D = os.path.join(ROOT, "data/tilesets/secondary", REL)


def blocks(t, w):
    """each cell with its collision and elevation"""
    kind = {}
    for n, rows in t.kit.items():
        for r in rows:
            for c in r:
                m, coll, elev = c.split("/"); kind.setdefault(int(m, 16), set()).add((int(coll), int(elev)))
    out = {}
    for (x, y), m in w.g.items():
        if m > 511:
            assert len(kind[m]) == 1, (hex(m), kind[m]); coll, elev = next(iter(kind[m]))
        else:
            coll, elev = (1, 0) if m in SOLID else (0, 3)
        out[x, y] = m | coll << 10 | elev << 12
    for y in range(H):                                                      # only the road leads off the map
        if y not in (15, 16):
            for x in (0, W - 1):
                out[x, y] = out[x, y] & 1023 | 1 << 10
    return out


def reach(g, start):
    seen, todo = set(), [start]
    while todo:
        c = todo.pop()
        if c in seen or c not in g or g[c] & 0xC00:
            continue
        seen.add(c); todo += [(c[0] + a, c[1] + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))]
    return seen


def numbers(name, text):
    """the coordinates in one table of src/data/ranch.h"""
    return [tuple(map(int, m)) for m in re.findall(r"\{\s*(\d+),\s*(\d+)(?:,\s*(\d+),\s*(\d+))?", text[text.index(name):].split("};")[0]) for m in [[v for v in m if v]]]


def check(t, maps):
    farm = tsio.Tileset("secondary/pinestamp_allotments"); src = open(os.path.join(ROOT, "src/data/ranch.h")).read()
    for m in R.farm_blocks():                                               # the farm's edge, drawn with the ranch's tileset
        assert tuple(t.s.metatiles[m - 512]) == tuple(farm.metatiles[m - 512]), hex(m)
        for e in farm.metatiles[m - 512]:
            if e & 1023 > 511:
                assert t.s.tiles[(e & 1023) - 512] == farm.tiles[(e & 1023) - 512]
                assert e >> 12 != R.BARN_PAL, "palette %d" % R.BARN_PAL
    for s, g in maps.items():                                               # and the ranch's, drawn with the farm's
        for x in range(W - 8, W):
            for y in range(H):
                m = g[x, y] & 1023
                assert m < 512 or x < W - 7 or tuple(t.s.metatiles[m - 512]) == tuple(farm.metatiles[m - 512]), (s, x, y, hex(m))
        r = reach(g, (W - 1, 15)); out = {(x, y) for x, y in r if x in (0, W - 1) or y in (0, H - 1)}
        assert out == {(W - 1, 15), (W - 1, 16)}, out
        print(s, len(r), "cells to walk on, x %d to %d, y %d to %d" % (min(x for x, y in r), max(x for x, y in r), min(y for x, y in r), max(y for x, y in r)))
        assert (35, 17) in r, "Deng"
    r = reach(maps["first"], (W - 1, 15))
    for c in [(o["x"], o["y"]) for o in json.load(open(os.path.join(ROOT, "data/maps/PinestampRanch/map.json")))["object_events"][1:]]:
        assert c in r and 27 <= c[0] <= 40 and 20 <= c[1] <= 30, ("spot", c)
    for x0, y0, x1, y1 in numbers("sPlaces", src):
        near = {(x + a, y + b) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))}
        ok = [s for s, g in maps.items() if near & reach(g, (W - 1, 15)) and any(g[x, y] & 0xC00 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1))]
        print("  place", (x0, y0, x1, y1), ok); assert ok


def picture(g, pair):
    im = Image.new("RGB", (W * 16, H * 16))
    for (x, y), v in g.items():
        pair.render_meta(im, v & 1023, x * 16, y * 16)
    return im


def write(t, maps):
    s = t.s; shutil.rmtree(D, ignore_errors=True); os.makedirs(D + "/palettes")
    im = Image.new("P", (128, 256), 0); im.putpalette([v for i in range(16) for v in (i * 17,) * 3]); dot = im.load()
    for n, tile in enumerate(s.tiles[:512]):
        for y in range(8):
            for x in range(8):
                dot[n % 16 * 8 + x, n // 16 * 8 + y] = tile[y][x]
    im.save(D + "/tiles.png", bits=4)
    meta = [tuple(m) for m in s.metatiles] + [(0,) * 8] * (512 - len(s.metatiles)); attrs = list(s.attrs) + [0] * (512 - len(s.attrs))
    open(D + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in meta for e in m)))
    open(D + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *attrs))
    for n in range(16):
        p = list(s.pals[n]); assert len(p) == 16, (n, len(p))
        open(D + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in p))
    for stage, g in maps.items():
        d = os.path.join(ROOT, "data/layouts", LAYOUTS[stage]); os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % (W * H), *(g[x, y] for y in range(H) for x in range(W))))
        shutil.copy(os.path.join(ROOT, "data/layouts/PinestampAllotments/border.bin"), d)
    path = os.path.join(ROOT, "data/layouts/layouts.json"); text = open(path).read(); have = json.loads(text)
    for n, i in ((NAME, "LAYOUT_PINESTAMP_RANCH"), (NAME + "_Paddock", "LAYOUT_PINESTAMP_RANCH_PADDOCK")):
        if i not in {x.get("id") for x in have["layouts"]}:
            have["layouts"].append({"id": i, "name": n + "_Layout", "width": W, "height": H, "primary_tileset": "gTileset_General", "secondary_tileset": "gTileset_" + NAME,
                                    "border_filepath": "data/layouts/%s/border.bin" % n, "blockdata_filepath": "data/layouts/%s/map.bin" % n, "layout_version": "emerald"})
    open(path, "w").write(json.dumps(have, indent=2, ensure_ascii=False) + ("\n" if text.endswith("\n") else ""))
    path = os.path.join(ROOT, "dev_scripts/pinestamp_tileset/kit.json"); kit = json.load(open(path))
    kit[REL] = {"tiles": 495 - len(t.free), "metatiles": 511 - len(t.gaps), "prefabs": t.kit, "crops": {}}
    open(path, "w").write(json.dumps(kit, indent=1))
    print("written")


if __name__ == "__main__":
    t = R.Ranch()
    maps = {s: blocks(t, R.layout_b(t, s)) for s in LAYOUTS}
    check(t, maps)
    if "--install" in sys.argv:
        write(t, maps)
    if "--render" in sys.argv:
        pair = tsio.Pair("primary/general", "secondary/" + REL)
        for s, n in LAYOUTS.items():
            v = struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, "data/layouts", n, "map.bin"), "rb").read())
            im = picture({(i % W, i // W): e for i, e in enumerate(v)}, pair)
            assert im.tobytes() == picture(maps[s], t.pair).tobytes(), n
            im.save(os.path.join(sys.argv[-1], n + ".png")); print(n)
