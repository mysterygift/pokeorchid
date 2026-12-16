"""Option A, "Into the wind": the slope and the ridge, drawn from layouts/A_*.txt and the route ./wind solve prints."""
import os
import subprocess
import sys

import kit
from kit import T, Board, Sheet, boulder, combed, gate, meta, person, piece, pokemon, rail, sail_cart, turbine

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
WIND = os.environ.get("WIND", os.path.join(HERE, "wind"))   # clang++ -O2 -std=c++17 -o wind wind.cpp
GRASS, BUSH = meta("port", 1), meta("port", 579)
DIRS = ["north", "east", "south", "west"]
DX, DY = (0, 1, 0, -1), (-1, 0, 1, 0)
COLS = ["red", "blue", "yellow"]
CAST = {"A_slope": [("camper", 13, 3, "right"), ("picnicker", 4, 2, "down")],
        "A_ridge": [("pokemon_ranger_f", 13, 5, "right"), ("worker_m", 10, 12, "down"), ("running_triathlete_f", 2, 6, "left")]}
M = 4                                                      # trees on each side
bush = kit.lift(BUSH, GRASS)


class Hill:
    def __init__(self, name):
        self.name = name
        f = os.path.join(HERE, "layouts", name + ".txt")
        L = open(f).read().split("\n")
        p = L[0].split()
        self.W, self.H, self.w0 = int(p[1]), int(p[2]), int(p[4])
        self.t = L[1:1 + self.H]
        self.turb = [(x, y, c) for y, r in enumerate(self.t) for x, c in enumerate(r) if c in "NESW"]
        self.rails = []
        for y, r in enumerate(self.t):
            if "-" in r:
                self.rails.append((r.index("-"), y, 1, 0, r.count("-")))
        for x in range(self.W):
            c = "".join(r[x] for r in self.t)
            if "|" in c:
                self.rails.append((x, c.index("|"), 0, 1, c.count("|")))
        out = subprocess.run([WIND, "solve", f], capture_output=True, text=True).stdout.split("\n")
        self.sum = dict(zip(out[0].split()[1::2], map(int, out[0].split()[2::2])))
        self.path = [tuple(map(int, q.split(","))) for q in [l for l in out if l.startswith("path")][0].split()[1:]]
        self.top = 6 if name == "A_ridge" else 4

    def at(self, x, y):
        return self.t[y][x] if 0 <= x < self.W and 0 <= y < self.H else "#"

    def carts(self, s):
        return {(x + a * k, y + b * k) for (x, y, a, b, n), k in zip(self.rails, s[3:])}

    def lee(self, x, y, s):
        u = (s[2] + 2) % 4
        for k in range(1, 4):
            X, Y = x + DX[u] * k, y + DY[u] * k
            if not (0 <= X < self.W and 0 <= Y < self.H) or self.at(X, Y) in "#BNESW" or (X, Y) in self.carts(s):
                return True
        return False

    def spins(self, c, w):
        return "NESW".index(c) == (w + 2) % 4

    def draw(self, s=None, hero=True):
        s = s or self.path[0]
        w, h = self.W + 2 * M, self.H + self.top + 3
        b = Board(w, h, GRASS, "A")
        ox, oy = M, self.top
        # trees round the hill, in the pattern of the town's own border
        def tree(x, y, low=False):
            for j, r in enumerate(((468, 469), (476, 477) if low else (484, 485))):
                for i, v in enumerate(r):
                    if 0 <= y + j < h:
                        b.cell(x + i, y + j, meta("port", v))
        for y in range(4 if self.name == "A_ridge" else -(h % 2), h, 2):
            for x in (0, 2, M + self.W, M + self.W + 2):
                tree(x, y)
        if self.name == "A_ridge":                         # the top of the hill: a lookout over the strait, where Mo waits
            for x in range(w):
                b.cell(x, 0, meta("port", 368)), b.cell(x, 1, meta("port", 368)), b.cell(x, 2, meta("port", 300)) if False else b.cell(x, 2, meta("port", 368))
                b.cell(x, 3, meta("port", 329))
            for k, (fx, col) in enumerate(((3, "red"), (9, "blue"), (14, "yellow"), (20, "red"))):
                b.put(turbine("S", k, None, mast=26, blade=16, spin=True), fx * T + 8 - 32, 2 * T - 66)
            b.put(kit.lift(piece("tower", "binoculars"), piece("tower", "carpet")), (ox + 4) * T, 3 * T)
            b.who(person("mo"), ox + self.W // 2, 4)
        else:
            for x in (M, M + 2, M + 4, M + 9, M + 11, M + 13):
                for y in range(0, oy, 2):
                    tree(x, y, low=y + 2 >= oy)
            for y in range(oy):
                for x in (M + self.W // 2 - 1, M + self.W // 2 + 1):
                    b.put(bush, x * T, y * T)
        for y in range(self.H, self.H + 3):
            for x in range(self.W):
                if x != self.W // 2:
                    b.cell(ox + x, oy + y, BUSH if y == self.H or abs(x - self.W // 2) == 1 else meta("port", ((468, 469), (476, 477))[(y - self.H - 1) % 2][(x - (x > self.W // 2)) % 2]))
        carts = self.carts(s)
        for y in range(self.H):
            for x in range(self.W):
                c, X, Y = self.at(x, y), ox + x, oy + y
                if c in ".-|s1234" and not self.lee(x, y, s):
                    b.cell(X, Y, combed(s[2]))
                if c in "-|":
                    b.put(rail(c == "|"), X * T, Y * T)
                if c == "#":
                    edge = y == 0
                    b.put(bush if edge or (x * 7 + y * 3) % 3 == 0 else boulder(), X * T, Y * T)
                if c == "o" and (x, y) not in {q[1:3] for q in CAST[self.name]} | ({(13, 10), (9, 5)} if self.name == "A_slope" else set()):
                    l, r = self.at(x - 1, y) in "o", self.at(x + 1, y) in "o"
                    im = meta("port", 329 if l and r else 330 if l else 328).copy()
                    if not l and not r:
                        im.paste(meta("port", 330).crop((8, 0, 16, 16)), (8, 0))
                    b.put(kit.lift(im, GRASS), X * T, Y * T)
                if c in "1234":
                    k = int(c) - 1
                    solid = self.at(x - 1, y) in "#o" or self.at(x + 1, y) in "#o"
                    b.put(gate(COLS[k], self.spins(self.turb[k][2], s[2]), "h" if solid or y == 1 else "v"), X * T, Y * T - 6)
        for x, y in sorted(carts, key=lambda q: q[1]):
            b.put(sail_cart(), (ox + x) * T, (oy + y) * T - 14)
        for y in range(self.H):
            for x in range(self.W):
                if self.at(x, y) == "B":
                    b.put(kit.lift(piece("tower", "weather post"), piece("tower", "carpet")), (ox + x) * T, (oy + y - 1) * T)
        for k, (x, y, c) in enumerate(self.turb):
            b.put(turbine(c, s[2] + k, COLS[k], mast=28, blade=15, spin=self.spins(c, s[2])), (ox + x) * T + 8 - 32, (oy + y) * T + 14 - 74, top=True)
        for n, x, y, f in CAST[self.name]:
            b.who(person(n, f), ox + x, oy + y)
        if self.name == "A_slope":
            b.who(pokemon("mareep"), ox + 13, oy + 10)
            b.who(pokemon("mareep"), ox + 9, oy + 5)
        if hero:
            b.who(person("brendan/walking", "up"), ox + s[0], oy + s[1])
        return b

    def segments(self):
        """the route cut where the wind changes: [(state, cells walked and blown over)]"""
        out, cur = [], [self.path[0]]
        for a, q in zip(self.path, self.path[1:]):
            if q[2] != a[2]:
                out.append(cur)
                cur = []
            cur.append(q)
        out.append(cur)
        return [s for i, s in enumerate(out) if len(s) > 1 or i == 0]


def dial(sh, x, y, w):
    """a wind rose: the arrow points where the wind is going"""
    import math
    sh.d.ellipse((x - 24, y - 24, x + 24, y + 24), fill=(48, 52, 68), outline=kit.FG, width=2)
    a = math.radians([-90, 0, 90, 180][w])
    u, v = math.cos(a), math.sin(a)
    sh.d.line((x - u * 15, y - v * 15, x + u * 9, y + v * 9), fill=kit.HEAD, width=6)
    sh.d.polygon([(x + u * 20, y + v * 20), (x + u * 6 - v * 10, y + v * 6 + u * 10), (x + u * 6 + v * 10, y + v * 6 - u * 10)], fill=kit.HEAD)


def main():
    hs = [Hill("A_slope"), Hill("A_ridge")]
    v = [h.draw() for h in hs]
    ims = [b.render() for b in v]
    H = 160 + max(i.height for i in ims) * 3 + 60
    sh = Sheet(28 + sum(i.width * 3 + 40 for i in ims) + 900, H, "A   Into the wind",
               "The Gym's back door opens on the wind farm. One wind blows over the whole hill, and you decide which way.")
    x = 28
    for h, im, n in zip(hs, ims, ("Map 1: the slope", "Map 2: the ridge, and Mo at the lookout")):
        px, py = sh.pic(im, x, 112, 3, n)
        dial(sh, px + 40, py + 40, h.path[0][2])
        r = h.sum
        sh.d.text((x, py + im.height * 3 + 10), "Shortest way: %d turns of the wind, %d steps, blown along %d times. %d positions checked, stuck in none." % (r["presses"], r["steps"], r["gusts"], r["states"]),
                  fill=kit.DIM, font=kit.font(20))
        for _, cx, cy, _f in CAST[h.name]:
            sh.tag(px + (cx + M) * 48 + 44, py + (cy + h.top) * 48 - 14, "T", (48, 48, 60), r=11)
        x += im.width * 3 + 40
    sh.notes(x, 112, 830, [("How it plays", [
        "(Story: Mo runs his big turbines backwards as fans.) In the open you are blown along until you reach shelter or something stops you. Combed grass shows where, and which way.",
        "Everything tall shelters the three cells behind it: boulders, bushes, turbines, weather posts. Plain grass is safe to walk on.",
        "Press A at a weather post and the wind swings a quarter turn clockwise, over the whole map.",
        "A turbine spins only when the wind blows into its face. While it spins, the gate of its colour is open.",
        "Sail carts roll to the downwind end of their rail, and take their shelter with them (the ridge)."]),
        ("Meets the brief", ["Unique puzzle: one control changes where you slide, where you are safe and what is powered, all at once.", "Type and place: the hill of turbines above Senoko, with the strait at the top."]),
        ("If you get it wrong", ["You land somewhere you didn't mean to and walk back round. From every position the way out is still open, so there is nothing to reset."]),
        ("Trainers", ["5, at level 30 to 32, marked T, each beside a place where you come to rest. They see one cell, so they never move into the way.", "Mareep graze on the slope, for show."]),
        ("Built from", ["Grass, trees, bushes, fence and sea from the world map. Weather post and binoculars from the airport tower, boulder from the Strength boulder."]),
        ("New art", ["279 tiles of 512, 5 of the 7 spare palettes, so it fits. Turbine in four directions, combed grass in four directions (3 frames), sail cart and rail, gates in 3 colours."]),
        ("Engine work", ["A small module: pushes you with the game's own forced-slide steps, redraws grass when the wind turns. One byte of memory, plus one per cart."])])
    sh.save("04_option_a_into_the_wind.png")
    # segment by segment
    segs = [(h, s) for h in hs for s in h.segments()]
    cols, k = 5, 2
    cw = hs[0].W * 16 * k + 2 * 16 * k + 28
    rows = []
    for h in hs:
        mine = [q for q in segs if q[0] is h]
        rows += [mine[i:i + cols] for i in range(0, len(mine), cols)]
    rh = [(r[0][0].H + (2 if r[0][0].name == "A_ridge" else 1)) * 16 * k + 56 for r in rows]
    sh = Sheet(56 + cols * cw, 130 + sum(rh), "A   The shortest way, wind by wind", "White: walked. Yellow: blown. The dial shows where the wind is going; the number is how many times A was pressed since the last picture.")
    y, last = 120, None
    for r, hh in zip(rows, rh):
        for i, (h, s) in enumerate(r):
            crop = 2 if h.name == "A_ridge" else 1
            im = h.draw(s[-1]).render().crop(((M - 1) * 16, (h.top - crop) * 16, (M + h.W + 1) * 16, (h.top + h.H) * 16))
            j = h.path.index(s[0])
            turns = (s[0][2] - (last[1][-1][2] if last and last[0] is h else s[0][2])) % 4
            px, py = sh.pic(im, 28 + i * cw, y, k, ("Slope: " if h is hs[0] else "Ridge: ") + "wind %s" % DIRS[s[0][2]] + (", %d press%s" % (turns, "es" if turns > 1 else "") if turns else ""))
            at = lambda q: (px + (q[0] + 1) * 32 + 16, py + (q[1] + crop) * 32 + 18)
            for a, q in zip(s, s[1:]):
                dx, dy = q[0] - a[0], q[1] - a[1]
                w = s[0][2]
                # first one step in the way you pressed, then downwind
                for d in range(4):
                    m = (a[0] + DX[d], a[1] + DY[d])
                    if (q[0] - m[0]) * DY[w] == (q[1] - m[1]) * DX[w] and (q[0] - m[0]) * DX[w] + (q[1] - m[1]) * DY[w] >= 0 and h.at(*m) not in "#oBNESW" and m not in h.carts(q):
                        sh.line([at(a), at(m)], (255, 255, 255), 4)
                        if m != q[:2]:
                            sh.line([at(m), at(q)], (248, 208, 72), 4)
                        break
            sx, sy = at(s[0])
            sh.d.ellipse((sx - 7, sy - 7, sx + 7, sy + 7), fill=(255, 255, 255), outline=(20, 22, 30), width=2)
            dial(sh, px + 30, py + 30, s[0][2])
            last = (h, s)
        y += hh
    sh.save("05_option_a_solution.png")


if __name__ == "__main__":
    main()
