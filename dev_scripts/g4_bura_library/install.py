"""Install G4's inside: Bura City's library as one big room, as the owner picked (inside3.room_mix: round 2's pieces with
the perspective pass's Unown case and rope, 25 Dec 2026), from the code that drew the sheet. The door on Bura's map is install_outside.py's.

  gTileset_BuraLibrary   new secondary on gTileset_Building: the Pokémon School's cells as they are (its palettes 6 and 7),
                         and every borrowed and new piece (bookcases, rugs, the Unown case, lamps, the newspaper stand and
                         rack, armchairs, the counter and the trolley) in the top layer over them, in palettes packed from
                         the pieces' own colours (all vanilla colours).
  layout                 BuraCity_Library (28 x 19)

    .venv/bin/python -B dev_scripts/g4_bura_library/install.py           write
    .venv/bin/python -B dev_scripts/g4_bura_library/install.py --check   render back from the files and compare
"""
import os
import struct
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
G3 = os.path.join(HERE, "..", "g3_city_hall")
sys.path.insert(0, HERE)
sys.path.insert(0, G3)
from PIL import Image  # noqa: E402

import tsfiles as T  # noqa: E402
import common as C  # noqa: E402

SCH_DIR = "data/tilesets/secondary/pokemon_school"
OUT = "data/tilesets/secondary/bura_library"
NAME = "BuraCity_Library"
BLOCK = 0x0400
KEEP = (6, 7, 11)        # 11: the school's all-black palette, for the dark band along the top of its walls
DOOR = [(13, 18), (14, 18)]


def _cells(x0, y0, x1, y1):
    return [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]


# what stands in the way, from inside2.room(): everything else (the floor, both rugs, the mat) is walked on
BLOCKED = set(
    _cells(0, 0, 27, 2)                                                      # the wall (row 3 is its shadow on the floor)
    + [c for y in (9, 12, 15) for c in _cells(0, y, 9, y + 1)]               # the stacks
    + _cells(12, 6, 15, 8) + _cells(11, 9, 16, 9)                            # the Unown case and its rope
    + [c for y in (12, 15) for x in (12, 14, 16) for c in ((x, y), (x, y + 1))]   # the reading desks
    + _cells(20, 4, 20, 5) + _cells(22, 4, 23, 5) + _cells(25, 4, 26, 5)     # back issues, today's paper, the rack
    + [(21, 7), (21, 8), (25, 7), (25, 8)]                                   # armchairs
    + _cells(20, 14, 23, 14) + _cells(20, 15, 20, 17) + _cells(23, 15, 23, 17)   # the counter
    + [(25, 15), (25, 16)])                                                  # the returns trolley


def record():
    orig = C.Room._place

    def _place(self, cell, x, y, piece, src=None, mid=None):
        if not hasattr(self, "cells_at"):
            self.cells_at = {}
        if not piece:
            self.cells_at[(int(x), int(y))] = (src, mid)
        return orig(self, cell, x, y, piece, src, mid)
    C.Room._place = _place
    import inside2 as I
    import inside3 as I3
    r = I3.room_mix()              # V1 with the V2 Unown case and rope (the owner's pick, 25 Dec 2026)
    return r, I


def palettes(r, I):
    """the school's 16 palettes with slots 6 and 7 kept; the pieces' colours that no kept or primary palette holds,
    packed into the slots after them"""
    sch = C.tset(I.SCH)
    pals = [list(p) for p in sch.pals]
    kept = [set(c for c in pals[n][1:] if c != (0, 0, 0)) for n in KEEP if n != 11]
    prim = [set(p[1:]) for p in sch.pals[:6]]
    needs = []
    for pos, rows in C._tiles_of(r.layer).items():
        cols = {c for row in rows for c in row if c is not None}
        if not any(cols <= p for p in kept + prim):
            needs.append(cols)
    groups, clashes = C.pack_palettes(needs)
    assert not clashes, clashes
    free = [n for n in range(6, 13) if n not in KEEP]
    assert len(groups) <= len(free), (len(groups), free)
    out = [list(p) for p in pals]
    for n in range(6, 16):
        if n not in KEEP:
            out[n] = [(0, 0, 0)] * 16
    for n, g in zip(free, groups):
        cols = sorted(g)
        out[n] = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))
    return out, KEEP + tuple(free[:len(groups)])


def quads(im16):
    return [tuple(im16.crop(((q & 1) * 8, (q >> 1) * 8, (q & 1) * 8 + 8, (q >> 1) * 8 + 8)).getdata()) for q in range(4)]


def build():
    import importlib.util
    spec = importlib.util.spec_from_file_location("g3_install", os.path.join(G3, "install.py"))
    G3I = importlib.util.module_from_spec(spec)    # Pack, remap, quantise, nearest, _entry_rgba
    spec.loader.exec_module(G3I)
    r, I = record()
    sch = C.tset(I.SCH)
    tiles, metas, attrs = T.read_tiles(SCH_DIR), T.read_metas(SCH_DIR), T.read_attrs(SCH_DIR)
    prim_attrs = T.read_attrs("data/tilesets/primary/building")
    pals, slots = palettes(r, I)
    cand = (0, 1, 2, 3, 4, 5) + slots
    # each school block's usual collision on the vanilla school
    # (Orchid removed Rustboro's school; its vanilla map is in git, before 1d1d50b3a2)
    import subprocess
    raw = struct.unpack("<132H", subprocess.run(["git", "show", "1d1d50b3a2^:data/layouts/RustboroCity_PokemonSchool/map.bin"],
                                                cwd=T.ROOT, capture_output=True, check=True).stdout[:264])
    usual = {}
    for v in raw:
        usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    bits = {k: c.most_common(1)[0][0] << 10 for k, c in usual.items()}
    pack = G3I.Pack()
    stats = Counter()
    grid = []
    for y in range(r.h):
        for x in range(r.w):
            src, mid = r.cells_at[(x, y)]
            assert src == I.SCH, (x, y, src)
            van = metas[mid - 512] if mid >= 512 else sch.p.metas[mid]
            for e in van:
                assert (e & 0x3FF) < 512 or (e >> 12) in KEEP or not any(tiles[(e & 0x3FF) - 512]), (
                    "school cell outside its palettes", hex(mid), hex(e))
            low = [G3I.remap(e, tiles, pack) for e in van[:4]]
            high = [G3I.remap(e, tiles, pack) for e in van[4:]]
            pq = quads(r.layer.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)))
            npx = sum(1 for q in pq for c in q if c[3])
            for q in range(4):
                if all(c[3] == 0 for c in pq[q]):
                    continue
                top = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
                if van[4 + q] & 0x3FF:
                    top.paste(G3I._entry_rgba(sch, van[4 + q]), (0, 0))
                pim = Image.new("RGBA", (8, 8))
                pim.putdata(list(pq[q]))
                top.alpha_composite(pim)
                done = False
                for n in cand:
                    t = G3I.quantise(list(top.getdata()), pals[n])
                    if t is not None:
                        high[q] = pack.tile(t) | n << 12
                        stats["top"] += 1
                        done = True
                        break
                if done:
                    continue
                flat = G3I._entry_rgba(sch, van[q], opaque=True)
                flat.alpha_composite(top)
                for n in cand:
                    t = G3I.quantise(list(flat.getdata()), pals[n])
                    if t is not None:
                        low[q], high[q] = pack.tile(t) | n << 12, 0
                        stats["flattened"] += 1
                        done = True
                        break
                if not done:
                    n, t = G3I.nearest(list(flat.getdata()), [(n, pals[n]) for n in cand])
                    low[q], high[q] = pack.tile(t) | n << 12, 0
                    stats["refit"] += 1
            attr = attrs[mid - 512] if mid >= 512 else prim_attrs[mid]     # the door mats keep their warp (0x65)
            cb = BLOCK if (x, y) in BLOCKED else bits[mid] & ~BLOCK if (x, y) in DOOR else bits[I.FLOOR] & ~BLOCK
            grid.append(pack.meta(low + high, attr) | cb)
    return dict(r=r, I=I, pack=pack, pals=pals, slots=slots, grid=grid, stats=stats)


def install():
    b = build()
    p = b["pack"]
    T.cover_people(p.metas, p.attrs, [(b["r"].w, b["r"].h, b["grid"])])    # the rugs and pieces under the people
    T.write_tileset(OUT, p.tiles, p.metas, p.attrs, b["pals"])
    T.write_layout_bin(NAME, b["r"].w, b["r"].h, b["grid"], [0x201] * 4)
    print("gTileset_BuraLibrary: %d tiles, %d blocks, palettes in slots %s (6, 7, 11 the school's); quadrants %s" % (
        p.used(), sum(1 for m in p.metas if m), b["slots"], dict(b["stats"])))
    return b


def check():
    """render the room back from the installed files and compare it with the sheet's (without people)"""
    import inside2 as I
    C._SETS.clear()
    ts = C.Tilesets("gTileset_Building", "gTileset_BuraLibrary")
    w, h = I.W, I.H
    raw = struct.unpack("<%dH" % (w * h), open(T.p("data/layouts", NAME, "map.bin"), "rb").read())
    out = Image.new("RGBA", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            out.alpha_composite(ts.metatile(raw[y * w + x] & 0x3FF), (x * 16, y * 16))
    import inside3 as I3
    want = I3.room_mix().im.convert("RGBA")
    diff = sum(1 for a, c in zip(out.getdata(), want.getdata()) if a[:3] != c[:3])
    os.makedirs(os.path.join(HERE, "mockups", "installed"), exist_ok=True)
    out.save(os.path.join(HERE, "mockups", "installed", NAME + ".png"))
    print(NAME, "pixels differing from the sheet's room:", diff)
    return diff


if __name__ == "__main__":
    check() if "--check" in sys.argv else install()
