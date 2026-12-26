"""Vector-to-pixel helpers for the Team Torrent logo concepts.

Shapes are drawn supersampled (SS x) in 1x screen coordinates on a 240x160
canvas, mirrored about x = 120 (so every tile on the right is an h-flip of one
on the left, as in team_aqua.bin), then turned into evil_team.pal indices the
way team_aqua.png is drawn: white (15) fill, a 3 px black (1) outline outside
it, and on V2 the two greys (2 = 106, 3 = 164) stepping the diagonals inside
the white edge.
"""
import math
from PIL import Image, ImageDraw

SS = 8
W, H = 240, 160
WHITE, BLACK, G_DARK, G_MID, G_LIGHT = 15, 1, 2, 3, 4


class Canvas:
    def __init__(self):
        self.im = Image.new('L', (W * SS, H * SS), 0)
        self.d = ImageDraw.Draw(self.im)

    def _p(self, pts):
        return [(x * SS, y * SS) for x, y in pts]

    def poly(self, pts, on=True):
        self.d.polygon(self._p(pts), fill=255 if on else 0)

    def ellipse(self, cx, cy, rx, ry, on=True):
        self.d.ellipse([(cx - rx) * SS, (cy - ry) * SS, (cx + rx) * SS, (cy + ry) * SS],
                       fill=255 if on else 0)

    def circle(self, cx, cy, r, on=True):
        self.ellipse(cx, cy, r, r, on)

    def rect(self, x0, y0, x1, y1, on=True):
        self.d.rectangle([x0 * SS, y0 * SS, x1 * SS - 1, y1 * SS - 1], fill=255 if on else 0)

    def rrect(self, x0, y0, x1, y1, r, on=True):
        self.d.rounded_rectangle([x0 * SS, y0 * SS, x1 * SS - 1, y1 * SS - 1], r * SS,
                                 fill=255 if on else 0)

    def stroke(self, pts, width, on=True):
        """Thick polyline with round joints."""
        p = self._p(pts)
        self.d.line(p, fill=255 if on else 0, width=int(width * SS), joint='curve')
        for x, y in p:
            r = width * SS / 2
            self.d.ellipse([x - r, y - r, x + r, y + r], fill=255 if on else 0)

    def mirror(self):
        """Copy the left half onto the right, mirrored about x = 120."""
        half = self.im.crop((0, 0, W * SS // 2, H * SS))
        self.im.paste(half.transpose(Image.FLIP_LEFT_RIGHT), (W * SS // 2, 0))

    def coverage(self):
        small = self.im.resize((W, H), Image.BOX)
        px = small.load()
        return [[px[x, y] / 255.0 for x in range(W)] for y in range(H)]


def bezier(p0, p1, p2, p3=None, n=24):
    pts = []
    for i in range(n + 1):
        t = i / n
        if p3 is None:
            x = (1 - t) ** 2 * p0[0] + 2 * (1 - t) * t * p1[0] + t * t * p2[0]
            y = (1 - t) ** 2 * p0[1] + 2 * (1 - t) * t * p1[1] + t * t * p2[1]
        else:
            x = ((1 - t) ** 3 * p0[0] + 3 * (1 - t) ** 2 * t * p1[0]
                 + 3 * (1 - t) * t * t * p2[0] + t ** 3 * p3[0])
            y = ((1 - t) ** 3 * p0[1] + 3 * (1 - t) ** 2 * t * p1[1]
                 + 3 * (1 - t) * t * t * p2[1] + t ** 3 * p3[1])
        pts.append((x, y))
    return pts


def arc(cx, cy, r, a0, a1, n=32, ry=None):
    ry = r if ry is None else ry
    return [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * i / n)),
             cy + ry * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n + 1)]


DISK3 = [(dx, dy) for dy in range(-3, 4) for dx in range(-3, 4) if dx * dx + dy * dy <= 10]


def to_indices(cov, version, outline=3):
    """cov: HxW coverage. V1: hard threshold, white + black. V2: greys on the
    diagonals like team_aqua.png."""
    disk = [(dx, dy) for dy in range(-outline, outline + 1) for dx in range(-outline, outline + 1)
            if dx * dx + dy * dy <= outline * outline + 1]
    g = [[0] * W for _ in range(H)]
    if version == 1:
        shape = [[cov[y][x] >= 0.5 for x in range(W)] for y in range(H)]
    else:
        shape = [[cov[y][x] >= 0.3 for x in range(W)] for y in range(H)]
    for y in range(H):
        for x in range(W):
            if shape[y][x]:
                c = cov[y][x]
                if version == 1 or c >= 0.8:
                    g[y][x] = WHITE
                elif c >= 0.55:
                    g[y][x] = G_MID
                else:
                    g[y][x] = G_DARK
    for y in range(H):
        for x in range(W):
            if shape[y][x]:
                continue
            for dx, dy in disk:
                xx, yy = x + dx, y + dy
                if 0 <= xx < W and 0 <= yy < H and shape[yy][xx]:
                    g[y][x] = BLACK
                    break
    # Greys only belong on the white's edge next to the outline: a grey pixel
    # with no black neighbour is pushed back to white so no grey islands form.
    if version == 2:
        for y in range(H):
            for x in range(W):
                if g[y][x] in (G_DARK, G_MID):
                    if not any(0 <= x + dx < W and 0 <= y + dy < H and g[y + dy][x + dx] == BLACK
                               for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, -1), (1, -1), (-1, 1))):
                        g[y][x] = WHITE
    return g
