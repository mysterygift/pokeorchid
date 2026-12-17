"""Phase 10: the bunkhouse and the second paddock, as mock_phase10.py drew them.

It lays out PinestampRanch_Hands, the ranch with the hatchery and both of them built. src/ranch.c copies only the parts in RECTS over
whatever's there, so any of the three can be built without the others. Every block is already in gTileset_PinestampRanch, so no tiles and
no other layout are changed, and nothing at the ranch's east edge, which the farm can see.

Once the owner has edited a map in Porymap, what's in data/ is the source: don't run --install again.

usage (.venv/bin/python -B dev_scripts/pinestamp_allotments/install_hands.py ...; close Porymap first):
  (nothing)        lay it out and check it, whichever of them are built, and write nothing
  --install        the layout
  --render FILE    draw the installed map, with each of the eight"""
import json, os, re, shutil, struct, sys
from mock_phase10 import Built, Image, RM, ROOT
import install_ranch as I
from world import tsio

W, H, NAME = I.W, I.H, "PinestampRanch_Hands"
BUNKHOUSE = (34, 7, 39, 15)
PADDOCK2 = ((4, 17, 19, 33), (12, 13, 13, 18), (14, 15, 25, 18))           # the field, the way in, and the road to it
JOIN, PLAIN = ((14, 15), (15, 15)), (16, 15)                               # where the hatchery's path meets that road, and the road without it
POND = (5, 27, 9, 29)
NEST = (16, 10)                                                             # a sprite in the mockup


def read(name):
    v = struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, "data/layouts", name, "map.bin"), "rb").read()); return {(i % W, i // W): e for i, e in enumerate(v)}


def lay():
    t = RM.Ranch(); was = read("PinestampRanch_Hatchery"); now = Built(t); new = I.blocks(t, now); out = dict(was)
    for c in out:
        if now.g[c] != was[c] & 1023 and c != NEST:
            assert inside(c, BUNKHOUSE) or any(inside(c, r) for r in PADDOCK2), c
            out[c] = new[c]
    for c in out:
        if inside(c, POND):
            out[c] = out[c] & 1023 | 1 << 10                                # something to look at, not to surf on
    return out


def inside(c, r):
    return r[0] <= c[0] <= r[2] and r[1] <= c[1] <= r[3]


def built(full, hatchery, bunkhouse, paddock2):
    """what Ranch_DrawRanch does"""
    g, hat = read("PinestampRanch_Paddock"), read("PinestampRanch_Hatchery")
    if hatchery:
        g.update({c: e for c, e in hat.items() if inside(c, (11, 7, 25, 18))})
    if bunkhouse:
        g.update({c: e for c, e in full.items() if inside(c, BUNKHOUSE)})
    if paddock2:
        g.update({c: e for c, e in full.items() if any(inside(c, r) for r in PADDOCK2)})
        if not hatchery:
            g.update({c: full[PLAIN] for c in JOIN})
    return g


def check(full):
    base = read("PinestampRanch_Paddock"); assert all(full[c] == base[c] for c in base if c[0] >= W - 8), "the farm can see that"
    tree = {0x1ce: 0x1d4, 0x1cf: 0x1d5, 0x1d4: 0x1dc, 0x1d5: 0x1dd}
    for k in range(8):
        h, b, p = k & 1, k >> 1 & 1, k >> 2 & 1; g = built(full, h, b, p); walk = I.reach(g, (W - 1, 15))
        for (x, y), e in g.items():                                         # every tree's whole
            m = e & 1023
            if m in (0x1ce, 0x1cf, 0x1d4, 0x1d5) and y + 1 < H:
                assert g[x, y + 1] & 1023 in ((tree[m],) if m < 0x1d4 else (tree[m], 0x1e4 + m % 2)), (k, x, y)
            if m in (0x1dc, 0x1dd, 0x1d4, 0x1d5) and y:
                assert g[x, y - 1] & 1023 in (0x1ce, 0x1cf, 0x1d4, 0x1d5, 0x1e4, 0x1e5), (k, x, y)
        assert not h or (14, 11) in walk
        assert not b or {(36, 12), (37, 12), (38, 12)} <= walk, "the bunkhouse door"
        assert not p or {(12, 19), (13, 19), (8, 23), (18, 30), (10, 28)} <= walk, "the second paddock"
        assert {c for c in walk if c[0] in (0, W - 1) or c[1] in (0, H - 1)} == {(W - 1, 15), (W - 1, 16)}
    src = open(os.path.join(ROOT, "src/data/ranch.h")).read()
    assert re.findall(r"HANDS_PARTS", src), "src/data/ranch.h has no HANDS_PARTS"


if __name__ == "__main__":
    if "--render" in sys.argv:
        pair = tsio.Pair("primary/general", "secondary/" + I.REL); full = read(NAME); o = Image.new("RGB", (4 * W * 8, 2 * H * 8))
        for k in range(8):
            o.paste(I.picture(built(full, k & 1, k >> 1 & 1, k >> 2), pair).resize((W * 8, H * 8), 0), (k % 4 * W * 8, k // 4 * H * 8))
        o.save(sys.argv[-1]); I.picture(full, pair).save(sys.argv[-1].replace(".png", "_full.png")); sys.exit()
    g = lay(); check(g); print("fine")
    if "--install" in sys.argv:
        d = os.path.join(ROOT, "data/layouts", NAME); os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % (W * H), *(g[i % W, i // W] for i in range(W * H)))); shutil.copy(os.path.join(ROOT, "data/layouts/PinestampRanch_Paddock/border.bin"), d)
        path = os.path.join(ROOT, "data/layouts/layouts.json"); text = open(path).read(); have = json.loads(text)
        if "LAYOUT_PINESTAMP_RANCH_HANDS" not in {x.get("id") for x in have["layouts"]}:
            new = dict(next(x for x in have["layouts"] if x.get("id") == "LAYOUT_PINESTAMP_RANCH_PADDOCK")); new.update(id="LAYOUT_PINESTAMP_RANCH_HANDS", name=NAME + "_Layout")
            for k in ("border_filepath", "blockdata_filepath"):
                new[k] = new[k].replace("PinestampRanch_Paddock", NAME)
            have["layouts"].append(new); open(path, "w").write(json.dumps(have, indent=2, ensure_ascii=False) + ("\n" if text.endswith("\n") else ""))
        print("written")
