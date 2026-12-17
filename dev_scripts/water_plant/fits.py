"""How many tiles each version of the visitor centre's outside takes, packed for real beside everything the map keeps. Writes nothing."""
import install_site as I
import centre_out as C
import kit
import pack

F = I.F
P = kit.pair("tosa_reserve_shrines")


def room():
    m = F.Falls.__mro__[1](F.X1 - F.X0 + 1, F.Y1 - F.Y0 + 1, "tosa_reserve_shrines", 0x001)
    g, s, _ = kit.grid("KantuFalls")
    for y in range(m.h):
        for x in range(m.w):
            m.block(x, y, g[y + F.Y0][x + F.X0], s[y + F.Y0][x + F.X0])
    return m


def tiles(m):
    """(tiles, pack). The limit is lifted, so that an overflow is counted and not fatal"""
    init = pack.Pack.__init__

    def big(self, *a, **k):
        init(self, *a, **k)
        self.limit = 900
        self.tiles += [None] * (900 - len(self.tiles))
    pack.Pack.__init__ = big
    try:
        pals = {i: [tuple(c) for c in P.pal(i)] for i in (8, 9)} | {12: [tuple(c) for c in kit.pair("tosa_port").pal(12)], 10: [tuple(c) for c in P.pal(10)], 11: [tuple(c) for c in P.pal(12)]}
        pk, _ = I.build("KantuFalls", {7: m}, I.edge("KantuPeak", "up"), pals, (6, 7), (F.X0, F.Y0, room()), {(44, 50)})
    finally:
        pack.Pack.__init__ = init
    return sum(t is not None for t in pk.tiles), pk


if __name__ == "__main__":
    print("as the map is:", tiles(room())[0], "of 496")
    for v in C.NAMES:
        print(v, tiles(C.centre(v, False))[0], "of 496")
