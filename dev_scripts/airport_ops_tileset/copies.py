"""Copies of the Changu pieces in other tilesets, redrawn from the installed ones. Ids, collision and behaviours
stay as they are: the new drawing goes in the tile slots the old one had.

Desalination Plant (outside): the two drums and the sacks, all in palette 10, which only the drums used. It can be run again safely.
usage: .venv/bin/python -W ignore -B dev_scripts/airport_ops_tileset/copies.py"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

CARGO = ("primary/building", "secondary/changu_cargo")
DESALINATION = {0x282: 0x285, 0x284: 0x286, 0x28C: 0x25A}         # its block: the warehouse's. Blue drum, orange drum, sacks

CONCRETE = 0x202


def render(pair, n):
    im = Image.new("RGB", (16, 16))
    pair.render_meta(im, n, 0, 0)
    return im


def desalination(slot=10):
    d = os.path.join(ROOT, "data/tilesets/secondary/desalination_plant")
    new, old = tsio.Pair(*CARGO), tsio.Pair("primary/general", "secondary/desalination_plant")
    raw = bytearray(open(d + "/metatiles.bin", "rb").read())
    entries = list(struct.unpack("<%dH" % (len(raw) // 2), raw))
    users = {512 + i // 8 for i, e in enumerate(entries) if e >> 12 == slot}
    assert users <= set(DESALINATION), "palette %d is used by %s" % (slot, sorted(map(hex, users - set(DESALINATION))))
    colours, art = [], {}
    for a, b in DESALINATION.items():
        mine, theirs = old.meta(a), new.meta(b)
        for q in range(4, 8):
            t, pal, flip = new.tile(theirs[q] & 1023), new.pal(theirs[q] >> 12), theirs[q] >> 10 & 3
            t = [r[::-1] if flip & 1 else r for r in (t[::-1] if flip & 2 else t)]
            i = mine[q] & 1023
            others = {512 + k // 8 for k, e in enumerate(entries) if e & 1023 == i} - {a}
            assert i >= 512 and not others and i not in art, hex(i)
            for r in t:
                for v in r:
                    if v and tuple(pal[v]) not in colours:
                        colours.append(tuple(pal[v]))
            art[i] = [[colours.index(tuple(pal[v])) + 1 if v else 0 for v in r] for r in t]
            entries[(a - 512) * 8 + q] = i | slot << 12
    assert len(colours) <= 15, len(colours)
    # plain concrete under each: the old ground tiles had holes cut in the shape of the old pieces
    for a in DESALINATION:
        k, g = (a - 512) * 8, (CONCRETE - 512) * 8
        entries[k:k + 4] = entries[g:g + 4]
    im = Image.open(d + "/tiles.png")
    px = im.load()
    for i, t in art.items():
        for y in range(8):
            for x in range(8):
                px[(i - 512) % 16 * 8 + x, (i - 512) // 16 * 8 + y] = t[y][x]
    im.save(d + "/tiles.png", bits=4)
    open(d + "/metatiles.bin", "wb").write(struct.pack("<%dH" % len(entries), *entries))
    p = "%s/palettes/%02d.pal" % (d, slot)
    was = open(p, newline="").read()
    nl = "\r\n" if "\r\n" in was else "\n"
    rows = was.split(nl)
    for k, c in enumerate(colours + [(0, 0, 0)] * (15 - len(colours))):
        rows[4 + k] = "%d %d %d" % c
    open(p, "w", newline="").write(nl.join(rows))
    done = tsio.Pair("primary/general", "secondary/desalination_plant")
    for a, b in DESALINATION.items():
        bad = sum(x != y for x, y in zip(render(done, a).get_flattened_data(), render(new, b).get_flattened_data()))
        print("desalination_plant %#x: %d pixels off the warehouse's" % (a, bad))


if __name__ == "__main__":
    desalination()
