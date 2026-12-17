"""Every place in the game that draws a piece of the Changu warehouse, control tower or hidden base, found by comparing finished
pixels, so copies repacked into other tilesets (the Changu Gym, say) count too. Reads only.
usage: .venv/bin/python -B dev_scripts/airport_ops_tileset/where_used.py [out.json]"""
import collections
import glob
import json
import os
import random
import re
import struct
import sys

from PIL import Image

import sets
from kit import C, ROOT
import tsio

SHADOWS = {C.FS, C.PS, C.QL, C.NM}
SAME, LEAST = .9, 45                      # share of a cell's own pixels that must agree, and the fewest worth comparing


def tileset_dirs():
    g = open(os.path.join(ROOT, "src/data/tilesets/graphics.h")).read()
    return dict(re.findall(r'gTilesetTiles_(\w+)\[\][^"]*"data/tilesets/([^"]*)/tiles', g))


def cells():
    """(set, piece, cell x, y, its own pixels) for every cell of every piece with enough to go on"""
    out, seen = [], set()
    for tag, f in (("base", sets.base), ("cargo", sets.cargo), ("tower", sets.tower)):
        for p in f()[1]:
            name = p.name.split(" | ")[0]
            if (tag, name) in seen:
                continue
            seen.add((tag, name))
            for j in range(p.h):
                for i in range(p.w):
                    own = [(x, y, p.art.px[j * 16 + y][i * 16 + x]) for y in range(16) for x in range(16)]
                    own = [(x, y, c) for x, y, c in own if c is not None and (p.floor is None or c not in SHADOWS)]
                    if len(own) >= LEAST and len({c for _, _, c in own}) >= 4:
                        random.Random(1).shuffle(own)              # so a mismatch shows in the first few pixels
                        out.append((tag, name, i, j, own))
    return out


def same(own, px):
    """at least SAME of the piece's own pixels are there, give or take the rounding of a 15-bit colour"""
    left = int(len(own) * (1 - SAME))
    for x, y, c in own:
        if max(abs(a - b) for a, b in zip(px[x, y], c)) > 7:
            left -= 1
            if left < 0:
                return False
    return True


def main():
    dirs, want = tileset_dirs(), cells()
    layouts = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if "id" in l}
    found, pairs, cache, skipped = collections.defaultdict(collections.Counter), {}, {}, []
    for f in sorted(glob.glob(os.path.join(ROOT, "data/maps/*/map.json"))):
        m = json.load(open(f))
        l = layouts.get(m["layout"])
        if not l:
            continue
        key = tuple(dirs.get(l[k].replace("gTileset_", "")) for k in ("primary_tileset", "secondary_tileset"))
        if None in key:
            continue
        if key not in pairs:
            try:
                pairs[key] = tsio.Pair(*key)
            except FileNotFoundError:                             # secret bases and the snow copy keep their files elsewhere
                pairs[key] = None
        if not pairs[key]:
            skipped.append(m["name"])
            continue
        raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
        for k in range(0, l["width"] * l["height"] * 2, 2):
            n = struct.unpack_from("<H", raw, k)[0] & 1023
            if (key, n) not in cache:
                im = Image.new("RGB", (16, 16))
                try:
                    pairs[key].render_meta(im, n, 0, 0)
                    px = im.load()
                    cache[key, n] = {w[:2] for w in want if same(w[4], px)}
                except IndexError:
                    cache[key, n] = set()
            for name in {h[1].replace("base ", "", 1) for h in cache[key, n]}:
                found[m["name"], l["secondary_tileset"]][name] += 1
    for (name, ts), c in found.items():
        print("%s (%s): %s" % (name, ts, ", ".join("%s %d" % x for x in c.most_common())))
    print("not compared:", ", ".join(skipped) or "none")
    if len(sys.argv) > 1:
        json.dump({n: c for (n, _), c in found.items()}, open(sys.argv[1], "w"), indent=1)


if __name__ == "__main__":
    main()
