"""The crater, out of General's own mountain blocks and nothing else: the way the game draws any drop. The rim is the grass-topped cliff, the terraces are
the rock cliff, and the sea at the bottom has the rock shore. Only palettes are new (the rock and the turf, charred). A depth map goes in, blocks come out."""
import math

import kit

TURF = {(115, 197, 164): (156, 115, 115), (164, 213, 197): (189, 148, 139), (65, 180, 131): (131, 90, 90)}       # the ring is General's bare earth, so the rim is too
TAR = {(115, 197, 164): (98, 98, 123), (164, 213, 197): (123, 131, 156), (65, 180, 131): (65, 74, 106)}        # the same edge where it meets the yard

# the block for a square, by which of its neighbours lie lower
TOP = {"S": 0x087, "E": 0x086, "W": 0x085, "N": 0x0D3, "SW": 0x08D, "SE": 0x08E, "NW": 0x0FE, "NE": 0x0FF, "se": 0x06E, "sw": 0x06F, "ne": 0x107, "nw": 0x106}
ROK = {"S": 0x071, "E": 0x075, "W": 0x073, "N": 0x06C, "SW": 0x073, "SE": 0x075, "NW": 0x06B, "NE": 0x06D, "se": 0x074, "sw": 0x089, "ne": 0x094, "nw": 0x093}
POOL = {"N": 0x189, "W": 0x190, "E": 0x192, "NW": 0x180, "NE": 0x181}


def depth_of(x, y, cx, cy, a, b):
    """0 outside, 1 and 2 the terraces, 3 the sea. The rings sit a little low in the crater, so the far wall shows more than the near one"""
    r = lambda k, dy: math.hypot((x + .5 - cx) / (a - k * 1.15), (y + .5 - cy - dy) / (b - k)) < 1
    return 3 if r(5.4, 1.2) else 2 if r(2.9, .7) else 1 if r(0, 0) else 0


def edges(d, x, y):
    """which sides of this square drop away"""
    v = d(x, y)
    low = lambda i, j: d(x + i, y + j) > v
    s = ("N" if low(0, -1) else "S" if low(0, 1) else "") + ("W" if low(-1, 0) else "E" if low(1, 0) else "")
    if not s:
        for k, (i, j) in {"se": (1, 1), "sw": (-1, 1), "ne": (1, -1), "nw": (-1, -1)}.items():
            if low(i, j):
                return k
    return s


def dig(m, cx, cy, a, b, ring=1.6, yard=lambda x, y: False, keep=lambda x, y: False):
    d = lambda x, y: depth_of(x, y, cx, cy, a, b)
    burnt = lambda x, y: math.hypot((x + .5 - cx) / (a + ring), (y + .5 - cy) / (b + ring)) < 1
    P = "changu_airport"

    def put(x, y, n, colours=None):
        m.block(x, y, n, True)
        if colours:
            c = (x * 16, y * 16)
            m.im.paste(kit.recolour(kit.meta(P, n), colours), c)
    for y in range(m.h):
        for x in range(m.w):
            v, e = d(x, y), edges(d, x, y)
            if v == 0 and not e and (not burnt(x, y) or keep(x, y)):
                continue
            if v == 0 and not e:                                     # bare earth, with the edge General has for it
                u, o, l, r = [burnt(x + i, y + j) for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
                n = (0x14B if not l else 0x14D if not r else 0x14C) if not u else (0x113 if not l else 0x115 if not r else 0x114) if not o else 0x10B if not l else 0x10D if not r else 0x10C
                put(x, y, n, TAR if yard(x, y) else None)
                m.solid[y][x] = False
            elif v == 0:
                put(x, y, TOP[e], TURF)
            elif v < 3:
                up = d(x, y - 1) < v or v == 1 and d(x, y - 2) == 0      # the first drop is two blocks deep
                if up:                                               # the foot of the wall above
                    foot = lambda i: d(x + i, y) == v and not (d(x + i, y - 1) < v or v == 1 and d(x + i, y - 2) == 0)
                    n = 0x07C if v == 1 and d(x, y - 1) == 0 else 0x07B if foot(-1) else 0x07D if foot(1) else 0x07C
                else:
                    n = ROK.get(e, 0x071)
                put(x, y, n)
            else:
                o = ("N" if d(x, y - 1) < 3 else "") + ("W" if d(x - 1, y) < 3 else "E" if d(x + 1, y) < 3 else "")
                n = POOL.get(o)
                if not o:
                    n = 0x198 if d(x - 1, y - 1) < 3 else 0x19A if d(x + 1, y - 1) < 3 else 0x170
                put(x, y, n)


if __name__ == "__main__":
    m = kit.Room(34, 26, "changu_airport", 0x001)
    dig(m, 17, 13, 12, 9, yard=lambda x, y: False)
    m.render().convert("RGB").resize((34 * 32, 26 * 32), 0).save("/private/tmp/claude-501/s/198186353176/scratchpad/z.png")
