"""Other tilesets' own blocks built from the small tree's tiles: the same two variants as General's.

  A -> B     a crown (General tiles 6, 7, 0x16 in the top layer) with a tree below gets that tree's tip in
             front: 0x16 becomes tile 27.
  body -> last  a crown in a column (tile 0x14, which carries the tip of the tree below) whose own trunk, or
             anything but another crown, is below: 0x14 becomes 0x16 over trunk tile 0x1E in the bottom layer.
Variants go in blank blocks of the same secondary and are kept in secondary_variants.json, so a rerun
reuses them. A cell within 7 squares of a join to a map with another secondary keeps its block, since
the far side would draw the new id with its own tileset.
"""
import json, os, re, struct
import install as I

HERE = os.path.dirname(os.path.abspath(__file__))
STORE = os.path.join(HERE, "secondary_variants.json")
GRASSY = {0, 2, 3}                    # tiles a variant may draw over in the other layer


def sdir(sym):
    n = sym[len("gTileset_"):]
    return os.path.join(I.ROOT, "data/tilesets/secondary", re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", n).lower())


def tile(e):
    return e & 0x3FF


def classify(meta):
    """block id (512+) -> 'A' | 'body' | 'crown' for every block drawn from the small tree's crown tiles."""
    out = {}
    for i in range(len(meta) // 8):
        m = meta[i * 8:i * 8 + 8]
        top = [tile(e) for e in m[4:]]
        if top == [6, 7, 0x16, 0x16]:
            out[512 + i] = "A"
        elif tile(m[2]) == 0x14 and tile(m[3]) == 0x14 or tile(m[6]) == 0x14 and tile(m[7]) == 0x14:
            out[512 + i] = "body"
        elif any(tile(e) in (4, 0x14, 27) for e in m) or any(tile(e) in (6, 0x16) for e in m[4:]):
            out[512 + i] = "crown"
    return out


def make_b(m):
    return m[:4] + [e & ~0x3FF | I.T_CR_B_TIP if tile(e) == 0x16 else e for e in m[4:]]


def make_last(m):
    m = list(m)
    lay = 4 if tile(m[6]) == 0x14 else 0
    other = 0 if lay == 4 else 4
    if any(tile(m[other + k]) not in GRASSY for k in (2, 3)):
        return None
    for k in (2, 3):
        e = m[lay + k]
        flip_pal = e & ~0x3FF
        m[k] = flip_pal | I.T_TR_B              # trunk (and the shadow) of the tree above, behind
        m[4 + k] = flip_pal | I.T_CR_B          # this crown, nothing in front
    return m


class Secondaries:
    def __init__(self):
        self.store = json.load(open(STORE)) if os.path.exists(STORE) else {}
        self.cache = {}

    def blocks(self, sym):
        if sym not in self.cache:
            d = sdir(sym)
            if not os.path.exists(os.path.join(d, "metatiles.bin")):
                self.cache[sym] = None
            else:
                meta, attrs = I.read_blocks(d)
                self.cache[sym] = [meta, attrs, False]
        return self.cache[sym]

    def context(self, sym):
        """crown-like ids, A->B map, body->last map (both with the variants already made)."""
        b = self.blocks(sym)
        if not b:
            return set(), {}, {}
        cl = classify(b[0])
        made = self.store.get(sym, {})
        ab = {int(k, 16): int(v["id"], 16) for k, v in made.items() if v["kind"] == "B"}
        last = {int(k, 16): int(v["id"], 16) for k, v in made.items() if v["kind"] == "last"}
        return set(cl) | set(ab.values()) | set(last.values()), ab, last

    def want(self, sym, m, kind, used_ids):
        """the variant of block m (made now if need be), or None if it can't be made."""
        made = self.store.setdefault(sym, {})
        key = "0x%X" % m
        if key in made:
            return int(made[key]["id"], 16)
        b = self.blocks(sym)
        meta, attrs = b[0], b[1]
        i = m - 512
        src = meta[i * 8:i * 8 + 8]
        new = make_b(src) if kind == "B" else make_last(src)
        if new is None or new == src:
            return None
        taken = {int(v["id"], 16) for v in made.values()}
        for j in range(len(meta) // 8):
            if 512 + j in used_ids or 512 + j in taken or any(meta[j * 8:j * 8 + 8]) or j == 0:
                continue
            meta[j * 8:j * 8 + 8] = new
            attrs[j] = attrs[i]
            made[key] = {"kind": kind, "id": "0x%X" % (512 + j)}
            b[2] = True
            return 512 + j
        if len(meta) // 8 < 512:                   # room to grow: add the block at the end
            j = len(meta) // 8
            meta.extend(new); attrs.append(attrs[i])
            made[key] = {"kind": kind, "id": "0x%X" % (512 + j)}
            b[2] = True
            return 512 + j
        raise SystemExit("%s: no blank block left for a variant of 0x%X" % (sym, m))

    def save(self, write):
        for sym, b in self.cache.items():
            if b and b[2]:
                print("  %s: variants %s" % (sym[9:], ", ".join("%s->%s" % (k, v["id"]) for k, v in self.store[sym].items())))
                if write:
                    d = sdir(sym)
                    open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(b[0]), *b[0]))
                    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(b[1]), *b[1]))
        if write:
            json.dump(self.store, open(STORE, "w"), indent=1, sort_keys=True)
