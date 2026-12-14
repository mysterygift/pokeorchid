"""Round 6: the owner's final picks for the reserve, the lantern and burner redrawn, and the forest temple as a recolour of the
waterfall's (same tiles, its own two palettes). Nothing is installed.
usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_r6.py"""
from collections import Counter

import mockups_r5 as N
import solid as D
import temples as T
import water as A

S, M, Scene = N.S, N.M, N.Scene
# accepted versions: rocks, hop stones and the forest's roped stone from round 4; the rest from solid.py
mossy, hop = A.mossy2, lambda: A.bump(2)
STONE_FALLS = {                                              # forest colour -> waterfall colour, the same tiles
    (172, 197, 230): (230, 230, 205), (156, 164, 189): (222, 222, 180), (131, 131, 139): (189, 189, 156), (131, 90, 90): (131, 131, 90), (98, 65, 82): (65, 74, 106),
    (246, 230, 172): (189, 230, 222), (222, 180, 164): (98, 172, 180), (180, 255, 131): (189, 230, 222), (131, 197, 98): (148, 213, 197), (57, 139, 49): (98, 172, 180), (57, 82, 0): (98, 148, 123)}


def stone(kind):
    """round 4's forest stone as it was; the waterfall's is the same stone recoloured"""
    a = T.stone("forest", 2)
    if kind == "falls":
        a.px = [[STONE_FALLS[c] if c else None for c in r] for r in a.px]
    return a

lantern = D.stone_lantern
house = D.spirit_house                                      # takes the incense burner's place


ROOF_ROWS = 48                                              # above this a tile prefers palette 0, below it palette 1


def layers(a):
    """{(x, y): palette} for the temple's two palettes: a tile takes one whole if it can, else both layers of its metatile"""
    out = {}
    for ty in range(0, a.h, 8):
        pals = (0, 1) if ty < ROOF_ROWS else (1, 0)
        for tx in range(0, a.w, 8):
            cells = [(x, y) for y in range(ty, ty + 8) for x in range(tx, tx + 8) if a.px[y][x]]
            cols = {a.px[y][x] for x, y in cells}
            one = [p for p in pals if cols <= S.PALS[p]]
            for x, y in cells:
                out[x, y] = one[0] if one else 1 if a.px[y][x] in S.PALS[1] else 0
    return out


F = T.FOREST
TILE, WALL, CREAM = (222, 106, 98), (164, 98, 90), (255, 197, 148)
# waterfall colour -> forest colour, for each of the temple's two palettes. All forest colours are palette 2's and 3's
TO_FOREST = {
    0: {(255, 255, 255): (164, 213, 197), (222, 230, 238): CREAM, (189, 205, 230): CREAM, (156, 180, 222): (222, 148, 115), (131, 131, 139): (106, 90, 90),
        (98, 98, 123): WALL, (65, 74, 106): (65, 57, 49), (115, 189, 246): (65, 180, 131), (98, 164, 222): (24, 164, 106), (82, 139, 197): TILE,
        (74, 115, 172): WALL, (98, 172, 238): (24, 164, 106), (189, 189, 131): (205, 65, 82)},
    1: {(255, 255, 255): CREAM, (222, 230, 238): (213, 213, 213), (189, 205, 230): (189, 189, 189), (156, 180, 222): (164, 164, 164), (131, 131, 139): WALL,
        (98, 98, 123): (106, 90, 90), (65, 74, 106): (65, 57, 49), (41, 49, 90): (65, 49, 65), (255, 189, 131): (255, 197, 148), (238, 148, 115): (222, 148, 115),
        (222, 106, 98): (222, 106, 98), (205, 65, 82): (205, 65, 82), (98, 172, 238): (24, 164, 106), (115, 189, 246): (65, 180, 131)}}


def temple(kind):
    a = D.temple("falls", "double")
    if kind == "forest":
        for (x, y), p in layers(a).items():
            a.px[y][x] = TO_FOREST[p][a.px[y][x]]
    return a


def parts(a, two=False):
    """the tiles art needs, as patterns of (palette, colour), flips merged"""
    lay = layers(a) if two else {}
    out = set()
    for ty in range(0, a.h, 8):
        for tx in range(0, a.w, 8):
            for p in (0, 1) if two else (None,):
                t = [[a.px[y][x] if lay.get((x, y)) == p else None for x in range(tx, tx + 8)] for y in range(ty, ty + 8)]
                if any(c for r in t for c in r):
                    out.add(min((tuple(map(tuple, k)) for k in (t, [r[::-1] for r in t], t[::-1], [r[::-1] for r in t[::-1]])), key=repr))
    return out


if __name__ == "__main__":
    S.PALS[6] = set(TO_FOREST[0].values()); S.PALS[11] = set(TO_FOREST[1].values())   # the forest temple's own two
    total = set()
    for n, a in (("temple", temple("falls")), ("statue", D.statue()), ("lantern", lantern("falls")), ("spirit house", house("falls")), ("roped stone", stone("falls")), ("mossy", mossy()), ("hop", hop()), ("collar", M.collar(2))):
        p = parts(a, n == "temple"); total |= p
        print("%-14s %d" % (n, len(p)))
    print("set", len(total))
    pairs = {(p, q) for f in (lantern, house, stone) for p, q in zip(sum(f("falls").px, []), sum(f("forest").px, [])) if p}
    print("small pieces: %d colour slots of 15 to share tiles" % len(pairs))
    rows = [(k, {"falls": "Waterfall", "forest": "Forest (the same tiles, recoloured)"}[k]) for k in ("falls", "forest")]
    cells = []
    for k, t in rows:
        s = Scene([[1] * 11 for _ in range(11)])
        s.solid(k + " temple", temple(k), 48, 8).solid("statue", D.statue(), 24, 112).solid("statue", D.statue(), 120, 112)
        s.solid(k + " lantern", lantern(k), 16, 64).solid(k + " lantern", lantern(k), 144, 64).solid(k + " stone", stone(k), 16, 16).solid(k + " house", house(k), 72, 112)
        cells.append((t, s.npc("picnicker.png", 80, 152, 1).im))
    S.page("r6_0_reserve", "Reserve shrines, your picks", "Positions only for show. Nothing is installed.", cells, 2, 3)
    row = [N.two({"falls": "Waterfall", "forest": "Forest"}[k], 7, 4, 1, [("a", D.inked(D.LANTERN3, k), 16, 48), ("b", D.inked(D.BURNER3, k), 56, 48)],
                 [(k + " lantern", lantern(k), 16, 48), (k + " house", house(k), 48, 48)], ("hiker.png", 88, 32))
           for k in ("falls", "forest")]
    M.compare("r6_1_lantern_house", "Lantern on a plinth, and the spirit house", "The spirit house takes the incense burner's place.", [[c] for c in row], 5)
    for b in N.BAD:
        print("CLASH", b)
