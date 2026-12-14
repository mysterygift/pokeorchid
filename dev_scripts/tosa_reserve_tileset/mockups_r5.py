"""Round 5 sheets: the last version of every pick against the same piece rebuilt as solids (solid.py). Nothing is installed.
usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_r5.py"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_r4 as M  # noqa: E402
import solid as D  # noqa: E402
import temples as T  # noqa: E402
import water as A  # noqa: E402

S, R = M.S, M.R
M.HOUSE = ["Before", "After"]
BAD, COUNT = [], {}
# the ground's own colours, one step darker: shade falls right and below
DARK = {(115, 197, 164): (65, 180, 131), (164, 213, 197): (115, 197, 164), (65, 180, 131): (24, 164, 106),
        (222, 205, 131): (213, 180, 106), (238, 230, 164): (222, 205, 131), (213, 180, 106): (205, 156, 82),
        (222, 180, 164): (189, 148, 139), (189, 148, 139): (156, 115, 115), (238, 213, 205): (222, 180, 164)}


def fit(name, a):
    """counts 8x8 tiles. One palette each; a tile with no gaps may use two, because it can fill both layers of its metatile"""
    n = set()
    for ty in range(0, a.h, 8):
        for tx in range(0, a.w, 8):
            t = a.crop(tx, ty, 8, 8).px
            cols = {c for r in t for c in r if c}
            if not cols:
                continue
            split = [set()]
            if not any(cols <= p for p in S.PALS.values()):
                pairs = [(i, j) for i in S.PALS for j in S.PALS if i < j and cols <= S.PALS[i] | S.PALS[j]]
                if any(None in r for r in t) or not pairs:
                    BAD.append((name, tx, ty, "gap" if pairs else "palette", sorted(cols))); continue
                split = [cols - S.PALS[pairs[0][0]], S.PALS[pairs[0][0]]]
            for part in split:
                u = [[c if not part or c in part else None for c in r] for r in t]
                v = [tuple(map(tuple, k)) for k in (u, [r[::-1] for r in u], u[::-1], [r[::-1] for r in u[::-1]])]
                n.add(min(v, key=repr))
    COUNT[name] = len(n)


class Scene(S.Scene):
    def solid(self, name, a, x, y, shade=3):
        fit(name, a)
        on = {(i, j) for j in range(a.h) for i in range(a.w) if a.px[j][i]}
        if shade:
            base = {}
            for i, j in on:
                base[i] = max(j, base.get(i, 0))
            cells = {(i + k, j + k // 2 - (shade - 1) // 2) for i, b in base.items() if b > a.h - (5 if a.w == 16 else 12) for j in range(b - (3 if a.w == 16 else min(8, a.h // 5)), b + 1) for k in range(1, shade + 1)} - on
            for i, j in cells:
                if 0 <= x + i < self.im.width and 0 <= y + j < self.im.height:
                    c = self.im.getpixel((x + i, y + j)); self.im.putpixel((x + i, y + j), DARK.get(c, c))
        for i, j in on:
            if 0 <= x + i < self.im.width and 0 <= y + j < self.im.height:
                self.im.putpixel((x + i, y + j), a.px[j][i])
        return self


def two(title, w, h, ground, old, new, npc=None):
    """old, new: [(name, art, x, bottom y)]"""
    out = []
    for k, f in enumerate((old, new)):
        s = Scene([[ground] * w for _ in range(h)])
        for n, a, x, b in f:
            s.solid(n, a, x, b - a.h, 3 if k else 0) if k else s.put(n, a, x, b - a.h)
        out.append(s.npc(*npc).im if npc else s.im)
    return title, out


def small(kind):
    return two("Roped stone, lantern, incense burner", 8, 4, 1, [(kind, T.stone(kind, 2), 16, 48), (kind, T.lantern(kind, 2), 48, 48), (kind, T.small(T.BURNER, kind), 80, 48)],
               [(kind + " stone", D.stone(kind), 16, 48), (kind + " lantern", D.lantern(kind), 48, 48), (kind + " burner", D.burner(kind), 80, 48)], ("hiker.png", 104, 32))


def lion(ground):
    return two("Arcanine statue", 7, 5, ground, [("lion", T.lion(2), 16, 64), ("lion", T.lion(2), 80, 64)], [("statue", D.statue(), 8, 64), ("statue", D.statue(), 72, 64)], ("hiker.png", 48, 48, 1))


def temple(kind, style, title):
    h = {"gate": 8, "double": 8, "tower": 9}[style]
    return two(title, 7, h, 1, [(kind, T.temple(kind, style, 2), 16, h * 16 - 16)], [("%s %s" % (kind, style), D.temple(kind, style), 16, h * 16 - 16)], ("hiker.png", 94, h * 16 - 18))


def water():
    row = [two("Mossy rock", 5, 4, 0x170, [("m", A.mossy2(), 16, 32), ("m", A.mossy2(), 40, 56)], [("mossy rock", D.rock(), 16, 32), ("mossy rock", D.rock(), 40, 56)])]
    ims = []
    for k in (0, 1):
        s = Scene([[0x1, 0x190] + [0x170] * 3 + [0x192, 0x1]] * 4)
        for x, y in ((32, 32), (48, 32), (64, 32), (32, 16)):
            s.solid("hop stone" if k else "old", D.rock("hop") if k else A.bump(2), x, y, 0)
        R.bike(s, 56, 22, 18, True); ims.append(s.im)
    return [[row[0], ("Hop stones", ims)]]


def together():
    out = []
    for t, kind, style in (("Waterfall, B double roof", "falls", "double"), ("Forest, A gate hall", "forest", "gate")):
        s = Scene([[1] * 11 for _ in range(11)])
        s.solid("x", D.temple(kind, style), 48, 8).solid("x", D.statue(), 24, 112).solid("x", D.statue(), 120, 112)
        s.solid("x", D.lantern(kind), 16, 64).solid("x", D.lantern(kind), 144, 64).solid("x", D.stone(kind), 8, 24).solid("x", D.burner(kind), 80, 120)
        out.append((t, s.npc("picnicker.png", 80, 152, 1).im))
    s = Scene([[0x71] * 11 for _ in range(10)])
    s.solid("x", D.temple("volcano", "hall"), 48, 8).solid("x", D.statue(), 24, 88).solid("x", D.statue(), 120, 88).solid("x", D.fang(), 16, 40).solid("x", D.wide(), 136, 40)
    out.append(("Volcano", s.npc("hiker.png", 80, 112, 1).im))
    s = Scene([[0x121] * 11 for _ in range(10)]).solid("x", D.desert(), 48, 16).solid("x", D.statue(), 16, 88).solid("x", D.statue(), 128, 88)
    out.append(("Desert", s.npc("picnicker.png", 80, 112, 1).im))
    return out


if __name__ == "__main__":
    S.page("r5_0_together", "Rebuilt from their footprints", "Positions only for show. Nothing is installed.", together(), 2, 3)
    for i, k in enumerate(("falls", "forest")):
        M.compare("r5_%d_%s" % (i + 1, k), {"falls": "Waterfall", "forest": "Forest"}[k] + " (Tosa Reserve tileset)", "Same colours, rebuilt as solids.",
                  [[small(k), lion(1)], [temple(k, "gate", "A  Gate hall"), temple(k, "double", "B  Double roof")], [temple(k, "tower", "C  Hall with a tower behind")]])
    M.compare("r5_3_volcano", "Volcano (Lavaridge tileset)", "Same colours, rebuilt as solids.", [
        [two("Cracked fang, wide shrine", 7, 4, 0x71, [("f", T.fang(2), 16, 48), ("w", T.lava_wide(2), 48, 48)], [("volcano fang", D.fang(), 16, 48), ("volcano wide", D.wide(), 48, 48)], ("hiker.png", 88, 32)), lion(0x71)],
        [two("Large hall", 7, 7, 0x71, [("h", T.lava_hall(2), 16, 96)], [("volcano hall", D.temple("volcano", "hall"), 16, 96)], ("hiker.png", 94, 94))]])
    M.compare("r5_4_desert", "Desert temple (Tanoby Delta tileset)", "Same colours, rebuilt as solids.", [[two("Stepped temple", 7, 7, 0x121, [("d", T.desert(2), 16, 96)], [("desert temple", D.desert(), 16, 96)], ("hiker.png", 94, 94))]])
    M.compare("r5_5_water", "Water stones (Tosa Reserve tileset)", "General's own rock and its lapping collar are unchanged.", water())
    for b in BAD:
        if b[0] not in ("x", "old"):
            print("CLASH", b)
    for k, n in sorted(COUNT.items()):
        if k not in ("x", "old"):
            print("%-18s %d tiles" % (k, n))
