"""Pieces taken over, pixel for pixel, from gTileset_ChanguAirport: what the cargo room already uses. They keep their
metatile ids, so ChanguAirport_Cargo can change tileset without being redrawn."""
from kit import Art, C, PALETTES, Piece  # noqa: F401  (kit also puts tsio on the path)
import tsio

MAT = 11
IDS = {"tarmac": 577, "hatch": 671, "mat l": 974, "mat r": 975, "belt l": 996, "belt m": 997, "belt r": 998}
IDS.update(zip(["n%d" % i for i in range(10)], (558, 559, 613, 614, 615, 560, 561, 616, 617, 618)))
IDS.update(("crate %d" % i, i) for i in (621, 622, 623, 539, 590, 591, 543, 598, 599, 547, 606, 607))
IDS.update(("line %d" % i, i) for i in (652, 653, 654, 655, 660, 661, 662, 663, 668, 669, 670))


def pieces():
    pair = tsio.Pair("primary/general", "secondary/changu_airport")
    out = []
    for name, m in IDS.items():
        a = Art()
        for k, e in enumerate(pair.meta(m)):
            if (k < 4) != (name == "tarmac") or not e & 1023:
                continue
            t, pal = pair.tile(e & 1023), pair.pal(e >> 12)
            pool = {"mat": MAT, "bel": 8, "cra": 7}.get(name[:3], 6)
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                    if v:
                        c = min(PALETTES[pool], key=lambda q: (sum((i - j) ** 2 for i, j in zip(q, pal[v])), q != C.U1))
                        err = max(abs(i - j) for i, j in zip(c, pal[v]))
                        assert err <= 32, (name, pal[v], c)
                        if err > 8:
                            NEAR.add((name[:4], pal[v], c))
                        a.put(k % 2 * 8 + x, k // 2 % 2 * 8 + y, c)
        out.append(Piece(name, a, None if name == "tarmac" else "tarmac", solid=name[:3] in ("bel", "cra"), group="carried over"))
    return out


NEAR = set()
