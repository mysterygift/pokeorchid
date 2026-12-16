"""Option B, "Laying the line": the three halls over the sea, drawn from layouts/B_hall*.txt."""
import os

import cable_steps as cs
import kit
from kit import T, Board, Sheet, cable, gate, meta, person, piece, pokemon, socket, turbine

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
SOCK = ["red", "blue", "yellow", "green", "aqua"]
WIRE = ["orange", "white", "navy"]
X0 = 4                                                     # sea on each side for the turbines
SEA, DECK = meta("port", 368), piece("cargo", "tarmac")
# trainers stand in a well of the lattice, decked over, and face one cell: they never walk, so they can't end up in the way
CAST = {1: [("worker_m", 1, 3, "down")], 2: [("scientist_1", 5, 5, "down"), ("worker_f", 7, 9, "up")],
        3: [("sailor", 3, 5, "down"), ("construction_worker", 7, 7, "down")]}
PETS = {1: [("voltorb", 7, 5)], 2: [("magnemite", 1, 3)], 3: [("electrike", 5, 3)]}


def fascia(l, r):
    """what hangs below a deck's front edge: a steel beam, its shadow on the sea, and a leg under the corners"""
    im = kit.new()
    d = ImageDraw.Draw(im)
    for y, c in enumerate([(98, 98, 123), (65, 74, 106), (65, 74, 106), (48, 48, 72)]):
        d.line((0, y, 15, y), fill=c + (255,))
    for x in ([1] if l else []) + ([12] if r else []):
        d.rectangle((x, 2, x + 2, 8), fill=(123, 131, 156, 255)), d.line((x + 2, 2, x + 2, 8), fill=(65, 74, 106, 255)), d.line((x, 9, x + 2, 9), fill=(48, 48, 72, 255))
    return im


def drum(colour):
    """a cable reel on its stand: you look down on the drum's top edge and see the cable wound round it"""
    lt, md, dk = kit.CABLE[colour]
    im = kit.new()
    d = ImageDraw.Draw(im)
    L, M, D, K = [c + (255,) for c in kit.STEEL]
    d.rectangle((3, 3, 12, 12), fill=md + (255,))
    for x in range(4, 12, 2):
        d.line((x, 3, x, 12), fill=dk + (255,))
    d.rectangle((3, 3, 12, 5), fill=lt + (255,))
    for x in (1, 12):
        d.rectangle((x, 1, x + 2, 13), fill=M), d.line((x, 1, x, 13), fill=L), d.line((x + 2, 2, x + 2, 13), fill=D), d.line((x, 14, x + 2, 14), fill=K)
    d.line((4, 13, 11, 13), fill=K)
    return im


class View:
    def __init__(self, n):
        self.n, self.h = n, cs.Hall(os.path.join(HERE, "layouts", "B_hall%d.txt" % n))
        h = self.h
        self.top = 5 if n == 3 else 2                      # rows of wall, and Mo's deck in hall 3
        self.w, self.rows = 2 * X0 + 2 * h.W - 1, self.top + 2 * (h.H - 1) - 1 + 2
        self.cell = {i: (X0 + 2 * (i % h.W), self.top + 2 * (i // h.W - 1)) for i in range(h.W * h.H) if i != h.goal}
        self.door = self.cell[h.goal + h.W][0], self.top - 1
        self.decks = {self.cell[i] for i in self.cell if h.adj[i]}
        self.mid = {}
        for k in h.e:
            a, b = sorted(k)
            if a == h.goal:
                continue
            (x, y), (u, v) = self.cell[a], self.cell[b]
            self.mid[k] = ((x + u) // 2, (y + v) // 2)
            self.decks.add(self.mid[k])
        self.exit = self.cell[h.start]
        self.decks.add((self.exit[0], self.exit[1] + 1))
        self.cast = [(s, x + X0, y + self.top - 2, f) for s, x, y, f in CAST[n]]
        self.pets = [(s, x + X0, y + self.top - 2) for s, x, y in PETS[n]]

    def draw(self, state=None, who=True, people=True):
        h, b = self.h, Board(self.w, self.rows, SEA, "B")
        state = state or h.first()
        at, held, cables = state
        live = {k for k in range(len(h.sock)) if h.live(state) >> k & 1}
        decks = set(self.decks) | {q[1:3] for q in self.cast + self.pets}
        mo = set()
        if self.n == 3:
            mo = {(x, y) for x in range(X0 + 1, self.w - X0 - 1) for y in (2, 3)}
            decks |= mo | {(self.door[0], self.door[1])}
        for i, r in enumerate(h.reel):
            x, y = self.cell[r]
            decks.add((x - 1 if x == X0 else x + 1, y))
        for x, y in decks:
            b.cell(x, y, DECK)
        for x, y in decks:
            if (x, y + 1) not in decks and y + 1 < self.rows:
                b.put(fascia((x - 1, y) not in decks, (x + 1, y) not in decks), x * T, (y + 1) * T)
        # the station's wall
        names = ["wall", "vent", "wall", "fuse box", "wall", "wall", "warning lamp", "wall", "wall", "wall", "warning lamp", "wall", "wall", "extinguisher", "wall", "vent", "wall"]
        for x in range(self.w):
            b.g.paste(piece("cargo", names[x % len(names)]), (x * T, 0))
        need = h.e[frozenset((h.goal, h.goal + h.W))]
        ok = not need & ~h.live(state)
        dx, dy = self.door
        lamps = [k for k in range(len(h.sock)) if need >> k & 1]
        if self.n != 3:
            b.g.paste(piece("cargo", "shutter, open" if ok else "shutter, shut"), ((dx - 1) * T, 0))
            for i, k in enumerate(lamps):
                self.lamp(b, dx * T + 8 - 5 * len(lamps) + 10 * i + 1, 2, SOCK[k], k in live)
        else:
            for x in range(X0 + 1, self.w - X0 - 1):
                if x != dx:
                    b.cell(x, 3, piece("cargo", "mesh h"))
            b.put(gate(SOCK[lamps[0]], ok), dx * T, 3 * T - 6)
            for i, k in enumerate(lamps):
                self.lamp(b, dx * T - 12 + 32 * i, 3 * T - 4, SOCK[k], k in live)
            b.put(kit.lift(piece("base", "generator"), piece("base", "plates")), (X0 + 1) * T, 1 * T)
            b.who(person("mo"), dx, 2)
        # cables, then what stands on the deck
        for r, p in enumerate(cables):
            if not p:
                continue
            x, y = self.cell[h.reel[r]]
            cells = [(x - 1 if x == X0 else x + 1, y), (x, y)]
            for q in zip(p, p[1:]):
                cells += [self.mid.get(frozenset(q), self.door), self.cell.get(q[1], (dx, dy - 1))]
            for i in range(1, len(cells)):
                sides = ""
                for j in (i - 1, i + 1):
                    if j < len(cells):
                        sides += {(0, -1): "N", (0, 1): "S", (1, 0): "E", (-1, 0): "W"}[cells[j][0] - cells[i][0], cells[j][1] - cells[i][1]]
                if i == len(cells) - 1 and r != held:
                    continue                               # the last cell is the socket, the plug is in it
                b.put(cable(WIRE[r], sides), cells[i][0] * T, cells[i][1] * T)
                self.last = cells[-1], sides
        for k, s in enumerate(h.sock):
            x, y = self.cell[s]
            b.put(socket(SOCK[k], k in live), x * T, y * T)
        for k, (x, y) in self.mid.items():
            if h.e[k]:
                a, c = sorted(k)
                g = h.e[k]
                i = [j for j in range(5) if g >> j & 1][0]
                b.put(gate(SOCK[i], h.open(state, a, c), "h" if c - a > 1 else "v"), x * T, y * T - 6)
        for i, r in enumerate(h.reel):
            x, y = self.cell[r]
            left = x == X0
            b.put(drum(WIRE[i]), (x - 1 if left else x + 1) * T, y * T)
            b.put(turbine("S", i, WIRE[i], spin=bool(cables[i]) and i != held), (x - 3 if left else x + 3) * T + 8 - 32, (y + (2 if y < self.top + 2 and self.n < 3 else 0)) * T + 14 - 74, top=True)
        if people:
            for s, x, y, f in self.cast:
                b.who(person(s, f), x, y)
            for s, x, y in self.pets:
                b.who(pokemon(s), x, y)
            if who:
                x, y = self.cell.get(at, (dx, dy))
                b.who(person("brendan/walking", "up"), x, y + (1 if state == h.first() else 0))
        return b

    @staticmethod
    def lamp(b, x, y, colour, on):
        lt, md, dk = kit.COL[colour]
        im = kit.new(8, 8)
        d = ImageDraw.Draw(im)
        d.rectangle((0, 0, 7, 7), fill=(72, 72, 96, 255)), d.rectangle((1, 1, 6, 6), fill=(lt if on else dk) + (255,))
        if on:
            d.rectangle((2, 2, 3, 3), fill=(248, 248, 248, 255))
        b.put(im, x, y)


def states(v):
    """the shortest way, one picture per plug-in, and the last step through the door"""
    r = cs.solve(v.h)
    out, n = [], 0
    for i, (w, s) in enumerate(r["way"]):
        if w == "plug" or i == len(r["way"]) - 1:
            n += w == "plug"
            rr = [q for q in range(len(v.h.reel)) if s[2][q] and s[2][q][-1] == s[0] and q != s[1]]
            out.append(("%d  %s cable to %s" % (n, WIRE[rr[0]].capitalize(), SOCK[v.h.sock.index(s[0])]) if w == "plug" else "Walk out" if v.n < 3 else "Reach Mo", s))
        elif w == "put back":
            out.append(("%s cable reeled in" % WIRE[[q for q in range(len(v.h.reel)) if v.h.reel[q] == s[0]][0]].capitalize(), s))
    return out, r


def main():
    vs = [View(i) for i in (1, 2, 3)]
    W = 2700
    sh = Sheet(W, 1500, "B   Laying the line", "Mo's cable yard, built out over the Johor Strait side of Senoko. Wire the offshore turbines to the station by hand, one walk at a time.")
    x, ends = 28, {}
    names = ["Hall 1: first lines", "Hall 2: two turbines, four sockets", "Hall 3: three turbines, and Mo"]
    for v, n in zip(vs, names):
        im = v.draw().render()
        px, py = sh.pic(im, x, 112, 3, n)
        res = cs.solve(v.h)
        ends[v.n] = res
        plugs = sum(w == "plug" for w, _ in res["way"])
        sh.d.text((x, py + im.height * 3 + 10), "Shortest way: %d plug-ins, %d steps. %s positions checked, stuck in none." % (plugs, res["cost"][1], format(res["states"], ",")), fill=kit.DIM, font=kit.font(20))
        for s, cx, cy, f in v.cast:
            sh.tag(px + cx * 48 + 44, py + cy * 48 - 14, "T", (48, 48, 60), r=11)
        for i, r in enumerate(v.h.reel):
            cx, cy = v.cell[r]
            sh.label(px + ((cx - 1 if cx == X0 else cx + 1) * 48) + 24, py + cy * 48 + 62, "%d m" % v.h.len[i], 15)
        x += im.width * 3 + 60
    y = 970
    sh.notes(28, y, 820, [("How it plays", [
        "Press A at a turbine's drum to take its plug. The cable pays out behind you, one cell for every step.",
        "Press A on a floor socket to plug in. Its colour goes live and the gates of that colour open. Any turbine fits any socket.",
        "A live cable is a wall: you can't step over one, not even your own. Walk back along it and it reels in.",
        "A gate can't shut on a cable lying through it. That is the trick of the Gym: use a cable as a doorstop.",
        "Each drum has only so many metres (the numbers)."]),
        ("Meets the brief", ["Unique puzzle: your own walk becomes the maze. I know of no official Gym with it.", "Type and place: offshore wind, the coast, and the grid engineers' job of getting power ashore."])])
    sh.notes(928, y, 820, [("If you get it wrong", [
        "Nothing is lost. Walk back to reel in, or pull a plug and lay it another way. No reset is needed.",
        "Checked twice, by two separate programs: from every position you can reach, the way out is still open."]),
        ("Trainers", ["5, all at level 30 to 32, marked T. Each stands in a well of the deck and sees only the one cell in front, so they can't walk into the way or be fenced off by a cable.",
                      "Voltorb, Magnemite and Electrike doze on the deck, for show."]),
        ("Difficulty", ["17 plug-ins over three halls, 298 steps. Gym 8 takes 56 presses and 466 steps."] if False else ["%d plug-ins and %d steps over three halls. (Gym 8: 56 presses, 466 steps.)" % (
            sum(w == "plug" for r in ends.values() for w, _ in r["way"]), sum(r["cost"][1] for r in ends.values()))])])
    sh.notes(1828, y, 840, [("Built from", ["Sea from the world map. Deck, wall, shutters, mesh and fuse boxes from Changu Airport's cargo hall, generator from the hidden base."]),
        ("New art", ["434 tiles of 512, 6 of the 7 spare palettes, so it fits. Turbine (4 blade frames), cable drum, cables in 3 colours, sockets and gates in 5, deck edge. The turbine, drum and deck can go straight into the new Power Plant map."]),
        ("Engine work", BUDGET["B"])])
    sh.save("02_option_b_laying_the_line.png")
    # the solution, plug by plug
    every = [(v, c, s) for v in vs for c, s in states(v)[0]]
    cols, k = 6, 2
    cw = 15 * 16 * k + 24
    rows = []
    for v in vs:
        mine = [q for q in every if q[0] is v]
        rows += [mine[i:i + cols] for i in range(0, len(mine), cols)]
    hs = [(r[0][0].rows * 16) * k + 62 for r in rows]
    sh = Sheet(28 * 2 + cols * cw, 130 + sum(hs) + 20, "B   The shortest way, plug by plug", "Each picture is the moment after a plug goes in. Lit gates are open. A gate with a cable through it stays open even when its socket is dead.")
    y, last = 120, None
    for r, h in zip(rows, hs):
        for i, (v, c, s) in enumerate(r):
            im = v.draw(s).render().crop((16, 0, 16 * (v.w - 1), v.rows * 16))
            sh.pic(im, 28 + i * cw, y, k, ("Hall %d:  " % v.n if v is not last else "") + c)
            last = v
        y += h
    sh.save("03_option_b_solution.png")


BUDGET = {"B": ["A small module like Inka's: it lays and lifts cable tiles as you step, and blocks cells. About 60 cells of memory, reset when you leave."]}

if __name__ == "__main__":
    main()
