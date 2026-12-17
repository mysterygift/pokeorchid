"""Phase 12: the milking shed, the big barn and the show ring, where the layout the owner picked has them (ranch_map.py, layout_b).

It lays out PinestampRanch_Shows, the ranch with everything built. src/ranch.c copies only the parts in PARTS over whatever's there. The big
barn and the ring need the second paddock's road, and the milking shed needs nothing but the first paddock. Every block is already in
gTileset_PinestampRanch, so no tiles and no other layout are changed, and nothing at the ranch's east edge, which the farm can see.

Once the owner has edited a map in Porymap, what's in data/ is the source: don't run --install again.

usage (.venv/bin/python -B dev_scripts/pinestamp_allotments/install_shows.py ...; close Porymap first):
  (nothing)        lay it out and check it, whichever of them are built, and write nothing
  --install        the layout
  --render FILE    draw it, before or after it's installed"""
import json, os, re, shutil, struct, sys
from mock_phase10 import Built, Image, RM, ROOT
import install_hands as H
import install_ranch as I
from world import SAND, pen, tsio

W, HT, NAME = I.W, I.H, "PinestampRanch_Shows"
SHED = ((16, 1, 27, 13),)
BARN = ((2, 8, 11, 17), (12, 15, 12, 16))
RING = ((14, 31, 32, 39), (22, 16, 23, 32))
PARTS = {"shed": SHED, "barn": BARN, "ring": RING}


class Full(Built):
    """the ranch as it was after phase 10, with phase 12's three drawn on it"""
    def __init__(self, t, shed=True, barn=True, ring=True):
        super().__init__(t)
        P_, mid = self.piece, RM.mid; roads = [(12, 15, 47, 16), (26, 10, 33, 16), (14, 11, 15, 16), (35, 12, 39, 16), (12, 15, 13, 18)]
        if shed:
            self.clear(16, 3, 17, 5); self.clear(20, 2, 21, 3); self.set(20, 1, 0x1dc); self.set(21, 1, 0x1dd); self.clear(18, 4, 23, 7); self.clear(20, 11, 21, 13); roads.append((17, 8, 25, 11))
        if barn:
            self.clear(4, 9, 5, 11); self.clear(8, 11, 9, 13); roads.append((4, 14, 11, 16))
        if ring:
            self.clear(18, 33, 19, 35); self.clear(24, 35, 25, 37); self.clear(30, 33, 31, 35); roads += [(22, 17, 23, 35), (17, 35, 28, 36)]
        self.road(roads)
        for n, x, y in (("Barn, open", 27, 5), ("Round bale", 32, 8), ("Feed bin", 26, 8), ("Tool shed", 13, 7), ("Log house, 5 wide", 35, 8), ("Sign, bed", 34, 11)):
            P_(n, x, y)
        if shed:
            P_("Milking shed", 18, 3); P_("Milk churn", 17, 7 - 1); P_("Milk churn", 23, 7 - 1)
        if barn:
            P_("Big barn", 4, 9); P_("Bale stack", 2, 12)
        if ring:
            pen(self, 15, 33, 30, 38, 22, "n")
            self.road([(22, 17, 23, 35), (17, 35, 28, 36), (12, 15, 47, 16), (26, 10, 33, 16), (14, 11, 15, 16), (35, 12, 39, 16), (12, 15, 13, 18)] + roads)
            self.set(24, 33, mid(t.kit["Fence, left"][0][0])); self.set(21, 33, mid(t.kit["Fence, right"][0][0])); P_("Sign, rosette", 20, 32)


def lay(**kw):
    t = RM.Ranch(); was = H.read("PinestampRanch_Hands"); then = I.blocks(t, Built(t)); now = Full(t, **kw); new = I.blocks(t, now); out = dict(was)
    for c in out:
        if new[c] != then[c] and c != H.NEST:                               # only what phase 12 changes. The rest is as it is in data/
            assert any(H.inside(c, r) for p in PARTS.values() for r in p), (c, hex(new[c]), hex(then[c]))
            out[c] = new[c]
    return out


def built(full, hatchery, bunkhouse, paddock2, shed, barn, ring):
    """what Ranch_DrawRanch does"""
    g = H.built(H.read("PinestampRanch_Hands"), hatchery, bunkhouse, paddock2)
    for on, p in ((shed, SHED), (barn and paddock2, BARN), (ring and paddock2, RING)):
        if on:
            g.update({c: e for c, e in full.items() if any(H.inside(c, r) for r in p)})
    return g


def check(full):
    base = H.read("PinestampRanch_Paddock"); assert all(full[c] == base[c] for c in base if c[0] >= W - 8), "the farm can see that"
    tree = {0x1ce: 0x1d4, 0x1cf: 0x1d5, 0x1d4: 0x1dc, 0x1d5: 0x1dd}
    for k in range(64):
        on = [k >> i & 1 for i in range(6)]; g = built(full, *on); walk = I.reach(g, (W - 1, 15))
        for (x, y), e in g.items():                                         # every tree's whole
            m = e & 1023
            if m in (0x1ce, 0x1cf, 0x1d4, 0x1d5) and y + 1 < HT:
                assert g[x, y + 1] & 1023 in ((tree[m],) if m < 0x1d4 else (tree[m], 0x1e4 + m % 2)), (on, x, y)
            if m in (0x1dc, 0x1dd, 0x1d4, 0x1d5) and y:
                assert g[x, y - 1] & 1023 in (0x1ce, 0x1cf, 0x1d4, 0x1d5, 0x1e4, 0x1e5), (on, x, y)
            m -= SAND                                                       # and the road has an edge wherever it stops
            if m in (0, 1, -1, 8, 9, 7, -8, -7, -9):
                sand = lambda a, b: not (0 <= x + a < W) or -9 <= (g[x + a, y + b] & 1023) - SAND <= 9                         # noqa: E731
                row, col = (m + 12) // 8 - 1, (m + 12) % 8 - 4
                for side, want in ((sand(0, -1), row != -1), (sand(0, 1), row != 1), (sand(-1, 0), col != -1), (sand(1, 0), col != 1)):
                    assert side == want or (x, y) in ODD, (on, x, y, hex(g[x, y]))
        h, b, p, s, bb, r = on
        assert not h or (14, 11) in walk
        assert not s or {(20, 8), (18, 9)} <= walk, "the milking shed"
        assert not (p and bb) or {(6, 14), (7, 14)} <= walk, "the big barn"
        assert not (p and r) or {(22, 33), (23, 33), (20, 36), (27, 34)} <= walk, "the ring"
        assert {c for c in walk if c[0] in (0, W - 1) or c[1] in (0, HT - 1)} == {(W - 1, 15), (W - 1, 16)}
    src = open(os.path.join(ROOT, "src/data/ranch.h")).read()
    have = {tuple(map(int, m)) for m in re.findall(r"LAYOUT_PINESTAMP_RANCH_SHOWS, +(\d+), +(\d+), +(\d+), +(\d+)", src)}
    if have != {r for p in PARTS.values() for r in p}:
        print("src/data/ranch.h has different parts:", have)


ODD = set()                                                                 # cells whose edges were like that before


if __name__ == "__main__":
    installed = os.path.join(ROOT, "data/layouts", NAME, "map.bin")
    full = H.read(NAME) if os.path.exists(installed) and "--install" not in sys.argv else lay()
    if "--render" in sys.argv:
        I.picture(full, tsio.Pair("primary/general", "secondary/" + I.REL)).save(sys.argv[-1])
    check(full); print("fine")
    if "--install" in sys.argv:
        d = os.path.dirname(installed); os.makedirs(d, exist_ok=True)
        open(installed, "wb").write(struct.pack("<%dH" % (W * HT), *(full[i % W, i // W] for i in range(W * HT)))); shutil.copy(os.path.join(ROOT, "data/layouts/PinestampRanch_Paddock/border.bin"), d)
        path = os.path.join(ROOT, "data/layouts/layouts.json"); text = open(path).read(); have = json.loads(text)
        if "LAYOUT_PINESTAMP_RANCH_SHOWS" not in {x.get("id") for x in have["layouts"]}:
            new = dict(next(x for x in have["layouts"] if x.get("id") == "LAYOUT_PINESTAMP_RANCH_PADDOCK")); new.update(id="LAYOUT_PINESTAMP_RANCH_SHOWS", name=NAME + "_Layout")
            for k in ("border_filepath", "blockdata_filepath"):
                new[k] = new[k].replace("PinestampRanch_Paddock", NAME)
            have["layouts"].append(new); open(path, "w").write(json.dumps(have, indent=2, ensure_ascii=False) + ("\n" if text.endswith("\n") else ""))
        print("written")
