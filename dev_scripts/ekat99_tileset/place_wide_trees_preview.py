"""Preview only: place both 3-wide trees on Six Island (grass at x 18-23, y 12-14).
Canopy-top row stays walkable (walk-behind); canopy and trunk rows get collision 1."""
import json, os, struct
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
kit = json.load(open(os.path.join(HERE, "kit_wide_trees.json")))
lay = [l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("name") == "SixIsland_Layout"][0]
p = os.path.join(ROOT, lay["blockdata_filepath"]); w = lay["width"]
c = list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))
for name, x0 in (("wide_tree_a", 18), ("wide_tree_b", 21)):
    for r, row in enumerate(kit[name]):
        for i, m in enumerate(row):
            k = (12 + r) * w + x0 + i
            assert c[k] & 0x3FF == 1, (x0 + i, 12 + r)
            c[k] = m | (0 if r == 0 else 1) << 10 | (c[k] >> 12) << 12
open(p, "wb").write(struct.pack("<%dH" % len(c), *c))
print("placed")
