"""Kantu Peak's top shelf: as it is, and melting (docs/orchid/water_plant.md, W5). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/peak.py

The bare ground is General's own earth with snow where its grass was: one palette, no new tiles. The pools are the Peak's own, with the snow edge."""
import falls as F
from falls import kit
import falls_site as Site
from PIL import Image
from collections import Counter

KP = "kantu_peak"
X0, Y0, X1, Y1 = 20, 9, 47, 26
SNOW = {(115, 197, 164): (213, 222, 238), (164, 213, 197): (230, 238, 246), (65, 180, 131): (189, 197, 222), (24, 164, 106): (164, 172, 205)}


def shelf(melt):
    g, s, _ = kit.grid("KantuPeak")
    m = kit.Room(X1 - X0 + 1, Y1 - Y0 + 1, KP, 0x200)
    b = lambda x, y, n, solid=None: m.block(x - X0, y - Y0, n, solid)
    for y in range(Y0, Y1 + 1):
        for x in range(X0, X1 + 1):
            b(x, y, g[y][x], s[y][x])
    if not melt:
        return m
    snow = Counter(p[:3] for p in kit.meta(KP, 0x200).get_flattened_data()).most_common(4)
    base = {a: c for a, (c, _) in zip(((115, 197, 164), (164, 213, 197), (65, 180, 131), (24, 164, 106)), snow + snow)}
    flat = {(x, y) for y in range(19, 26) for x in range(X0, X1 + 1) if not s[y][x]}
    for y in range(20, 24):                                        # the deep snow has gone flat
        for x in range(30, 46):
            if (x, y) in flat and (y < 23 or x < 36):
                b(x, y, 0x200)
    bare = {(x, y) for x in range(33, 38) for y in range(19, 24)} | {(x, y) for x in range(42, 46) for y in range(21, 23)}
    for x, y in bare:
        if (x, y) not in flat and g[y][x] not in (0x23E, 0x23F, 0x206, 0x207):
            continue
        u, d, l, r = (x, y - 1) in bare or y == 19, (x, y + 1) in bare, (x - 1, y) in bare, (x + 1, y) in bare
        n = Site.EARTH[(1 if u and d else 0 if d else 2) * 3 + (1 if l and r else 0 if r else 2)]
        im = kit.recolour(kit.meta("tosa_reserve_shrines", n), base)
        if (x, y) in flat:
            m.im.paste(im, ((x - X0) * 16, (y - Y0) * 16))
            m.count("tosa_reserve_shrines", n)
    ids = (0x236, 0x237, 0x238, 0x239, 0x0A1, 0x23A, 0x23B, 0x23C, 0x23D)
    for x0, y0, x1, y1 in ((27, 19, 30, 20), (38, 19, 41, 20)):      # meltwater standing on it
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                b(x, y, ids[(0 if y == y0 else 2 if y == y1 else 1) * 3 + (0 if x == x0 else 2 if x == x1 else 1)], True)
    for x in (28, 29, 39, 40):                                             # and coming down the face
        top = 13 if x < 35 else 15
        for y in range(top, 19):
            im = fall((0x0BB if x in (28, 39) else 0x0BC) if y == top else 0x0B9)
            m.art(im, (x - X0) * 16, (y - Y0) * 16, ("fall", y == top, x % 2))
        foam = Image.new("RGBA", (16, 8), (222, 230, 238, 255))
        m.art(foam, (x - X0) * 16, (19 - Y0) * 16, ("foam",))
    for x in range(20, 28):                                        # the pool is over its edge
        b(x, 25, g[24][min(max(x, 21), 26)], True) if False else None
    for y, xs in ((23, (29,)), (24, (28, 29)), (25, (28, 29, 30))):
        for x in xs:
            b(x, y, 0x170, True)
    return m


def fall(n):
    im = kit.meta("tosa_reserve_shrines", n).copy()
    return kit.lift(im, [kit.meta("tosa_reserve_shrines", 0x001)])


def people(m):
    for n, x, y, f in (("team_aqua/aqua_member_m", 33, 21, "right"), ("team_aqua/aqua_member_f", 36, 21, "left"), ("brendan/walking", 35, 23, "up")):
        m.who(kit.person(n, f), x - X0, y - Y0)
    for x, y, n in ((32, 20, 0x285), (32, 19, 0x285)):
        im = kit.lift(kit.meta(F.CG, n), [kit.meta(F.CG, 0x2A7), kit.meta(F.AP, 0x241)])
        m.im.alpha_composite(im, ((x - X0) * 16, (y - Y0) * 16)), m.count(F.CG, n)


if __name__ == "__main__":
    a, c = shelf(False), shelf(True)
    people(c)
    kit.sheet("15_peak_melting.png", "Kantu Peak: the shelf by the cave", [("As it is now", a.render()), ("Stage 5: the caps are melting. Bare rock, meltwater pools and falls, and the pool over its edge", c.render())], 2, 1, (
        "Built from the Peak's own pieces. At stage 6 it freezes again. Nothing here is in the game.",))
