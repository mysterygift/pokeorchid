#!/usr/bin/env python3
"""Z2: install the filter hall lockers V2 (and the crate in front) that the owner picked from lockers_sheet.png. The art comes from
lockers.pack(2), the code that drew the sheet; nothing is redrawn here.

Changes gTileset_DesalinationInside only: new tiles into free slots of its tiles.png, and metatiles 0x228-0x22C in place (attributes
kept). The floor shadow sits inside those five cells, so no floor metatile, map cell or palette changes.

    .venv/bin/python dev_scripts/z2_fixes/art/props/install_lockers.py            dry run: what it would change
    .venv/bin/python dev_scripts/z2_fixes/art/props/install_lockers.py --write    writes (refuses if the art has changed or it ran)
    .venv/bin/python dev_scripts/z2_fixes/art/props/install_lockers.py --check    renders the Filter Hall from disk against the V2 render
"""
import hashlib, os, struct, sys
from PIL import Image, ImageChops

sys.dont_write_bytecode = True
from props import flips, render_map, ts, HERE  # noqa: E402
import lockers  # noqa: E402

NAME = "gTileset_DesalinationInside"
IDS = [0x228, 0x229, 0x22A, 0x22B, 0x22C]
SOURCE = [0x228, 0x229, 0x22A, 0x22B, 0x22C, lockers.FLOOR_META]        # what the mockup was drawn from
LAYOUT = "LAYOUT_DESALINATION_PLANT_FILTER_HALL"
EXPECTED = os.path.join(HERE, "lockers_v2_filter_hall.png")             # the V2 render of the whole hall, made before writing
FINGERPRINT = "34617cfaec488207167f942bb9edc5de33dd39a53a6e3d664f254a5889fd9ea5"


def fingerprint(pair):
    """the old art: the six metatiles' entries, every tile they draw, and the palettes"""
    h = hashlib.sha256()
    for m in SOURCE:
        e = pair.meta(m)
        h.update(struct.pack("<8H", *e))
        for x in e:
            h.update(bytes(v for r in pair.tile(x & 0x3FF) for v in r))
    for p in range(13):
        h.update(repr(pair.pal(p)).encode())
    return h.hexdigest()


def hall(pk=None):
    lay = ts.layout(LAYOUT)
    return render_map(lay, 0, 0, lay["width"], lay["height"], pk, pair=None if pk else ts.Pair(lay["primary_tileset"], NAME))


def plan(pk):
    """slots for the new tiles and the 8 entries of each metatile"""
    pair, tiles_path = pk.pair, ts.REG[NAME]["tiles"]
    free = ts.free_slots(tiles_path)[0]
    existing = {}
    for slot, t in enumerate(pair.s.tiles):
        for key, hf, vf in flips(t):
            existing.setdefault(key, (slot, hf, vf))
    reserved = set()
    for ents in pk.out.values():
        for e in ents:
            if e[0] != "raw" and e[4] == "old":
                for key, hf, vf in flips(e[0]):
                    if key in existing:
                        reserved.add(existing[key][0])
                        break
    free = [s for s in free if s not in reserved]
    blank = lambda s: all(v == 0 for r in pair.s.tiles[s] for v in r)
    free = [s for s in free if blank(s)] + [s for s in free if not blank(s)]    # empty slots first: unreferenced art may be someone's
    slot_of, writes, meta = {}, {}, {}
    for m in IDS:
        out = []
        for e in pk.out[m]:
            if e[0] == "raw":
                out.append(e[1])
                continue
            g, _, _, p, kind = e
            if kind == "blank":
                out.append(0)
                continue
            if kind == "old":
                for key, hf, vf in flips(g):          # key = g flipped by (hf, vf)
                    if key in existing:
                        s, h2, v2 = existing[key]     # key = tile[s] flipped by (h2, v2), so g = tile[s] flipped by both
                        out.append((512 + s) | (hf ^ h2) << 10 | (vf ^ v2) << 11 | p << 12)
                        break
                continue
            canon = min(k for k, _, _ in flips(g))
            if canon not in slot_of:
                slot_of[canon] = free.pop(0)
                writes[slot_of[canon]] = canon
            hf, vf = next((h, v) for k, h, v in flips(g) if k == canon)
            out.append((512 + slot_of[canon]) | hf << 10 | vf << 11 | p << 12)
        meta[m] = out
    return writes, meta


def write(writes, meta):
    r = ts.REG[NAME]
    png = os.path.join(ts.ROOT, r["tiles"])
    im = Image.open(png)
    pal, w = im.getpalette(), im.width // 8
    px = im.load()
    for s, g in writes.items():
        for y in range(8):
            for x in range(8):
                px[(s % w) * 8 + x, (s // w) * 8 + y] = g[y][x]
    im.putpalette(pal)
    im.save(png, bits=4)
    mb = os.path.join(ts.ROOT, r["meta"])
    raw = bytearray(open(mb, "rb").read())
    for m, e in meta.items():
        struct.pack_into("<8H", raw, (m - 512) * 16, *e)
    open(mb, "wb").write(raw)


def check():
    want = Image.open(EXPECTED).convert("RGB")
    got = hall().convert("RGB")
    diff = ImageChops.difference(want, got).convert("L").point(lambda v: 255 if v else 0)
    n = diff.histogram()[255]
    print("--check: %d pixels differ between the Filter Hall on disk and the V2 render (%dx%d)" % (n, got.width, got.height))
    return n


def main(args):
    if "--check" in args:
        sys.exit(1 if check() else 0)
    pair = ts.Pair("gTileset_General", NAME)
    fp = fingerprint(pair)
    if "--fingerprint" in args:
        print(fp)
        return
    if fp != FINGERPRINT:
        if os.path.exists(EXPECTED) and check() == 0:
            sys.exit("refusing: the lockers V2 are already installed")
        sys.exit("refusing: gTileset_DesalinationInside's lockers, crate or floor are not the art the mockup was drawn from "
                 "(fingerprint %s); redraw the mockup from the files as they stand" % fp[:12])
    pk = lockers.pack(2)
    assert not pk.clashes, pk.clashes
    assert ts.find(NAME, set(IDS)) and all(h[0] == LAYOUT for h in ts.find(NAME, set(IDS))), "lockers placed outside the Filter Hall"
    writes, meta = plan(pk)
    for m in IDS:
        print("0x%03X: %s -> %s" % (m, " ".join("%04x" % e for e in pair.meta(m)), " ".join("%04x" % e for e in meta[m])))
    print("new tiles: %d, into slots %s" % (len(writes), ", ".join(str(s) for s in sorted(writes))))
    print("palettes used: %s; clashes: %d; palettes, attributes, other metatiles and map.bin unchanged" % (sorted(pk.pals), len(pk.clashes)))
    if "--write" not in args:
        print("dry run: nothing written (pass --write)")
        return
    hall(pk).save(EXPECTED)                       # the V2 render from the untouched files, for --check
    write(writes, meta)
    print("written: %s, %s" % (ts.REG[NAME]["tiles"], ts.REG[NAME]["meta"]))
    check()


if __name__ == "__main__":
    main(sys.argv[1:])
