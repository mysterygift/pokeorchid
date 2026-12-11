#!/usr/bin/env python3
"""Measure every Gen 1-3 GBA battle sprite and write reference numbers.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/study_corpus.py

Writes references/corpus_metrics.json (per species) and prints percentile tables that
references/sprite_style.md quotes. validate.py reads the JSON for its ranges.
"""
import colorsys
import json
import os
import statistics as st
from collections import Counter, defaultdict

from corpus import load_species_sprites, parse_species, norm

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "references", "corpus_metrics.json")

N4 = ((0, -1), (0, 1), (-1, 0), (1, 0))


def lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def hsv(c):
    return colorsys.rgb_to_hsv(c[0] / 255, c[1] / 255, c[2] / 255)


def measure(s):
    pal, px = s.pal, s.px
    opq = [(x, y) for y in range(64) for x in range(64) if px[y][x]]
    if not opq:
        return None
    xs = [p[0] for p in opq]
    ys = [p[1] for p in opq]
    x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
    used = Counter(px[y][x] for x, y in opq)
    darkest = min(used, key=lambda i: lum(pal[i]))
    m = {
        "bbox": [x0, y0, x1, y1], "w": x1 - x0 + 1, "h": y1 - y0 + 1, "area": len(opq),
        "fill": round(len(opq) / ((x1 - x0 + 1) * (y1 - y0 + 1)), 3),
        "colours": len(used), "darkest_rgb": pal[darkest], "darkest_lum": round(lum(pal[darkest])),
        "cx": round(sum(xs) / len(xs), 1), "cy": round(sum(ys) / len(ys), 1),
    }
    edge, inner = [], []
    side = defaultdict(list)  # which side the transparency is on -> lums
    for x, y in opq:
        open_dirs = [(dx, dy) for dx, dy in N4 if not s.opaque(x + dx, y + dy)]
        L = lum(pal[px[y][x]])
        if open_dirs:
            edge.append((x, y, L))
            for dx, dy in open_dirs:
                side[(dx, dy)].append(L)
        else:
            inner.append((x, y, L))
    m["edge_px"] = len(edge)
    m["edge_is_darkest"] = round(sum(1 for x, y, L in edge if px[y][x] == darkest) / len(edge), 3)
    m["edge_lum"] = round(st.mean(L for *_, L in edge), 1)
    m["edge_dark_frac"] = round(sum(1 for *_, L in edge if L < 70) / len(edge), 3)
    for key, d in (("top", (0, -1)), ("bottom", (0, 1)), ("left", (-1, 0)), ("right", (1, 0))):
        v = side.get(d)
        m["edge_lum_" + key] = round(st.mean(v), 1) if v else None
    # outline hue: saturation of edge colours that are dark
    darks = [pal[px[y][x]] for x, y, L in edge if L < 70]
    m["outline_sat"] = round(st.mean(hsv(c)[1] for c in darks), 3) if darks else None
    # interior dark lines
    m["inner_line_frac"] = round(sum(1 for *_, L in inner if L < 70) / max(1, len(inner)), 3)
    # light direction on interior non-line pixels, per bbox quadrant
    mx, my = (x0 + x1) / 2, (y0 + y1) / 2
    q = defaultdict(list)
    for x, y, L in inner:
        if L >= 70:
            q[("T" if y < my else "B") + ("L" if x < mx else "R")].append(L)
    for k in ("TL", "TR", "BL", "BR"):
        m["q_" + k] = round(st.mean(q[k]), 1) if q[k] else None
    # ramps: hue families among used colours (ignore near-greys)
    fam = defaultdict(list)
    greys = 0
    for i in used:
        h, sat, v = hsv(pal[i])
        if sat < 0.18 or v < 0.2:
            greys += 1
        else:
            fam[int(((h * 360 + 15) % 360) // 30)].append(i)
    m["hue_families"] = len(fam)
    m["ramp_lengths"] = sorted((len(v) for v in fam.values()), reverse=True)
    m["neutrals"] = greys
    m["has_white"] = any(min(pal[i]) >= 232 for i in used)
    # noise / dithering
    lone = 0
    cb = 0
    for x, y in opq:
        c = px[y][x]
        nb = [px[y + dy][x + dx] for dx in (-1, 0, 1) for dy in (-1, 0, 1)
              if (dx or dy) and 0 <= x + dx < 64 and 0 <= y + dy < 64]
        if c not in nb:
            lone += 1
        if x < 63 and y < 63:
            a, b, cc, d = px[y][x], px[y][x + 1], px[y + 1][x], px[y + 1][x + 1]
            if a and b and a == d and b == cc and a != b:
                cb += 1
    m["lone_px"] = lone
    m["checker_2x2"] = cb
    # run of same colour along outline: how often does the outline break colour (selective)?
    return m


def stages(sp):
    parent = {}
    for name, d in sp.items():
        for e in d["evos"]:
            parent.setdefault(e, name)
    out = {}
    for name in sp:
        depth, n = 0, name
        while n in parent:
            n = parent[n]
            depth += 1
        out[name] = depth
    # chain length = longest path from the root
    kids = defaultdict(list)
    for c, p in parent.items():
        kids[p].append(c)

    def height(n):
        return 1 + max((height(k) for k in kids[n] if k in sp), default=0)

    chain = {}
    for name in sp:
        n = name
        while n in parent:
            n = parent[n]
        chain[name] = height(n)
    return out, chain


def pct(vals, ps=(10, 25, 50, 75, 90)):
    vals = sorted(v for v in vals if v is not None)
    if not vals:
        return {}
    return {p: vals[min(len(vals) - 1, int(p / 100 * len(vals)))] for p in ps}


def main():
    sp = parse_species()
    stage, chain = stages(sp)
    bydex = {}
    for name, d in sp.items():
        if d["dex"] and not d.get("form") and norm(d["dex"]) == norm(name):
            bydex[norm(d["dex"])] = name
        elif d["dex"] and norm(d["dex"]) not in bydex and name.endswith("_NORMAL"):
            bydex[norm(d["dex"])] = name
    rows = []
    for dexnum, folder, fr, f2, bk in load_species_sprites():
        mf, mb = measure(fr), measure(bk)
        name = bydex.get(norm(folder)) or bydex.get(norm(folder.replace("_", "")))
        d = sp.get(name, {})
        diff = None
        if f2:
            diff = sum(1 for y in range(64) for x in range(64) if fr.px[y][x] != f2.px[y][x])
        rows.append({
            "dex": dexnum, "folder": folder, "species": name,
            "stage": stage.get(name), "chain": chain.get(name),
            "types": d.get("types"), "height_dm": d.get("height"), "weight_hg": d.get("weight"),
            "front": mf, "back": mb, "frame2_diff": diff,
            "palette_rgb": fr.pal,
            "frontPicSize": d.get("frontPicSize"), "frontPicYOffset": d.get("frontPicYOffset"),
            "backPicSize": d.get("backPicSize"), "backPicYOffset": d.get("backPicYOffset"),
            "enemyMonElevation": d.get("enemyMonElevation", 0),
            "frontAnim": d.get("frontAnim"), "backAnim": d.get("backAnim"),
        })
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    json.dump(rows, open(OUT, "w"), indent=1)
    print("species measured:", len(rows))

    def show(title, f, subset=rows):
        print("%-34s %s" % (title, pct([f(r) for r in subset])))

    print("\n== FRONT (all) percentiles 10/25/50/75/90")
    for k in ("w", "h", "area", "fill", "colours", "darkest_lum", "edge_is_darkest", "edge_lum",
              "edge_dark_frac", "edge_lum_top", "edge_lum_bottom", "edge_lum_left", "edge_lum_right",
              "outline_sat", "inner_line_frac", "hue_families", "neutrals", "lone_px", "checker_2x2",
              "cx", "cy"):
        show("front." + k, lambda r, k=k: r["front"][k])
    show("front bottom y (bbox y1)", lambda r: r["front"]["bbox"][3])
    show("front top y", lambda r: r["front"]["bbox"][1])
    for k in ("q_TL", "q_TR", "q_BL", "q_BR"):
        show("front." + k, lambda r, k=k: r["front"][k])
    show("light L-R (TL+BL)-(TR+BR)", lambda r: None if None in (r["front"]["q_TL"], r["front"]["q_TR"], r["front"]["q_BL"], r["front"]["q_BR"]) else round((r["front"]["q_TL"] + r["front"]["q_BL"] - r["front"]["q_TR"] - r["front"]["q_BR"]) / 2, 1))
    show("light T-B (TL+TR)-(BL+BR)", lambda r: None if None in (r["front"]["q_TL"], r["front"]["q_TR"], r["front"]["q_BL"], r["front"]["q_BR"]) else round((r["front"]["q_TL"] + r["front"]["q_TR"] - r["front"]["q_BL"] - r["front"]["q_BR"]) / 2, 1))
    show("has white (1=yes)", lambda r: int(r["front"]["has_white"]))
    show("top ramp length", lambda r: r["front"]["ramp_lengths"][0] if r["front"]["ramp_lengths"] else 0)
    show("frame2 diff px", lambda r: r["frame2_diff"])

    print("\n== BACK (all)")
    for k in ("w", "h", "area", "colours", "edge_lum", "edge_dark_frac", "cx", "cy"):
        show("back." + k, lambda r, k=k: r["back"][k])
    show("back bottom y", lambda r: r["back"]["bbox"][3])
    show("back top y", lambda r: r["back"]["bbox"][1])
    show("back/front area ratio", lambda r: round(r["back"]["area"] / r["front"]["area"], 2))
    show("back/front height ratio", lambda r: round(r["back"]["h"] / r["front"]["h"], 2))
    print("back sprites touching bottom row:", sum(1 for r in rows if r["back"]["bbox"][3] == 63), "/", len(rows))
    print("back sprites with bottom >= 60:", sum(1 for r in rows if r["back"]["bbox"][3] >= 60))

    print("\n== FRONT size by (chain, stage)")
    groups = defaultdict(list)
    for r in rows:
        groups[(r["chain"], r["stage"])].append(r)
    for key in sorted(groups, key=lambda k: (k[0] or 0, k[1] or 0)):
        g = groups[key]
        print("chain %s stage %s n=%3d  h %s  w %s  area %s  back h %s" % (
            key[0], key[1], len(g), pct([r["front"]["h"] for r in g], (25, 50, 75)),
            pct([r["front"]["w"] for r in g], (25, 50, 75)),
            pct([r["front"]["area"] for r in g], (25, 50, 75)),
            pct([r["back"]["h"] for r in g], (25, 50, 75))))

    print("\n== most common darkest colours (front)")
    for c, n in Counter(tuple(r["front"]["darkest_rgb"]) for r in rows).most_common(12):
        print(c, n)
    print("\n== palette slot 0 (transparent) colours")
    for c, n in Counter(tuple(r["palette_rgb"][0]) for r in rows).most_common(6):
        print(c, n)
    print("\n== anims")
    print(Counter(r["frontAnim"] for r in rows).most_common(15))
    print(Counter(r["backAnim"] for r in rows).most_common(10))


if __name__ == "__main__":
    main()
