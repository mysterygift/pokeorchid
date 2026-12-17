"""The dark outline on B1F's boards, pipes, arc posts, cables and generator housing, put into the installed tiles with repaint.py: the owner's pick of
17 December 2026 ("All but the gantry"), and the last of it. It draws the whole basement with the outline and without, in every look a cell can have, and changes
the pixels that differ. The tanks' upper left edge, which had packed a step too light, goes back to navy. Once it's in, running it again finds nothing to change.
usage: .venv/bin/python -B dev_scripts/power_plant/base_ink.py [--write] [--look folder]"""
import os, re, struct, sys
from collections import Counter
import art, interior as I, install_basement as IB, repaint as R
from PIL import Image
from repaint import Map, PNG, ROOT, T, png, repaint

P = "data/tilesets/primary/power_plant_basement"; M = Map("PowerPlant_Basement_Layout", "power_plant_basement", "power_plant_basement"); H = open(ROOT + "/src/data/power_plant_basement.h").read()
f0 = png(P + "/anim/0.png")[0]; MOVING = range(1, 1 + f0.width * f0.height // 64)
looks = {}                                                               # (cell, metatile) -> the looks it belongs to: None is map.bin, the others are named as in the table
for i, m in enumerate(M.base): looks.setdefault(((i % M.w, i // M.w), m), set()).add(None)
for part, over in (("sBasement_Changes[]", False), ("sBasement_Afterwards[]", True)):
    for x, y, v, g in re.findall(r"\{(\d+), (\d+), 0x([0-9A-F]+)[^,]*, ([^}]+)\}", H.split(part)[1].split("};")[0]):
        c, m = (int(x), int(y)), int(v, 16) & 1023; M.seen[c].add(m); looks.setdefault((c, m), set()).add("over" if over else g)


class Picture:
    """two drawings of the whole floor, as one piece: only what differs"""
    def __init__(self, im, other):
        self.w, self.h = im.size; p, q = im.convert("RGB").load(), other.convert("RGB").load(); self.px = [[p[x, y] if p[x, y] != q[x, y] else None for x in range(self.w)] for y in range(self.h)]


def drawn(state, frame=0):
    new = IB.draw(state)(frame).im; was = art.ink_out; art.ink_out = lambda a, *k, **kw: a
    try: old = IB.draw(state)(frame).im
    finally: art.ink_out = was
    return old, new


def places():
    out = []
    for s in (None, *IB.LINES, *IB.GATES, "over"):
        tag = {None: None, "over": "over"}.get(s, "LINE_" + IB.ident(s) if s in IB.LINES else "LINES + BLOCK_" + IB.SHORT.get(s, "") if s in IB.GATES else s)
        old, new = drawn(s); out.append((Picture(old, new), Picture(new, old), 0, 0, lambda c, n, tag=tag: tag in looks.get((c, n), ())))
    for band, look, xs in (((art.SKY, art.SKY_D), None, ((54, 37),)), ((art.SKY, art.SKY_D), "over", ((19, 23), (38, 23))), ((art.CORAL, art.BRICK), None, ((19, 23), (38, 23)))):
        a, b = I.dim(art.tank_v2(band, third=False)), I.dim(art.tank_v2(band)); o, n = art.Art(a.w, a.h), art.Art(a.w, a.h)
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x] != b.px[y][x] and b.px[y][x] in (art.SLATE, I.BA.DIM[art.SLATE]): o.px[y][x], n.px[y][x] = (65, 74, 106), NAVY
        out += [(o, n, x * T, y * T, lambda c, m, look=look: look in looks.get((c, m), ())) for x, y in xs]
    return out


def picture(look, box):
    """part of the floor as the installed files draw it. look: None, or over for when it is all done"""
    x0, y0, w, h = box; im = Image.new("RGB", (w * T, h * T))
    for x in range(w):
        for y in range(h):
            c = x + x0, y + y0; n = next((m for m in M.seen[c] if look in looks[c, m]), M.base[c[0] + c[1] * M.w]); e = M.meta[n]
            for k in range(8):
                t = M.tile(e[k] & 1023, c[1])
                for i in range(64 if t else 0):
                    if t[i]: im.putpixel((x * T + k % 2 * 8 + (7 - i % 8 if e[k] >> 10 & 1 else i % 8), y * T + k // 2 % 2 * 8 + (7 - i // 8 if e[k] >> 11 & 1 else i // 8)), M.pal[e[k] >> 12][t[i]])
    return im


NAVY, EDGE = (41, 49, 90), (32, 32, 48)
# palettes with no room for the edge's colour: (palette, the colour that goes, what stands in for it, what takes its place). The two slates are all but the same
ROOM = [(0, (65, 74, 106), (72, 72, 96), EDGE), (3, (65, 74, 106), (72, 72, 96), EDGE), (7, (100, 72, 82), (116, 88, 98), EDGE), (1, (65, 74, 106), (72, 72, 96), NAVY), (5, (65, 74, 106), (72, 72, 96), NAVY), (9, (65, 74, 106), (72, 72, 96), NAVY)]


def make_room():
    """re-index the tiles drawn in each of those palettes; one that's also drawn in another palette needs a slot of its own"""
    used = {e & 1023 for m in M.meta.values() for e in m}; free = [n for n in range(1, 1008) if n not in used and n not in MOVING and n != 512]; spent = 0
    for p, a, b, c in ROOM:
        if a not in M.pal[p] or c in M.pal[p]: continue
        i, j = M.pal[p].index(a, 1), M.pal[p].index(b, 1); at = {}
        for n, m in M.meta.items():
            for q, e in enumerate(m):
                if e & 1023: at.setdefault(e & 1023, []).append((n, q, e >> 12))
        for s, uses in at.items():
            t = M.tile(s, 0)
            if i not in t or all(k != p for *_, k in uses): continue
            assert s not in MOVING; to = s
            if any(k != p for *_, k in uses):
                to = free.pop(0); spent += 1
                for n, q, k in uses:
                    if k == p: v = list(M.meta[n]); v[q] = v[q] & ~1023 | to; M.meta[n] = tuple(v)
                M.touched = True
            f = png(M.where(to, 0)[0]); w = f[0].width // 8; f[1] = True; z = to % 512
            for x in range(64): f[0].putpixel((z % w * 8 + x % 8, z // w * 8 + x // 8), j if t[x] == i else t[x])
        M.pal[p][i] = c; REPALED.add(p)
    return spent


REPALED = set()
SAME = {NAVY: ((65, 74, 106), (72, 72, 96)), (57, 82, 156): ((74, 115, 172),), (189, 205, 230): ((213, 222, 246),)}     # how the new basement packed some of these edges


MISSED = Counter()


def frames():
    """the posts' edge where it shares a tile with the arc: the same pixel in the tileset and in both frames"""
    n = 0
    for (s, at), v in R.ANIMATED.items():
        if any(new not in M.pal[p] for p, _, new in v): MISSED[next(iter(v))[2]] += 1; continue
        (p, was, new), = v; a, b = M.pal[p].index(was, 1), M.pal[p].index(new, 1)
        for path, k in ((P + "/tiles.png", s), (P + "/anim/0.png", s - 1), (P + "/anim/1.png", s - 1)):
            f = png(path); w = f[0].width // 8; q = k % w * 8 + at % 8, k // w * 8 + at // 8
            if f[0].getpixel(q) & 15 != a: MISSED["the arc is over it in this frame"] += 1; continue
            f[0].putpixel(q, b); f[1] = True; n += 1
    return n
if __name__ == "__main__":
    look = sys.argv[sys.argv.index("--look") + 1] if "--look" in sys.argv else None
    BOXES = [(None, (18, 22, 25, 24)), ("over", (18, 22, 25, 24)), (None, (3, 14, 28, 12)), (None, (2, 35, 22, 20)), (None, (44, 31, 15, 24))] if look else []
    for k, b in enumerate(BOXES): picture(*b).save(look + "/base%d_a.png" % k)
    print("tiles spent on making room:", make_room()); print("basement:", *repaint(M, places(), MOVING, same=SAME)); print("animated pixels:", frames(), "missed", dict(MISSED)); c = Counter((h, e[0] if e else None) for _, _, h, e in R.SKIPPED if e)
    print("skipped, by (colour there, colour expected):", c.most_common(12))
    for k, v in R.FOLDED.most_common(40): print("palette %d -> %d: %s became %s, %d pixels" % (*k, v))
    for k, b in enumerate(BOXES): picture(*b).save(look + "/base%d_b.png" % k)
    if "--write" in sys.argv:
        for p, (im, hit) in PNG.items():
            if hit: im.save(os.path.join(ROOT, p), bits=4); print("wrote", p)
        for p in REPALED:
            q = os.path.join(ROOT, M.dirs[p > 5], "palettes/%02d.pal" % p); end = "\r\n" if b"\r\n" in open(q, "rb").read() else "\n"
            head = open(q).read().split("\n")[:3]; open(q, "w", newline="").write(end.join(head + ["%d %d %d" % c for c in M.pal[p]]) + end); print("wrote", M.dirs[p > 5] + "/palettes/%02d.pal" % p)
        if getattr(M, "touched", 0):
            for h, d in enumerate(M.dirs):
                p = os.path.join(ROOT, d, "metatiles.bin"); n = os.path.getsize(p) // 16
                open(p, "wb").write(b"".join(struct.pack("<8H", *M.meta[h * 512 + i]) for i in range(n))); print("wrote", d + "/metatiles.bin")
