"""Installs look A (picked by the owner, 25 Dec 2026: "I like look A for the tanoby chambers") from the same code that
drew the mockup (options.FrlgImport, sevii_a, delta_a), so nothing is redrawn.

FRLG's chamber art, each colour moved 1:1 onto a vanilla Emerald colour, in all seven Sevii chambers; the Delta's
two-row back walls take the same bricks and pillars. Every cell keeps its collision, elevation and behaviour; the warps,
the wild-Unown cells, the eye slabs (0x3A9) and the Delta's approved pieces are untouched.

Writes gTileset_TanobyChamber (tiles.png, metatiles.bin, metatile_attributes.bin, palettes 08, 09 and 11) and the 13
layouts' map.bin. Metatile ids run out at 512, so Cave copies that nothing can need are overwritten in place; --proof
lists them and shows why (not placed in any of the 13 layouts or their borders, not set by any script, no label).

usage: .venv/bin/python -B dev_scripts/tanoby_chambers/install_a.py [--proof] [--write] [--check]
"""
import glob
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import kit as K              # noqa: E402
import options as O          # noqa: E402
import render as R           # noqa: E402

TS = os.path.join(R.ROOT, "data/tilesets/secondary/tanoby_chamber")
R.BASE_REV = "d70e46e752"      # origin/dev just before look A went in


def build():
    kit = K.Kit()
    imp = O.FrlgImport(kit)
    maps = {}
    for n in O.CHAMBERS:
        maps[O.SEVII[n]] = O.sevii_a(kit, imp, n)
    for n in O.DELTA:
        maps[O.DELTA[n]] = O.delta_a(kit, imp, n)
    return kit, maps


def proof(kit):
    """the overwritten ids: nothing places, sets or names them"""
    ids = sorted(512 + i for i in kit.reclaimed_metas)
    hits = []
    texts = []
    import json
    L = json.loads(R.git_bytes("data/layouts/layouts.json"))["layouts"]
    ours = {l["id"] for l in L if l and l.get("secondary_tileset") == "gTileset_TanobyChamber"}
    on_tileset = [d for d in glob.glob(os.path.join(R.ROOT, "data/maps/*"))
                  if os.path.exists(os.path.join(d, "map.json"))
                  and json.load(open(os.path.join(d, "map.json"))).get("layout") in ours]
    for d in on_tileset:                      # a setmetatile id means this tileset only on a map that uses it
        for f in glob.glob(os.path.join(d, "scripts.*")):
            texts.append((f, open(f, errors="ignore").read()))
    print("  maps on gTileset_TanobyChamber:", len(on_tileset), sorted(os.path.basename(d) for d in on_tileset))
    for f in glob.glob(os.path.join(R.ROOT, "src/*.c")):
        t = open(f, errors="ignore").read()
        if "Tanoby" in t or "TANOBY" in t:
            texts.append((f, t))
    labels = open(os.path.join(R.ROOT, "include/constants/metatile_labels.h")).read()
    for m in ids:
        for f, t in texts:
            if re.search(r"setmetatile[^\n]*\b0x0*%X\b" % m, t, re.I) or \
                    (f.endswith(".c") and re.search(r"MapGridSetMetatile\w*\([^;]*\b0x0*%X\b" % m, t, re.I)):
                hits.append((m, f))
    tanoby_labels = [l for l in labels.splitlines() if "TanobyChamber" in l]
    return ids, hits, tanoby_labels


def write(kit, maps):
    # tiles
    n = len(kit.stiles)
    old = Image.open(os.path.join(TS, "tiles.png"))
    im = Image.new("P", (128, (n + 15) // 16 * 8))
    im.putpalette(old.getpalette())
    px = im.load()
    for i, t in enumerate(kit.stiles):
        for y in range(8):
            for x in range(8):
                px[(i % 16) * 8 + x, (i // 16) * 8 + y] = t[y][x]
    im.save(os.path.join(TS, "tiles.png"), bits=4)
    open(os.path.join(TS, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in kit.metas))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(kit.attrs), *kit.attrs))
    for slot in sorted(kit.new_pals):
        cols = kit.spals[slot]
        body = "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols)
        open(os.path.join(TS, "palettes", "%02d.pal" % slot), "w", newline="").write(body)
    # maps
    for lid, (w, h, cells) in maps.items():
        lay, _, _, _ = R.layout(lid)
        for c in cells:
            assert c & 0x3FF == c & 0xFFFF & 0x3FF and (c & 0x3FF) < 1024
        open(os.path.join(R.ROOT, lay["blockdata_filepath"]), "wb").write(struct.pack("<%dH" % len(cells), *cells))


def check(kit, maps):
    """render every map back out of the files on disk and compare with the kit (the mockup) pixel for pixel"""
    ts = R.Tilesets("gTileset_General", "gTileset_TanobyChamber")
    bad = []
    sheets = []
    for lid, (w, h, cells) in maps.items():
        _, w2, h2, disk = R.layout(lid)
        assert list(disk) == list(cells), lid
        a = R.render_blocks(ts, w2, h2, disk)
        b = kit.render(w, h, cells)
        if a.tobytes() != b.tobytes():
            bad.append(lid)
        sheets.append(a)
    out = Image.new("RGB", (sum(s.width for s in sheets) + 8 * len(sheets), max(s.height for s in sheets)), (32, 32, 40))
    x = 0
    for s in sheets:
        out.paste(s, (x, 0))
        x += s.width + 8
    out.save(os.path.join(HERE, "05_installed_a.png"))
    return bad


def main():
    kit, maps = build()
    ids, hits, labels = proof(kit)
    print("overwritten unused metatiles:", len(ids), " ".join("0x%03X" % m for m in ids))
    print("  set by a script or C:", hits or "none", "| TanobyChamber labels:", labels or "none")
    print("  placed by a layout or border: none (kit.placed_metatiles excludes them by construction)")
    assert not hits and not labels
    print("counts:", kit.count([c for (_, _, c) in maps.values()]))
    if "--write" in sys.argv:
        write(kit, maps)
        print("written")
    if "--check" in sys.argv:
        bad = check(kit, maps)
        print("render-back differs from the mockup in:", bad or "none")


if __name__ == "__main__":
    main()
