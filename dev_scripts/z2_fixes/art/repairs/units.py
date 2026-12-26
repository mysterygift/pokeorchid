#!/usr/bin/env python3
"""Z2 repair 1 (mockup only, writes nothing in data/): Industrial Park Units 1 and 3. Props borrowed from other rooms still
stand on a square of their old room's floor (olive boards, pale grey tiles) baked into their tiles. Each prop is lifted
off the real map, its old floor found by a flood fill from the prop's edge through the old floors' colours (stopping at
the prop's outline), and

    V1: those pixels become the room's own floor (the floor metatile's pixel at the same spot); the prop is untouched.
    V2: V1 plus a floor shadow right and down (the floor's own darker colours, inside the prop's cells) and a lit top
        and left edge on the props that read flat (server, sofa).

Both are packed back into 8x8 tiles with the tileset's palettes (fit.py) and the sheet is rendered from the packed
tiles, so what it shows is what would install.   python units.py   -> units_sheet.png
"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, fit

OLIVE = {(173, 173, 140), (206, 206, 206), (156, 115, 115), (156, 115, 90), (206, 214, 222)}
GREY = {(222, 222, 231), (206, 206, 206), (173, 189, 173), (247, 247, 247), (206, 214, 222), (132, 148, 140),
        (165, 173, 189)}
OLD = OLIVE | GREY
FLOOR = {(123, 132, 156), (99, 99, 123), (165, 156, 165)}
SHADE = {(123, 132, 156): (99, 99, 123), (99, 99, 123): (66, 74, 107), (165, 156, 165): (123, 132, 156)}

UNITS = {
    1: dict(folder="industrial_park_unit1", layout="LAYOUT_INDUSTRIAL_PARK_UNIT1", floor=0x210,
            groups=[("green machine", 22, 5, 2, 3, "none"), ("green machine (2nd)", 10, 10, 2, 3, "none"),
                    ("server", 15, 7, 2, 2, "lit"), ("server (2nd)", 2, 14, 2, 2, "lit"),
                    ("sofa", 1, 9, 3, 2, "lit"), ("sofa's stray pieces 0x24A/0x24B", 1, 11, 1, 2, "none")],
            crops=[(0, 8, 13, 17), (13, 3, 26, 10)], player=(19, 9)),
    3: dict(folder="industrial_park_unit3", layout="LAYOUT_INDUSTRIAL_PARK_UNIT3", floor=0x214,
            groups=[("reactor", 3, 6, 4, 4, "none"), ("green machine", 8, 6, 2, 3, "none"),
                    ("server", 0, 10, 2, 2, "lit"), ("server (2nd)", 0, 13, 2, 2, "lit")],
            crops=[(0, 4, 12, 16)], player=(5, 11)),
}
NAVY = (66, 74, 107)
LIT = {(66, 74, 107): (99, 99, 123), (65, 74, 106): (99, 99, 123), (140, 66, 82): (181, 90, 82)}


def compose(pair, grid, x0, y0, w, h):
    rgb = np.zeros((h * 16, w * 16, 3), np.uint8); top = np.zeros((h * 16, w * 16), bool)
    for j in range(h):
        for i in range(w):
            n = int(grid[y0 + j, x0 + i]); m = pair.meta(n)
            rgb[j * 16:j * 16 + 16, i * 16:i * 16 + 16] = pair.render(n)
            for q in range(4):
                t, _ = pair.entry(m[4 + q])
                top[j * 16 + q // 2 * 8:j * 16 + q // 2 * 8 + 8, i * 16 + q % 2 * 8:i * 16 + q % 2 * 8 + 8] |= t > 0
    return rgb, top


def old_floor(rgb):
    h, w, _ = rgb.shape
    c = lambda x, y: tuple(int(v) for v in rgb[y, x])
    seen, todo = set(), [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    todo = [p for p in todo if c(*p) in OLD]
    while todo:
        x, y = todo.pop()
        if (x, y) in seen:
            continue
        seen.add((x, y))
        for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            X, Y = x + i, y + j
            if 0 <= X < w and 0 <= Y < h and (X, Y) not in seen and c(X, Y) in OLD:
                todo.append((X, Y))
    m = np.zeros((h, w), bool)
    for x, y in seen:
        m[y, x] = True
    return m


def floor_pattern(pair, n, w, h):
    f = pair.render(n)
    return np.tile(f, (h, w, 1))


def shadow_cells(prop, reach=2):
    """right and down of the prop's silhouette, clipped to its own cells"""
    h, w = prop.shape
    s = np.zeros_like(prop)
    for dx, dy in ((1, 1), (2, 1), (1, 2), (2, 2), (reach, reach)):
        s[dy:, dx:] |= prop[:h - dy, :w - dx]
    return s & ~prop


def lit_edge(rgb, prop):
    """outline pixels with nothing above or to the left take a softer step (light from the top left)"""
    out = rgb.copy(); h, w = prop.shape
    for y in range(h):
        for x in range(w):
            if not prop[y, x]:
                continue
            c = tuple(int(v) for v in rgb[y, x])
            if c in LIT and ((y == 0 or not prop[y - 1, x]) or (x == 0 or not prop[y, x - 1])):
                # leave the bottom-left / top-right corners dark so the ink still closes round
                if (y + 1 < h and not prop[y + 1, x]) or (x + 1 < w and not prop[y, x + 1]):
                    continue
                out[y, x] = LIT[c]
    return out


def run_unit(u, cfg):
    gen = ts.Set("primary", "general"); sec = ts.Set("secondary", cfg["folder"]); pair = ts.Pair(gen, sec)
    grid, lay = ts.layout(cfg["layout"])
    report, override = {}, {"V1": {}, "V2": {}}
    stats = {}
    for ver in ("V1", "V2"):
        lib = fit.Library(pair); fit.RECOL[0] = 0
        changed, clashes, rows, subs = set(), 0, [], 0
        for name, x0, y0, w, h, mode in cfg["groups"]:
            rgb, top = compose(pair, grid, x0, y0, w, h)
            mask = old_floor(rgb)
            fl = floor_pattern(pair, cfg["floor"], w, h)
            art = rgb.copy(); art[mask] = fl[mask]
            prop = ~(mask | np.all(rgb == fl, axis=2))
            if ver == "V2":
                sh = shadow_cells(prop) & ~prop
                for y, x in zip(*np.nonzero(sh)):
                    c = tuple(int(v) for v in art[y, x])
                    if c in SHADE:
                        art[y, x] = SHADE[c]
                if mode == "lit":
                    art = lit_edge(art, prop)
            ntop = top & ~mask
            floorish = mask | np.all(rgb == fl, axis=2)
            alt = np.zeros_like(art)
            alt[floorish] = (123, 132, 156)
            if ver == "V2":
                alt[sh] = (99, 99, 123)
            rows.append((name, int(mask.sum())))
            for j in range(h):
                for i in range(w):
                    n = int(grid[y0 + j, x0 + i])
                    sl = (slice(j * 16, j * 16 + 16), slice(i * 16, i * 16 + 16))
                    if np.array_equal(art[sl], rgb[sl]):
                        continue
                    if n in override[ver]:
                        continue
                    ents, cl, sb = fit.pack_meta(pair, lib, art[sl], ntop[sl], fl[sl], alt=alt[sl])
                    clashes += cl; subs += sb
                    changed.add(n)
                    override[ver][n] = fit.render_ents(pair, ents)
                    override[ver][n, "ents"] = ents
        # room: tiles freed (used only by changed metatiles' old entries and not by any new entry), minus new ones
        new_refs = {e[0][0] for k, v in override[ver].items() if isinstance(k, tuple) for e in v if e}
        still = {e & 1023 for i, m in enumerate(sec.metas) if 512 + i not in changed for e in m}
        old_refs = {e & 1023 for n in changed for e in pair.meta(n)}
        freed = {t for t in old_refs if t >= 512 and t not in still and t not in new_refs}
        free_now = len(ts.free_slots(sec))
        pals = sorted({e[1] for k, v in override[ver].items() if isinstance(k, tuple) for e in v if e})
        stats[ver] = dict(new=len(lib.new), clashes=clashes, subs=subs, recol=fit.RECOL[0], changed=sorted(changed), freed=len(freed),
                          free_now=free_now, left=free_now + len(freed) - len(lib.new), pals=pals, rows=rows)
    return pair, grid, override, stats


def player():
    d = os.path.join(ts.ROOT, "graphics/object_events")
    im = Image.open(os.path.join(d, "pics/people/brendan/walking.png"))
    pal = ts.load_pal(os.path.join(d, "palettes/brendan.pal"))
    a = np.array(im)[:, 0:16] & 15
    out = Image.new("RGBA", (16, 32))
    for y in range(32):
        for x in range(16):
            if a[y, x]:
                out.putpixel((x, y), pal[a[y, x]] + (255,))
    return out


def crop(pair, grid, c, over, pl):
    im = ts.render_map(pair, grid, *c, override={k: v for k, v in over.items() if not isinstance(k, tuple)})
    if pl:
        im.paste(player(), ((pl[0] - c[0]) * 16, (pl[1] - c[1]) * 16 - 16), player())
    return im


def main():
    font = lambda n: ImageFont.load_default(size=n)
    S, gap = 3, 18
    panels, lines = [], []
    for u, cfg in UNITS.items():
        pair, grid, over, st = run_unit(u, cfg)
        for c in cfg["crops"]:
            ims = [crop(pair, grid, c, {}, cfg["player"]), crop(pair, grid, c, over["V1"], cfg["player"]),
                   crop(pair, grid, c, over["V2"], cfg["player"])]
            panels.append(("Unit %d" % u, ims, st))
        print("Unit %d" % u)
        for ver in ("V1", "V2"):
            s = st[ver]
            print("  %s: metatiles %s; new 8x8 tiles %d, palettes %s, quadrants needing a stand-in %d (prop pixels recoloured %d), floor speckles dropped %d; free slots now %d, freed %d, left %d" % (
                ver, " ".join("%X" % n for n in s["changed"]), s["new"], s["pals"], s["clashes"], s["recol"], s["subs"], s["free_now"],
                s["freed"], s["left"]))
        print("  old-floor pixels per prop:", st["V1"]["rows"])
    W = max(sum(i.width * S for i in ims) + gap * 4 for _, ims, _ in panels)
    H = 70 + sum(max(i.height for i in ims) * S + 92 for _, ims, _ in panels)
    sheet = Image.new("RGB", (W, H), (32, 32, 44)); d = ImageDraw.Draw(sheet)
    d.text((gap, 10), "Industrial Park Units 1 and 3: props off their old floor squares", fill=(232, 232, 232), font=font(22))
    d.text((gap, 40), "now | V1 room floor under each prop | V2 + floor shadow right and down, lit top/left edge on server and sofa. 3x, rendered from packed tiles.",
           fill=(160, 160, 176), font=font(13))
    y = 70
    for title, ims, st in panels:
        x = gap
        for k, (lab, im) in enumerate(zip(("NOW", "V1", "V2"), ims)):
            cap = title + "  " + lab
            if lab != "NOW":
                s = st[lab]; cap += "   %d new tiles, 0 clashes, %d px recoloured, %d slots left" % (s["new"], s["recol"], s["left"])
            d.text((x, y), cap, fill=(248, 216, 120), font=font(14))
            sheet.paste(im.resize((im.width * S, im.height * S), Image.NEAREST), (x, y + 22))
            x += im.width * S + gap
        y += max(i.height for i in ims) * S + 92
    out = os.path.join(HERE, "units_sheet.png"); sheet.save(out); print(out)


if __name__ == "__main__":
    main()
