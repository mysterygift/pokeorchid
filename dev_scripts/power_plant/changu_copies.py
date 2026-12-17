"""The Changu hideout's and warehouse's pieces in the Power Plant, redrawn from the installed tilesets (17 December 2026). It writes tiles,
palettes and metatiles only: every metatile keeps its id, behaviour and collision, so the maps and src/data/power_plant_*.h stay as they are.
  yard: the big crate, the loaded pallet, the air containers and the two blue drums, in the slots the old ones leave
  basement, then stripes, outlines and doorways: B1F is the hideout's walls, floor and props, so the whole sheet is packed again
usage: .venv/bin/python -B dev_scripts/power_plant/changu_copies.py yard|basement|stripes|outlines|doorways [--write]"""
import json, os, re, struct, sys
import art, interior as I, install_basement as B, packer
from PIL import Image

ROOT = I.K.ROOT; T = 16
EDGE, EDGE_SOFT = (32, 32, 48), (41, 49, 90)                  # repaint.py's outline for the tank and the transformer in the dark

# colours that mustn't merge with another when the palettes are filled: the generator's core and the glow round it, the big crate's planks, the
# hard hats and the filing cabinet. Protecting them gave the fewest merged colours too (29; the first install had 47)
KEEP = [(248, 112, 32), (208, 80, 32), (248, 136, 72), (168, 72, 32), (128, 72, 72), (96, 72, 80), (144, 104, 56), (128, 88, 48), (224, 152, 96), (240, 224, 120), (200, 128, 120)]


def third_pass():
    """interior.py draws the first install; repaint.py then put the third pass on top. Here both come out of the drawing"""
    def over(f, *at):
        def go(*a, **k):
            k.pop("third", None); a = a[:1]
            old, new = f(*a, third=False, **k), f(*a, third=True, **k)
            for p, q in zip(old.px, new.px):
                for x, (u, v) in enumerate(zip(p, q)):
                    if u != v: q[x] = {art.STEEL: EDGE, art.SLATE: EDGE_SOFT}.get(v, v)
            return new
        return go
    art.tank_v2, art.transformer_v2 = over(art.tank_v2), over(art.transformer_v2)


def installed():
    """{state: {cell: metatile id}} as the map and the header have them"""
    L = next(l for l in json.load(open(ROOT + "/data/layouts/layouts.json"))["layouts"] if l and l.get("name") == B.NAME + "_Layout")
    raw = open(os.path.join(ROOT, L["blockdata_filepath"]), "rb").read(); w = L["width"]
    out = {None: {(i % w, i // w): v & 1023 for i, v in enumerate(struct.unpack("<%dH" % (len(raw) // 2), raw))}}
    s = open(ROOT + "/src/data/power_plant_basement.h").read(); cut = s.index("sBasement_Afterwards")
    tag = {**{"LINE_" + B.ident(n): n for n in B.LINES}, **{"LINES + BLOCK_" + B.SHORT[w]: w for w in B.GATES}}
    for part, whole in ((s[:cut], None), (s[cut:], "over")):
        for x, y, v, t in re.findall(r"\{(\d+), (\d+), 0x([0-9A-F]+)[^,]*, ([^}]+)\}", part): out.setdefault(whole or tag[t], {})[int(x), int(y)] = int(v, 16) & 1023
    return out


def basement(write):
    third_pass(); have = installed(); states = [None, *B.LINES, *B.GATES, "over"]
    pk = packer.Packer([n for n in range(1, 1024 - 16) if n != 512], list(range(13)), {}); key = {}; plain = {}
    for s in states:
        fl = [B.draw(s)(n) for n in range(B.FRAMES)]; q = [(packer.quads(f.low), packer.quads(f.top)) for f in fl]
        for y in range(fl[0].h):
            for x in range(fl[0].w):
                k = pk.cell(fl, x, y, q)
                if s is None: plain[x, y] = k
                elif (x, y) not in have[s]: assert k == plain[x, y], ("changes, but not in the header", s, x, y); continue
                n = have[s][x, y]; assert key.setdefault(n, k) == k, ("one metatile, two drawings", s, x, y, hex(n))
    every = {packer.five(c) for t in pk.tiles for f in t for c in f if c}; pk.finish(seed=1, keep={(packer.five(a), b) for a in KEEP for b in every})
    print("basement: tiles %d of %d, %d animated; palettes %s; metatiles %d; colours folded %d" % (len(pk.tiles), len(pk.free), len(pk.moving), list(pk.used.values()), len(key), len(pk.folded)))
    print("folded, in 31sts:", sorted(((sum((a - b) ** 2 for a, b in zip(u, v)), u, v) for u, v in pk.folded.items()), reverse=True)[:8])
    dirs = ["data/tilesets/%s/power_plant_basement" % h for h in ("primary", "secondary")]
    for h, d in enumerate(dirs):
        at = os.path.join(ROOT, d); old = struct.unpack("<512H", open(at + "/metatile_attributes.bin", "rb").read()); attr = list(old); raw = open(at + "/metatiles.bin", "rb").read()
        rows = [raw[i * 16:i * 16 + 16] for i in range(512)]
        for n, k in key.items():
            if n >> 9 == h:
                rows[n & 511] = struct.pack("<8H", *pk.entries(k)); a = pk.attr(k)
                assert a & 255 == old[n & 511] & 255, ("behaviour", hex(n)); attr[n & 511] = old[n & 511] & 0xFFF | a & 0xF000
        print(d, "layers changed on", [hex(h * 512 + i) for i in range(512) if attr[i] != old[i]])
        assert not any(any(r) for i, r in enumerate(rows) if h * 512 + i not in key), "a metatile the map and the header never use"
        if write:
            pk.write(at, h * 512, {k: n for n, k in key.items()})                                       # the tiles and palettes; the metatiles it writes are replaced next
            open(at + "/metatiles.bin", "wb").write(b"".join(rows)); open(at + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *attr))
    if write:
        for n in range(B.FRAMES):
            p = os.path.join(ROOT, dirs[0], "anim/%d.png" % n); assert Image.open(p).size == (8 * len(pk.moving), 8); pk.strip(n).save(p, bits=4)
    return pk


STRIPE, STRIPE_DARK, DARK = (213, 213, 57), (49, 49, 74), (32, 32, 48)


def stripes(write):
    """The basement's packing made the dark half of the arcs' floor stripes nearly the floor's colour. Draw those tiles again in a palette with a
    real dark, over the same slots where nothing else uses them"""
    import repaint as R
    third_pass(); have = installed(); P = R.Map(B.NAME + "_Layout", "power_plant_basement", "power_plant_basement", None); want = {}; off = lambda a, b: max(abs(u - v) for u, v in zip(a, b))
    for s in [None, *B.LINES, *B.GATES, "over"]:
        im = B.draw(s)(0); low, top = im.low.convert("RGBA").load(), im.top.convert("RGBA").load()
        for (x, y), n in have[s].items():
            for q in range(4):
                for layer in (low, top):
                    px = tuple((lambda c: c[:3] if c[3] else None)(layer[x * 16 + q % 2 * 8 + i, y * 16 + q // 2 * 8 + j]) for j in range(8) for i in range(8))
                    if STRIPE in px and STRIPE_DARK in px:
                        for e in (q, 4 + q):
                            t = P.meta[n][e]
                            if t & 1023 and any(off(P.pal[t >> 12][v], STRIPE) < 9 for v in P.tile(t & 1023, 0) if v): want[n, e] = px
    uses = {}
    for n in {n for m in have.values() for n in m.values()}:
        for e, t in enumerate(P.meta[n]): uses.setdefault(t & 1023, set()).add((n, e))
    old = {P.meta[n][e] & 1023 for n, e in want}; free = sorted(s for s in old if uses[s] <= set(want)) + [s for s in range(14, 1008) if s not in uses and s != 512]; slot = {}
    for (n, e), px in sorted(want.items()):
        px = [DARK if c == STRIPE_DARK else c for c in px]; cols = set(px) - {None}
        p = min(P.pal, key=lambda p: max(min(off(c, v) for v in P.pal[p][1:]) for c in cols)); near = {c: min(range(1, 16), key=lambda i: off(P.pal[p][i], c)) for c in cols}
        f = tuple(near[c] if c else 0 for c in px); t = next((slot[g] | k << 10 for k, g in ((k, R.turn(f, k << 10)) for k in range(4)) if g in slot), None)
        if t is None: slot[f] = t = free.pop(0)
        print(hex(n), e, "palette", p, "tile", t & 1023, "colours off by", max(off(P.pal[p][near[c]], c) for c in cols)); m = list(P.meta[n]); m[e] = t | p << 12; P.meta[n] = tuple(m)
    print("stripes: %d metatiles, %d tiles" % (len({n for n, _ in want}), len(slot)))
    if write: save(P, slot)


def outlines(write):
    """The packing also made the outlines' navy into slate. Palette 12 had three colours left: they hold both outline colours and the floor's. Only
    the burnt-out transformer moves to it; the boards' and posts' outlines are the Power Plant's own, drawn on top of this"""
    import repaint as R
    third_pass(); have = installed(); P = R.Map(B.NAME + "_Layout", "power_plant_basement", "power_plant_basement", None); want = {}; off = lambda a, b: max(abs(u - v) for u, v in zip(a, b))
    navy, floor = EDGE_SOFT, (88, 88, 112); P.pal[12] = list(P.pal[12][:13]) + [navy, DARK, floor]; pal = P.pal[12][1:]
    err = lambda px, pal: sum(min(sum((u - v) ** 2 for u, v in zip(c, q)) for q in pal) for c in px if c)
    for s in [None, *B.LINES, *B.GATES, "over"]:
        im = B.draw(s)(0); low, top = im.low.convert("RGBA").load(), im.top.convert("RGBA").load()
        for (x, y), n in have[s].items():
            if not (3 <= x <= 5 and 28 <= y <= 31): continue
            for q in range(4):
                e = [e for e in (q, 4 + q) if P.meta[n][e] & 1023]
                for layer in (low, top):
                    px = tuple((lambda c: c[:3] if c[3] else None)(layer[x * 16 + q % 2 * 8 + i, y * 16 + q // 2 * 8 + j]) for j in range(8) for i in range(8))
                    if navy not in px or STRIPE in px or len(e) != 1 or P.meta[n][e[0]] & 1023 < 14: continue               # 1 to 13 are animated
                    if err(px, pal) < err(px, P.pal[P.meta[n][e[0]] >> 12][1:]) and max(min(off(c, v) for v in pal) for c in px if c) <= 17: want[n, e[0]] = px
    uses = {}
    for n in {n for m in have.values() for n in m.values()}:
        for e, t in enumerate(P.meta[n]): uses.setdefault(t & 1023, set()).add((n, e))
    old = {P.meta[n][e] & 1023 for n, e in want}; free = sorted(s for s in old if uses[s] <= set(want)) + [s for s in range(14, 1008) if s not in uses and s != 512]; slot = {}
    for (n, e), px in sorted(want.items()):
        f = tuple(min(range(1, 16), key=lambda i: sum((u - v) ** 2 for u, v in zip(P.pal[12][i], c))) if c else 0 for c in px); t = next((slot[g] | k << 10 for k, g in ((k, R.turn(f, k << 10)) for k in range(4)) if g in slot), None)
        if t is None: slot[f] = t = free.pop(0)
        m = list(P.meta[n]); m[e] = t | 12 << 12; P.meta[n] = tuple(m)
    print("outlines: %d metatiles, %d tiles, %d slots free now" % (len({n for n, _ in want}), len(slot), len(free)))
    if not write: return
    save(P, slot)
    for d in P.dirs: save_pal(d, 12, P.pal[12])


def doorways(write):
    """The open doorways' dark inside, as base_depth.blast_door(True) draws it since the owner picked it: seven metatiles, in palette 11"""
    import repaint as R
    third_pass(); have = installed(); P = R.Map(B.NAME + "_Layout", "power_plant_basement", "power_plant_basement", None); lift = (29, 2); pal = P.pal[11]
    low = B.draw(None)(0).low.convert("RGB").load(); doors = [lift] + [(x, y) for x, y in have[None] if have[None][x, y] == have[None][lift] and (x, y) != lift]; want = {}
    for X, Y in doors:
        for i in range(6):
            x, y = X + i % 3, Y + i // 3; n = have[None][x, y]
            for q in range(4):
                if not (1 <= i % 3 * 2 + q % 2 <= 4 and i // 3 * 2 + q // 2 >= 1): continue                     # the opening: pixels 8 to 39 across, 8 to 31 down
                px = tuple(low[x * 16 + q % 2 * 8 + i8, y * 16 + q // 2 * 8 + j] for j in range(8) for i8 in range(8))
                assert want.setdefault((n, q), px) == px and all(c in pal[1:] for c in px) and not P.meta[n][4 + q] & 1023, (hex(n), q)
    ids = {n for n, _ in want}; assert all(c in {(X + i % 3, Y + i // 3) for X, Y in doors for i in range(6)} for m in have.values() for c, n in m.items() if n in ids), "used somewhere else"
    uses = {}
    for n in {n for m in have.values() for n in m.values()}:
        for e, t in enumerate(P.meta[n]): uses.setdefault(t & 1023, set()).add((n, e))
    free = sorted(s for s in {P.meta[n][q] & 1023 for n, q in want} if uses[s] <= set(want)) + [s for s in range(14, 1008) if s not in uses and s != 512]; slot = {}
    for (n, q), px in sorted(want.items()):
        f = tuple(pal.index(c) for c in px); t = next((slot[g] | k << 10 for k, g in ((k, R.turn(f, k << 10)) for k in range(4)) if g in slot), None)
        if t is None: slot[f] = t = free.pop(0)
        m = list(P.meta[n]); m[q] = t | 11 << 12; P.meta[n] = tuple(m)
    print("doorways: %d doors, metatiles %s, %d tiles, %d slots free now" % (len(doors), sorted(map(hex, ids)), len(slot), len(free)))
    if write: save(P, slot)


def save_pal(d, n, colours):
    open(os.path.join(ROOT, d, "palettes/%02d.pal" % n), "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in colours))


def save(P, slot):
    import repaint as R
    for t, s in slot.items():
        f = R.png(P.dirs[s >= 512] + "/tiles.png"); k = f[0].width // 8
        for i in range(64): f[0].putpixel((s % 512 % k * 8 + i % 8, s % 512 // k * 8 + i // 8), t[i])
        f[1] = True
    for p, (im, hit) in R.PNG.items():
        if hit: im.save(os.path.join(ROOT, p), bits=4)
    for h, d in enumerate(P.dirs): open(os.path.join(ROOT, d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *P.meta[h * 512 + i]) for i in range(512)))


# colours no tile of the yard uses, in any frame of any animation, and what they become: {palette: {index: colour}}
YARD = {3: {2: (213, 189, 131), 3: (189, 139, 57), 6: (197, 90, 65), 7: (131, 90, 49), 9: (98, 98, 123)},                  # the big crate
        8: {2: (189, 139, 57), 6: (131, 90, 49), 10: (213, 164, 74), 13: (246, 230, 123)},                                 # cartons
        5: {7: (74, 115, 172), 10: (82, 139, 197)},                                                                        # drums
        12: {7: (222, 222, 222), 9: (106, 123, 123), 14: (64, 64, 88), 15: (139, 148, 164)}}                               # containers
SWAPPED = 590                                                 # where the north's and the south's tiles take turns: tileset_anims.c


def yard(write):
    import exterior as E, repaint as R, tsio
    north = "data/tilesets/secondary/power_plant_outside/anim/north.png"; J = json.load(open(ROOT + "/dev_scripts/power_plant/outside.json")); A = ROOT + "/data/tilesets/"
    P = R.Map("PowerPlant_Layout", "power_plant_outside", "power_plant_outside", (SWAPPED, R.png(north)[0].width // 8, north, 21))
    for s in J["changes"].values():
        for x, y, v in s: P.seen[x, y].add(v & 1023)
    new = tsio.Pair("primary/building", "secondary/changu_cargo"); cells = {(x + J["left"], y): m for _, go in E.things if go.rec[0] == "meta" and go.rec[1] == "ChanguCargo" for x, y, m in go.rec[2]}
    ids = {}; ground = [e for e in P.meta[next(iter(P.seen[min(cells)]))][:2]]; concrete = {e & 1023 for e in new.meta(0x2A7)[:4]}
    for c, m in cells.items():
        for n in P.seen[c]: ids.setdefault(n, set()).add(m)
    assert all(c in cells for c, ms in P.seen.items() for n in ms if n in ids), "one of these metatiles is used somewhere else"
    plain = next(e for n, e in P.meta.items() if len({v & 1023 for v in e[:4]}) == 2 and {v & 1023 for v in e[:4]} == {v & 1023 for v in ground} and not any(e[4:]))
    rest = {n: e for n, e in P.meta.items() if n not in ids}
    # every picture a slot can hold, and the half of the map it's there for
    frames = {}; rows = {}
    for (_, y), ms in P.seen.items():
        for n in ms: rows.setdefault(n, set()).add(y <= P.strip[3])
    def add(path, first, half=None):
        im = Image.open(path); k = im.width // 8
        for i in range(k * (im.height // 8)): frames.setdefault(first + i, []).append((half if half is not None or not SWAPPED <= first + i < SWAPPED + P.strip[1] else False, {im.getpixel((i % k * 8 + x, i // k * 8 + y)) & 15 for y in range(8) for x in range(8)}))
    for h, d in enumerate(P.dirs): add(os.path.join(ROOT, d, "tiles.png"), h * 512)
    add(os.path.join(ROOT, north), SWAPPED, True)
    for n in range(4): add(A + "secondary/power_plant_outside/anim/medium/%d.png" % n, 513); add(A + "secondary/power_plant_outside/anim/south/%d.png" % n, SWAPPED, False)
    for name, off, first, count in (("water", 22, 454, 6), ("sand_water_edge", 0, 464, 3), ("sand_water_edge", 4, 468, 1), ("sand_water_edge", 6, 470, 2), ("flower", 0, 508, 4)):
        for f in sorted(os.listdir(A + "primary/general/anim/" + name)):
            if f.endswith(".png"):
                im = Image.open(A + "primary/general/anim/%s/%s" % (name, f)); k = im.width // 8
                for i in range(count): frames.setdefault(first + i, []).append((None, {im.getpixel(((off + i) % k * 8 + x, (off + i) // k * 8 + y)) & 15 for y in range(8) for x in range(8)}))
    for p, ch in YARD.items():
        taken = {c for n, e4 in rest.items() for e in e4 if e >> 12 == p and e & 1023 for half, f in frames[e & 1023] if half is None or half in rows.get(n, (True, False)) for c in f}
        assert not taken & set(ch), ("in use", p, taken & set(ch))
        for i, c in ch.items(): P.pal[p] = list(P.pal[p]); P.pal[p][i] = c
    used = {e & 1023 for e4 in rest.values() for e in e4}; old = {e & 1023 for n in ids for e in P.meta[n]}
    swapped = set(range(454, 460)) | {464, 465, 466, 468, 470, 471} | set(range(508, 512)) | set(range(513, SWAPPED + P.strip[1]))
    free = sorted(s for s in old - used - {0} if s not in swapped); slot = {}; worst = {}
    off = lambda a, b: max(abs(u - v) for u, v in zip(a, b))
    for n, ms in ids.items():
        want = []
        for m in sorted(ms):
            es = new.meta(m); assert {e & 1023 for e in es[:4]} == concrete, hex(m)                                        # they all stand on plain concrete, as the yard's do
            want.append([[[tuple(new.pal(e >> 12)[v]) if v else None for v in row] for row in new.tile(e & 1023)] if e & 1023 else None for e in es[4:]])
            for q, e in zip(want[-1], es[4:]):
                if q and e >> 11 & 1: q.reverse()
                if q and e >> 10 & 1: [r.reverse() for r in q]
        assert all(w == want[0] for w in want), hex(n)
        entries = list(plain[:4])
        for q in want[0]:
            px = [c for r in q or [] for c in r]
            if not any(px): entries.append(0); continue
            cols = set(px) - {None}; cost = {p: sum(min(off(c, v) for v in pal[1:]) ** 2 * px.count(c) for c in cols) for p, pal in P.pal.items()}
            p = min(cost, key=cost.get); near = {c: min(range(1, 16), key=lambda i: off(P.pal[p][i], c)) for c in cols}
            for c in cols: worst[c] = max(worst.get(c, (0,)), (off(P.pal[p][near[c]], c), p))
            t = tuple(near[c] if c else 0 for c in px)
            e = next((slot[f] | k << 10 for k, f in ((k, R.turn(t, k << 10)) for k in range(4)) if f in slot), None)
            if e is None: slot[t] = e = free.pop(0)
            entries.append(e | p << 12)
        P.meta[n] = tuple(entries)
    left = [s for s in range(1, 1008) if s not in {e & 1023 for e4 in P.meta.values() for e in e4} and s not in swapped and s != 512 and not 432 <= s < 512]
    print("yard: %d metatiles, %d tiles, %d slots free now; how far the colours are: %s" % (len(ids), len(slot), len(left), sorted(worst.items(), key=lambda z: z[1])[::-1][:8]))
    if not write: return
    save(P, slot)
    for p in YARD:
        for d in P.dirs:
            save_pal(d, p, P.pal[p])


if __name__ == "__main__":
    for n, f in (("yard", yard), ("basement", basement), ("stripes", stripes), ("outlines", outlines), ("doorways", doorways)):
        if n in sys.argv: f("--write" in sys.argv)
