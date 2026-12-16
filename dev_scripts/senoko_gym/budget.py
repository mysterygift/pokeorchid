"""Tile and palette budget of the three options, measured on the pictures the sheets are made of.

Every board is split the way a metatile is: an opaque ground layer and one layer over it. Unique 8x8 tiles, flips merged; blades,
cables, gates, wind and lights in every state the shortest way shows. A tile must fit one 15-colour palette: six are General's, a
Gym has seven more."""
import cable_steps as cs
import kit
import sheets_a
import sheets_b
import sheets_c

def measure(name, boards):
    tiles, cells = {}, set()
    for b in boards:
        ls = b.layers()
        for im in ls:
            kit.tiles_of(im, tiles)
        for y in range(b.h):
            for x in range(b.w):
                cells.add(tuple(im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() for im in ls))
    gen = set()
    for n in range(512):
        gen |= set(kit.tiles_of(kit.meta("port", n)))
    mine = [k for k in tiles if k not in gen]
    moved = sorted((v for (o, _), v in kit.MOVED.items() if o == name and v), reverse=True)
    print("%s: %d tiles of its own (512 to spend), %d different cells (512 to spend), %d new or borrowed palettes (7 to spend); "
          "%d tiles had a colour moved, worst %s" % (name, len(mine), len(cells), len(kit.SETS[name]), len(moved), [round(v) for v in moved[:6]]))


if __name__ == "__main__":
    bs = []
    for i in (1, 2, 3):
        v = sheets_b.View(i)
        bs += [v.draw(s) for _, s in cs.solve(v.h)["way"]]
    measure("B", bs)
    bs = []
    for n in ("A_slope", "A_ridge"):
        h = sheets_a.Hill(n)
        seen = set()
        for s in h.path:
            if s[2:] not in seen:
                seen.add(s[2:])
                bs.append(h.draw(s))
    measure("A", bs)
