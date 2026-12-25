"""Drawing cave plans by rectangles and blobs, so every square is placed by its coordinates (x, y as in Porymap)."""


class Grid:
    def __init__(self, w, h, ch='#'):
        self.w, self.h = w, h
        self.g = [[ch] * w for _ in range(h)]

    def ok(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def put(self, x, y, ch):
        assert self.ok(x, y), (x, y)
        self.g[y][x] = ch

    def get(self, x, y):
        return self.g[y][x] if self.ok(x, y) else '#'

    def fill(self, x0, y0, x1, y1, ch='.'):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if self.ok(x, y):
                    self.g[y][x] = ch

    def room(self, x0, y0, x1, y1, ch='.', cut=1):
        """a rectangle with its corners cut back in steps, so it reads as rock, not a box"""
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                dy = min(y - y0, y1 - y)
                dx = min(x - x0, x1 - x)
                if dx + dy < cut:
                    continue
                self.put(x, y, ch)

    def blob(self, cx, cy, rx, ry, ch='~', only=None):
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                if self.ok(x, y) and ((x - cx) / (rx + .35)) ** 2 + ((y - cy) / (ry + .35)) ** 2 <= 1:
                    if only is None or self.g[y][x] in only:
                        self.g[y][x] = ch

    def line(self, pts, w=2, ch='.'):
        """an L-shaped corridor through the points, w squares wide (to the right of / below each point)"""
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            if x0 == x1:
                self.fill(x0, min(y0, y1), x0 + w - 1, max(y0, y1) + w - 1, ch)
            elif y0 == y1:
                self.fill(min(x0, x1), y0, max(x0, x1) + w - 1, y0 + w - 1, ch)
            else:
                self.fill(min(x0, x1), y0, max(x0, x1) + w - 1, y0 + w - 1, ch)
                self.fill(x1, min(y0, y1), x1 + w - 1, max(y0, y1) + w - 1, ch)

    def text(self):
        return '\n'.join(''.join(r) for r in self.g)
