"""The visitor centre's room at Kantu Falls (W6c), from sheet 14 as the owner approved it, with one change: the right half of the back wall is bare,
for Professor Palm's findings (docs/orchid/story_plan.md). Writes the tileset kantu_falls_visitor_centre and the layout KantuFalls_VisitorCentre.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/install_centre.py [--dry]
then python3 dev_scripts/water_plant/register.py"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import pack  # noqa: E402    first: it teaches kit.Room to remember its blocks
import kit  # noqa: E402
import install_site as I  # noqa: E402
import centre as C  # noqa: E402

SET, LAYOUT = "kantu_falls_visitor_centre", "KantuFalls_VisitorCentre"
SOLID, FLOOR = 1 << 10, 3 << 12
MB_SOUTH = 0x65                                                     # as the game's own interiors' mats
MATS = ((9, 15), (10, 15), (11, 15))                                # the way out, to the door at Kantu Falls


MODELS = {"falls": (7, 6, 7, 4), "marsh": (1, 4, 4, 3), "plain": (16, 4, 4, 3), "cave": (1, 8, 4, 3), "reef": (16, 9, 4, 3)}      # as centre.room() lays the tables


BLACK = (0, 0, 0)                                                   # General has no black, so the room's own palette keeps a place for it, for outside the room
ROOM_FOR = {g: 14 if g == 7 else 15 for g in range(6, 13)}


def palettes(m):
    """Seven palettes for a drawing with about 150 colours, most of them on the eleven little Pokémon on the models. The packer lets each 8 x 8
    quarter of a square use two palettes, one per layer, so: slot 6 holds what the models stand on and the room has as well (tables, floor),
    slot 7 the rest of the room, and slots 8 to 12 one model each, its Pokémon included. A colour is merged into the nearest one in the same
    place until each fits, cheapest first (how many pixels change, times how far). Changes m.im. -> ({slot: colours}, how many were merged)"""
    from collections import Counter
    px, W, H = m.im.load(), m.im.width, m.im.height
    place = lambda x, y: next((k for k, (a, b, w, h) in MODELS.items() if a * 2 <= x // 8 < (a + w) * 2 and (b - 1) * 2 <= y // 8 < (b + h) * 2), None)
    where = {}                                                       # quarter -> its colours, as merged so far
    for y in range(0, H, 8):
        for x in range(0, W, 8):
            where[x, y] = place(x, y), [pack.c5(px[i, j]) for j in range(y, y + 8) for i in range(x, x + 8) if px[i, j][3]]
    to = {}
    dist = lambda a, b: sum((p - q) ** 2 for p, q in zip(a, b))
    while True:
        n = Counter()
        at = {}
        for k, cs in where.values():
            for c in cs:
                c = to.get(c, c)
                n[c] += 1
                at.setdefault(c, set()).add(k)
        under = {c for c, ks in at.items() if None in ks and len(ks) > 1}
        groups = {6: under, 7: {c for c, ks in at.items() if ks == {None}}}
        groups.update({8 + i: {c for c, ks in at.items() if k in ks} - under for i, k in enumerate(MODELS)})
        over = [g for g, cs in groups.items() if len(cs) > ROOM_FOR[g]]
        if not over:
            break
        best = None
        for g in over:
            for c in groups[g]:
                near = [d for d in n if d != c and at[d] >= at[c] or d in under and at[c] - {None} and at[d] >= at[c] - {None}]
                near = [d for d in n if d != c and (at[c] <= at[d] or (g >= 8 and d in under))] or [d for d in n if d != c]
                d = min(near, key=lambda d: dist(c, d))
                cost = n[c] * dist(c, d)
                if best is None or cost < best[0]:
                    best = cost, c, d
        _, c, d = best
        to[c] = d
        for k, v in list(to.items()):
            if v == c:
                to[k] = d
    # then put merged colours back, most noticed first, wherever a palette has room and every quarter they are in still fits two palettes
    general = [set(p) for p in pack.Pack({}).index.values()][:6]
    first = Counter(c for _, cs in where.values() for c in cs)
    for c in sorted(to, key=lambda c: -first[c] * dist(c, to[c])):
        mine = [q for q, (_, cs) in where.items() if c in cs]
        for g in sorted(groups, key=lambda g: len(groups[g])):
            if len(groups[g]) >= ROOM_FOR[g]:
                continue
            groups[g].add(c)
            pals = general + list(groups.values())
            back = {**to}
            back.pop(c)
            if all(any(s <= a | b for i, a in enumerate(pals) for b in pals[i:]) for s in ({back.get(k, k) for k in where[q][1]} for q in mine)):
                to = back
                break
            groups[g].discard(c)
    for y in range(H):
        for x in range(W):
            if px[x, y][3] and pack.c5(px[x, y]) in to:
                px[x, y] = tuple(v << 3 | v >> 2 for v in to[pack.c5(px[x, y])]) + (255,)
    full = lambda cs: [(0, 0, 0)] + [tuple(v << 3 | v >> 2 for v in c) for c in sorted(cs)]
    groups[7] = set(groups[7]) | {BLACK}
    return {g: full(cs) for g, cs in groups.items()}, len(to)


DOOR, DOOR_AT, MB_ANIMATED_DOOR = 0x26F, (44, 50), 0x69           # look C's green door at Kantu Falls (install_site.py draws it shut and solid)
DOOR_PAL = 6


def door(dry):
    """Open the door at Kantu Falls at stage 7: the block opens like a door, its square can be walked into, and its frames opening. The window's
    two blues aren't in palette 6, so the frames take its nearest ones (they show for a few frames only). Run again after install_site.py"""
    from PIL import Image
    d = kit.ROOT + "/data/tilesets/secondary/kantu_falls_centre/"
    pr = kit.tsio.Pair("primary/general", "secondary/kantu_falls_centre")
    pal = [tuple(c) for c in pr.pal(DOOR_PAL)]
    im = Image.new("RGBA", (16, 16))
    pr.render_meta(im, DOOR, 0, 0)
    px = im.load()
    near = lambda c: min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(pack.c5(c), pack.c5(pal[i]))))
    shut = [[near(px[x, y][:3]) for x in range(16)] for y in range(16)]
    dark = shut[8][0]                                                # the frame's dark brown, as the hall's other dark doorways
    frames = []
    for w in (4, 2, 1):                                              # each leaf swings in towards its hinge, the dark hall behind
        f = [r[:] for r in shut]
        for y in range(16):
            for x in range(2, 14):
                f[y][x] = dark
            for i in range(w):
                f[y][2 + i] = shut[y][2 + i * 6 // w]
                f[y][13 - i] = shut[y][13 - i * 6 // w]
        frames.append(f)
    out = Image.new("P", (16, 48))
    out.putpalette([v for c in pal for v in c])
    for k, f in enumerate(frames):
        for y in range(16):
            for x in range(16):
                out.putpixel((x, k * 16 + y), f[y][x])
    a = list(struct.unpack("<%dH" % (os.path.getsize(d + "metatile_attributes.bin") // 2), open(d + "metatile_attributes.bin", "rb").read()))
    a[DOOR - 512] = a[DOOR - 512] & ~0xFF | MB_ANIMATED_DOOR
    f = kit.ROOT + "/data/layouts/KantuFalls_Centre/map.bin"
    v = list(struct.unpack("<%dH" % (os.path.getsize(f) // 2), open(f, "rb").read()))
    x, y = DOOR_AT
    assert v[y * 65 + x] & 1023 == DOOR, hex(v[y * 65 + x])
    v[y * 65 + x] = DOOR                                             # no collision, elevation 0, as the game's doors
    print("door: frames drawn, block %#x opens, (%d, %d) walkable" % (DOOR, x, y))
    if dry:
        return
    out.save(kit.ROOT + "/graphics/door_anims/kantu_falls_centre.png")
    open(d + "metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(a), *a))
    open(f, "wb").write(struct.pack("<%dH" % len(v), *v))


GAUGE_AT = (12, 9)                                                  # on the falls model's front rail, right of its card
GAUGE = ("..aaa..", ".abbba.", "abbbbba", "aaabbba", "abbbbba", ".abbba.", "..aaa..")     # the sea plant's gauge, its needle on zero


def gauge(m):
    """the room once Courtney has gone: the gauge from the sea plant left on the rail. -> a copy of the room"""
    from copy import copy
    g = copy(m)
    g.im = m.im.copy()
    px = g.im.load()
    ink = min({px[x, y][:3] for x in range(m.im.width) for y in range(m.im.height)}, key=lambda c: sum((a - b) ** 2 for a, b in zip(c, C.INK)))
    x0, y0 = GAUGE_AT[0] * 16 + 4, GAUGE_AT[1] * 16 + 2
    for j, r in enumerate(GAUGE):
        for i, c in enumerate(r):
            if c != ".":
                px[x0 + i, y0 + j] = (ink if c == "a" else (255, 255, 255)) + (255,)
    for i in range(1, 6):                                            # its shadow on the rail
        q = px[x0 + i, y0 + 7]
        px[x0 + i, y0 + 7] = q if q[:3] == ink else ink + (255,)
    return g


def main():
    door("--dry" in sys.argv)
    m = C.room(False, windows=(3,))
    before = m.im.copy()
    pals, merged = palettes(m)
    print("colours merged:", merged, {i: len(p) - 1 for i, p in pals.items()})
    sheet = C.Image.new("RGBA", (m.im.width * 2 + 8, m.im.height), (255, 255, 255, 255))
    sheet.paste(before, (0, 0)), sheet.paste(m.im, (m.im.width + 8, 0))
    sheet.resize((sheet.width * 2, sheet.height * 2), C.Image.NEAREST).save(os.path.join(HERE, "mockups", "14b_centre_colours.png"))
    pk = pack.Pack(pals)
    pk.kept, pk.home = set(), None
    g = pack.pack(pk, m, "Visitor centre", {q: MB_SOUTH for q in MATS})
    print(SET, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 511, palettes", sorted(i for i in pk.pals if i > 5), "squares that don't fit", pk.why[:8])
    if pk.why:
        return 1
    left = pack.pack(pk, gauge(m), "With the gauge")
    e = pk.quad(tuple([BLACK] * 64))[0]
    dark = pk.add((e,) * 4 + (0,) * 4, pack.COVERED)
    print("black outside the room: block %#x" % dark)
    x, y = GAUGE_AT
    want = open(kit.ROOT + "/data/maps/KantuFalls_VisitorCentre/scripts.pory").read()
    has = int(__import__("re").search(r"const CENTRE_GAUGE = (0x[0-9A-Fa-f]+)", want).group(1), 16)
    print("the gauge's block: %#x (scripts.pory has CENTRE_GAUGE = %#x)" % (left[y][x], has))
    if pk.why or left[y][x] != has:
        return 1
    cells = [g[y][x] | (SOLID if m.solid[y][x] else 0) | FLOOR for y in range(m.h) for x in range(m.w)]
    walk = I.walk(cells, m.w, m.h, MATS[1])
    print("can be walked to from the door:", len(walk), "squares; the petition's wall:", (10, 3) in walk, "the falls model:", (10, 10) in walk)
    if "--dry" in sys.argv:
        return 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + SET)
    d = kit.ROOT + "/data/layouts/" + LAYOUT
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[dark | SOLID] * 4))          # black outside the room, as the game's own rooms
    bad = pack.same(m, g, SET)[1]
    print("differs from the drawing at", bad)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
