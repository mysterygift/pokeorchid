"""Cross-reference ekat99's exterior sheet (16px metatile grid) with General / General_Frlg.

For each 8x8 quadrant of each source metatile, find existing quadrants (composited metatiles,
all 8 flip/rotation-free variants: none/H/V/HV) that are:
  exact  - same RGB on every opaque source pixel
  recol  - same pixel shape under a 1:1 colour mapping (a palette swap)
  near   - >= NEAR of pixels agree under the best mapping (an edit)
Output: results.json keyed by source metatile index.
"""
import json, os, sys
from collections import Counter, defaultdict
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "rail_tileset"))
import tsio

S = os.path.dirname(os.path.abspath(__file__))
NEAR = 0.80

src = Image.open(os.path.join(S, "src/ekat99_exterior_1x.png")).convert("RGBA")
W, H = src.size
ROWS = H // 16
sp = src.load()


def quad(px, ox, oy):
    return tuple(px[ox + x, oy + y] for y in range(8) for x in range(8))


def flips(q):
    rows = [q[i * 8:(i + 1) * 8] for i in range(8)]
    out = {"": q}
    out["h"] = tuple(p for r in rows for p in reversed(r))
    out["v"] = tuple(p for r in reversed(rows) for p in r)
    out["hv"] = tuple(p for r in reversed(rows) for p in reversed(r))
    return out


def canon(q):
    m = {}
    return tuple(m.setdefault(p, len(m)) for p in q)


def blocks(q):
    """canonical shapes of the four 4x4 sub-blocks (for candidate lookup)."""
    out = []
    for by in (0, 4):
        for bx in (0, 4):
            out.append(canon(tuple(q[(by + y) * 8 + bx + x] for y in range(4) for x in range(4))))
    return out


def score(a, b):
    """fraction of a's opaque pixels explained by the best 1:1 colour map a->b, and exact fraction."""
    n = ex = 0
    pairs = Counter()
    for p, q in zip(a, b):
        if p is None:
            continue
        n += 1
        ex += p == q
        pairs[(p, q)] += 1
    if not n:
        return 0, 0
    used_a, used_b, good = set(), set(), 0
    for (p, q), c in pairs.most_common():
        if p in used_a or q in used_b:
            continue
        used_a.add(p); used_b.add(q); good += c
    return good / n, ex / n


# ---- existing tilesets -------------------------------------------------------------
targets = {}
for name, rel, count in (("General", "primary/general", 512), ("General_Frlg", "primary/general_frlg", 640)):
    pair = tsio.Pair(rel)
    img = Image.new("RGB", (16, 16))
    metas = []
    for n in range(count):
        img.paste((0, 0, 0), (0, 0, 16, 16))
        pair.render_meta(img, n, 0, 0)
        px = img.load()
        metas.append([quad(px, ox, oy) for oy in (0, 8) for ox in (0, 8)])
    targets[name] = metas
    sheet = tsio.sheet(pair, range(count))
    sheet.save(os.path.join(S, "%s_sheet.png" % name))

exact_idx = defaultdict(list)   # rgb tuple -> [(ts, meta, quadrant, flip)]
canon_idx = defaultdict(list)
block_idx = defaultdict(set)
allq = {}
for ts, metas in targets.items():
    for m, qs in enumerate(metas):
        for qi, q in enumerate(qs):
            if len(set(q)) == 1:
                continue  # flat colour quadrants match everything; skip
            for f, fq in flips(q).items():
                key = (ts, m, qi, f)
                allq[key] = fq
                exact_idx[fq].append(key)
                exact_idx[fq] and None
                canon_idx[canon(fq)].append(key)
                for bi, b in enumerate(blocks(fq)):
                    if len(set(b)) > 1:
                        block_idx[(bi, b)].add(key)

# ---- source --------------------------------------------------------------------------
def is_blank(q):
    opaque = [p for p in q if p[3]]
    if len(opaque) < 8:
        return True
    red = sum(1 for p in opaque if p[:3] == (255, 0, 0))
    return red > 6


results = {}
for r in range(ROWS):
    for c in range(8):
        idx = r * 8 + c
        qres = []
        for qi, (ox, oy) in enumerate(((0, 0), (8, 0), (0, 8), (8, 8))):
            q = quad(sp, c * 16 + ox, r * 16 + oy)
            if is_blank(q):
                qres.append(None)
                continue
            rgb = tuple(p[:3] if p[3] else None for p in q)
            best = None
            if None not in rgb:
                hits = exact_idx.get(rgb)
                if hits:
                    best = ("exact", 1.0, hits[0], len(hits))
                else:
                    hits = canon_idx.get(canon(rgb))
                    if hits:
                        best = ("recol", 1.0, hits[0], len(hits))
            if best is None and len(set(rgb)) > 1:
                cand = Counter()
                filled = tuple((0, 0, 0) if p is None else p for p in rgb)
                for bi, b in enumerate(blocks(filled)):
                    if len(set(b)) > 1:
                        for k in block_idx.get((bi, b), ()):
                            cand[k] += 1
                top = None
                for k, _ in cand.most_common(400):
                    s, ex = score(rgb, allq[k])
                    if top is None or (s, ex) > top[:2]:
                        top = (s, ex, k)
                if top and top[0] >= NEAR:
                    best = ("near", round(top[0], 3), top[2], 1)
            qres.append(best)
        results[idx] = qres

json.dump({str(k): v for k, v in results.items()}, open(os.path.join(S, "results.json"), "w"))

kinds = Counter()
for idx, qs in results.items():
    ks = [q[0] if q else "-" for q in qs]
    if all(k == "-" for k in ks):
        kinds["blank"] += 1
    elif all(k in ("exact", "-") for k in ks):
        kinds["all-exact"] += 1
    elif any(k in ("exact", "recol", "near") for k in ks):
        kinds["partial/similar"] += 1
    else:
        kinds["no match"] += 1
print(ROWS * 8, "source metatiles", dict(kinds))
