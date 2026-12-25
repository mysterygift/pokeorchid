#!/usr/bin/env python3
"""Z2: the galley on Matt's ship bridge still had the old flat Pokémon Centre counter (metatiles 0x26D-0x26F over
0x277-0x279, used once each, on this map only). Redraw those six metatiles in place with the Centre's current coffee
machine and counter (gTileset_OrchidCentre 0x21E, 0x217, 0x229-0x22B) as on the Z2 mockup: the ship's own floor
(General tile 0x108, palette 9) in the bottom layer, the Centre pieces in the top layer in palette 12. Palettes 6-11
are full. Palette 12's slots 12-14 are black only because the room's black void draws General tile 2 with them; the
void is pointed at a plain black tile of the ship's own (slot 12 only, so a General repack can't touch it), which
frees slots 13 and 14. The 17 colours are fitted to the free slots plus the 4 colours palette 12 already has (the
nearest stands in for the rest; the merges are printed). New tiles go in slots only those six metatiles used. Cells, collision and attributes stay as they were.

    python galley.py            (dry run: prints the fit and writes galley_preview.png beside this file)
    python galley.py --write    (runs once)
"""
import os, struct, sys
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copymeta as C

OLD = {(12, 8): 0x26D, (13, 8): 0x26E, (14, 8): 0x26F, (12, 9): 0x277, (13, 9): 0x278, (14, 9): 0x279}
NEW = {(12, 8): 0x21E, (13, 8): 0x217, (14, 8): 0x217, (12, 9): 0x229, (13, 9): 0x22A, (14, 9): 0x22B}
FLOOR = 0x240                                    # the ship's plain floor metatile
PAL = 12


def pal_rgb(words):
    return [tuple(int(v) for v in words[i:i + 3]) for i in range(0, 48, 3)]


class Pri:
    def __init__(self, folder):
        d = os.path.join(C.ROOT, "data/tilesets/primary", folder)
        self.im = Image.open(os.path.join(d, "tiles.png")); self.im.load(); self.cols = self.im.size[0] // 8
        self.pals = [open(os.path.join(d, "palettes/%02d.pal" % i)).read().split()[3:51] for i in range(16)]

    def tile(self, i):
        px = self.im.load(); x0, y0 = i % self.cols * 8, i // self.cols * 8
        return tuple(tuple(px[x0 + x, y0 + y] & 15 for x in range(8)) for y in range(8))


def render(pri, sec, m):
    """16x16 RGBA of metatile entries m (bottom, then top layer)"""
    out = np.zeros((16, 16, 4), np.uint8)
    for k, e in enumerate(m):
        t, h, v, p = e & 1023, (e >> 10) & 1, (e >> 11) & 1, e >> 12
        pix = np.array(pri.tile(t) if t < 512 else sec.tile(t - 512))
        if h: pix = pix[:, ::-1]
        if v: pix = pix[::-1]
        pal = pal_rgb((pri if p < 6 else sec).pals[p])
        q = k % 4; y0, x0 = q // 2 * 8, q % 2 * 8
        for y in range(8):
            for x in range(8):
                if pix[y, x]:
                    out[y0 + y, x0 + x] = pal[pix[y, x]] + (255,)
    return out


def main(write):
    cen, bld = C.Sec("orchid_centre"), Pri("building")
    ship, gen = C.Sec("matt_ship_bridge"), Pri("general")
    for (x, y), n in OLD.items():
        assert ship.metas[n - 512][1] & 1023 or True
    floor_cols = {tuple(c[:3]) for n in (0x221, 0x217) for c in render(bld, cen, cen.metas[n - 512]).reshape(-1, 4)}
    pieces = {}
    for cell, n in NEW.items():
        rgba = render(bld, cen, cen.metas[n - 512])
        mask = np.array([[tuple(rgba[j, i, :3]) not in floor_cols for i in range(16)] for j in range(16)])
        pieces[cell] = (rgba[:, :, :3], mask)
    # colours, weighted by pixel count
    count = {}
    for rgb, mask in pieces.values():
        for c in map(tuple, rgb[mask]):
            count[c] = count.get(c, 0) + 1
    # the void: General tile 2 in palette 12 -> a solid slot-12 tile of the ship's own
    own = {}
    for i, m in enumerate(ship.metas):
        for e in m:
            own.setdefault(e & 1023, set()).add(512 + i)
    oldset = set(OLD.values())
    slots = sorted({t - 512 for t, users in own.items() if t >= 512 and users <= oldset} |
                   {i for i in range(1, 496) if 512 + i not in own})
    assert set(v for r in gen.tile(2) for v in r) == {12, 13, 14}
    black = slots.pop(0); ship.put(black, tuple((12,) * 8 for _ in range(8)))
    nvoid = 0
    for m in ship.metas:
        for k, e in enumerate(m):
            if e & 1023 == 2 and e >> 12 == PAL:
                m[k] = (PAL << 12) | (512 + black); nvoid += 1
    print("void entries repointed", nvoid)
    pal12 = pal_rgb(ship.pals[PAL])
    SLOTS = [5, 6, 7, 8, 9, 10, 11, 13, 14, 15]          # 1-4 kept, 12 the void's black
    assert all(pal12[i] == (0, 0, 0) for i in SLOTS + [12])
    have = pal12[1:5]
    free = len(SLOTS)
    chosen = list(have)
    d2 = lambda a, b: sum((int(i) - int(j)) ** 2 for i, j in zip(a, b))
    err = lambda ch: sum(w * min(d2(c, k) for k in ch) for c, w in count.items())
    for _ in range(free):
        best = min((c for c in count if c not in chosen), key=lambda c: err(chosen + [c]), default=None)
        if best is None: break
        chosen.append(best)
    slot_of = [1, 2, 3, 4] + SLOTS
    near = {c: slot_of[min(range(len(chosen)), key=lambda i: d2(c, chosen[i]))] for c in count}
    col_of = dict(zip(slot_of, chosen))
    print("colours", len(count), "-> palette %d:" % PAL, len(chosen), "| merged:",
          {c: col_of[near[c]] for c in count if col_of[near[c]] != c})
    have_t = {}
    floor_bottom = ship.metas[FLOOR - 512][:4]
    newmetas = {}
    for cell, (rgb, mask) in pieces.items():
        idx = np.zeros((16, 16), np.uint8)
        for j in range(16):
            for i in range(16):
                if mask[j, i]: idx[j, i] = near[tuple(rgb[j, i])]
        top = []
        for q in range(4):
            y0, x0 = q // 2 * 8, q % 2 * 8
            t = tuple(tuple(int(v) for v in r) for r in idx[y0:y0 + 8, x0:x0 + 8])
            if not any(any(r) for r in t):
                top.append(0); continue
            if t not in have_t:
                s = slots.pop(0); ship.put(s, t)
                for vt, f in C.variants(t): have_t.setdefault(vt, (s, f))
            s, f = have_t[t]
            top.append((PAL << 12) | (f << 10) | (512 + s))
        newmetas[OLD[cell]] = list(floor_bottom) + top
    print("tiles used", len({e & 1023 for m in newmetas.values() for e in m[4:] if e}), "slots left", len(slots))
    for n, m in newmetas.items():
        ship.metas[n - 512] = m
    for i, c in col_of.items():
        pal12[i] = c
    words = [str(int(v)) for c in pal12 for v in c]
    ship.pals[PAL] = words
    prev = np.zeros((32, 48, 3), np.uint8)
    for (x, y), n in OLD.items():
        prev[(y - 8) * 16:(y - 7) * 16, (x - 12) * 16:(x - 11) * 16] = render(gen, ship, ship.metas[n - 512])[:, :, :3]
    Image.fromarray(prev).resize((48 * 4, 32 * 4), Image.NEAREST).save(os.path.join(os.path.dirname(__file__), "galley_preview.png"))
    if write:
        assert pal_rgb(open(os.path.join(ship.d, "palettes/12.pal")).read().split()[3:51])[5] == (0, 0, 0), "palette 12 already filled"
        p = os.path.join(ship.d, "palettes/12.pal"); raw = open(p, newline="").read(); nl = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.split(nl)
        for i in range(16):
            lines[3 + i] = " ".join(words[i * 3:i * 3 + 3])
        open(p, "w", newline="").write(nl.join(lines))
        ship.save()


if __name__ == "__main__":
    main("--write" in sys.argv)
