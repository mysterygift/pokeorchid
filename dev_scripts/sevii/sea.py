"""Pieces of open sea for the mockups, all from General: reefs, sandbars in their shallows, rock islets and dive spots."""
from sv import *
WATER, SAND, SHALLOW, ROCK = 0x170, 0x124, 0x19E, 0x71


def edge(cells, x, y, t):
    """the square for x, y out of nine: t is (nw n ne w c e sw s se) and the four inner corners (missing se, sw, ne, nw), or None"""
    f = lambda a, b: (a, b) in cells
    n, s, w, e = f(x, y - 1), f(x, y + 1), f(x - 1, y), f(x + 1, y)
    k = (0 if not n else 6 if not s else 3) + (0 if not w else 2 if not e else 1)
    if k != 4 or len(t) == 9: return t[k]
    for i, (a, b) in enumerate(((1, 1), (-1, 1), (1, -1), (-1, -1))):
        if not f(x + a, y + b): return t[9 + i]
    return t[4]


SAND_IN_SHALLOW = (0x195, 0x196, 0x197, 0x19D, SAND, 0x19F, 0x1A5, 0x1A6, 0x1A7, 0x18E, 0x18D, 0x186, 0x185)
SHALLOW_IN_SEA = (0x1AD, 0x1AE, 0x1AF, 0x1B5, SHALLOW, 0x1B7, 0x1BD, 0x1BE, 0x1BF, 0x1A4, 0x1A3, 0x19C, 0x19B)
CLIFF = (0x172, 0x17B, 0x174, 0x17A, ROCK, 0x17C, 0x182, 0x79, 0x184, 0x74, 0x89, ROCK, ROCK)


def blob(*rows):
    """(x, y, width) rows"""
    return {(x + i, y) for x, y, w in rows for i in range(w)}


def oval(cx, cy, rx, ry):
    return {(x, y) for x in range(int(cx - rx) - 1, int(cx + rx) + 2) for y in range(int(cy - ry) - 1, int(cy + ry) + 2) if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1}


def ring(cells):
    return {(x + i, y + j) for x, y in cells for i in (-1, 0, 1) for j in (-1, 0, 1)}


class Sea:
    def __init__(self, w, h):
        self.w, self.h, self.g, self.deep = w, h, [[WATER] * w for _ in range(h)], set()

    def lay(self, cells, t):
        for x, y in cells:
            if 0 <= x < self.w and 0 <= y < self.h: self.g[y][x] = edge(cells, x, y, t)

    def sandbar(self, cells):
        cells = {(x, y) for x, y in cells if (x, y - 1) in cells or (x, y + 1) in cells}   # no strips one square deep
        self.lay(ring(cells), SHALLOW_IN_SEA); self.lay(cells, SAND_IN_SHALLOW)

    def shallows(self, cells): self.lay(cells, SHALLOW_IN_SEA)

    def islet(self, cells): self.lay(cells, CLIFF)

    def dive(self, cells):
        self.deep |= cells
        for x, y in cells: self.g[y][x] = 0x14F if all((x + i, y + j) in cells for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) else 0x14E

    def free(self, x, y): return all(0 <= x + i < self.w and 0 <= y + j < self.h and self.g[y + j][x + i] == WATER for i in (0, 1) for j in (0, 1))

    def reef(self, *pts):
        for x, y in pts:
            if self.free(x, y): stamp(self.g, x, y, [[0x150, 0x151], [0x158, 0x159]])
            else: print('reef in the way at', x, y)

    def spire(self, *pts):
        for x, y in pts:
            if self.free(x, y): stamp(self.g, x, y, [[0x175, 0x176], [0x17D, 0x17E]])
            else: print('spire in the way at', x, y)

    def open(self, x, y):
        v = self.g[y][x]; return v in (WATER, 0x14E, 0x14F, SHALLOW, SAND) or v in SHALLOW_IN_SEA or v in SAND_IN_SHALLOW

    def reach(self, start):
        seen, q = {start}, [start]
        while q:
            x, y = q.pop()
            for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= a < self.w and 0 <= b < self.h and (a, b) not in seen and self.open(a, b): seen.add((a, b)); q.append((a, b))
        return seen


def mon(im, name, x, y, frame=0, size=32):
    """a Pokemon that stands on the map, 32 wide, with its feet on x, y"""
    f = os.path.join(ROOT, 'graphics', 'pokemon', name, 'overworld.png'); s = Image.open(f); n = s.height
    s = s.crop((frame * n, 0, frame * n + n, n)); a = s.convert('RGBA'); z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.getdata()]); a.putalpha(z)
    im.paste(a, (x * 16 + 8 - n // 2, y * 16 + 16 - n), a)
