"""Corral City Gym (Marina, Water): round 1 mockups -> mockups/*.png, with the tile report.

    .venv/bin/python dev_scripts/corral_gym/mockups.py

  A  Lost and found      the owner's idea: each keeper hints at a treasure, you dive for it; the wrong one means a battle
  B  Through the glass   read the dark maze through a glass floor, then swim it from memory
  C  One breath          a breath lasts 24 strokes; find the pools and bubble vents that link up
"""
import os

from PIL import Image, ImageDraw, ImageFont

import art
import plans
from art import HERE, icon, person, put, screen

OUT = os.path.join(HERE, "mockups")
BG, FG, DIM = (34, 38, 48), (240, 240, 240), (176, 184, 200)
WAY, MUST, MAY, GOOD = (255, 255, 255), (248, 88, 72), (248, 200, 72), (120, 232, 128)
LEADER = "beauty"                                                 # her sprite on Orchard Avenue


def font(n):
    for f in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, n)
    return ImageFont.load_default()


def crowd(im, folk):
    im = im.convert("RGBA")
    for spr, x, y, lift in sorted(folk, key=lambda f: f[2]):
        put(im, spr, x, y, lift)
    return im.convert("RGB")


class Marks:
    """lines, numbers and labels drawn over a doubled map"""

    def __init__(self, im, z=2):
        self.z = z
        self.im = im.resize((im.width * z, im.height * z), Image.NEAREST)
        self.d = ImageDraw.Draw(self.im, "RGBA")

    def at(self, x, y):
        return (x * 16 + 8) * self.z, (y * 16 + 8) * self.z

    def way(self, cells, col=WAY):
        pts = [self.at(x, y) for x, y in cells]
        if len(pts) > 1:
            self.d.line(pts, fill=(0, 0, 0, 130), width=7, joint="curve")
            self.d.line(pts, fill=col + (235,), width=3, joint="curve")

    def dot(self, x, y, s, col, dx=0, dy=0, ink=(20, 20, 28)):
        X, Y = self.at(x, y)
        X, Y = X + dx, Y + dy
        self.d.ellipse((X - 11, Y - 11, X + 11, Y + 11), fill=col, outline=ink, width=2)
        self.d.text((X, Y), s, font=font(15), fill=ink, anchor="mm")

    def cell(self, x, y, col):
        z = 16 * self.z
        self.d.rectangle((x * z + 2, y * z + 2, x * z + z - 3, y * z + z - 3), fill=col + (110,))

    def tag(self, x, y, s, col=FG, dx=0, dy=0):
        X, Y = self.at(x, y)
        self.d.text((X + dx, Y + dy), s, font=font(17), fill=col, anchor="mm", stroke_width=3, stroke_fill=(20, 20, 28))


def legs(route):
    """a route split where it dives or surfaces -> [(layer, cells)]"""
    out = []
    for lay, x, y in route:
        if not out or out[-1][0] != lay:
            out.append((lay, []))
        out[-1][1].append((x, y))
    return out


def sheet(name, title, sub, cols, notes):
    """cols: [(caption, image)] or [(caption, [(caption, image) ...])] for a stacked column"""
    pad, top = 18, 84
    parts = []
    for cap, body in cols:
        parts.append([(cap, body)] if isinstance(body, Image.Image) else body)
    wide = [max(i.width for _, i in c) for c in parts]
    high = max(sum(i.height + 30 for _, i in c) for c in parts)
    im = Image.new("RGB", (sum(wide) + pad * (len(parts) + 1), top + high + pad + 23 * len(notes) + 8), BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 12), title, font=font(28), fill=FG)
    d.text((pad, 50), sub, font=font(17), fill=DIM)
    x = pad
    for c, w in zip(parts, wide):
        y = top
        for cap, i in c:
            d.text((x, y + 5), cap, font=font(17), fill=FG)
            im.paste(i, (x, y + 28))
            y += i.height + 30
        x += w + pad
    for k, n in enumerate(notes):
        assert d.textlength(n, font=font(16)) < im.width - 2 * pad, (name, n)
        d.text((pad, top + high + 10 + 23 * k), n, font=font(16), fill=DIM)
    im.save(os.path.join(OUT, name))
    print(name, im.size)


def big(im, z=2):
    return im.resize((im.width * z, im.height * z), Image.NEAREST)


def shot(im, x, y, who, face, lines=None, dark=0, sea=False):
    im = im.copy()
    put(im, person(who, face), x, y, 4 if who == "surfer" else 0)
    out = screen(im, x, y, *((art.SEA, 0x213) if sea or who == "diver" else (art.HALL, 0x208)))
    if dark:                                                      # the engine's own flash circle, centred on the player
        px = out.load()
        for j in range(160):
            for i in range(240):
                if (i - 120) ** 2 + (j - 80) ** 2 > dark * dark:
                    px[i, j] = (0, 0, 0)
    if lines:
        art.box(out, lines)
    return big(out)


# ------------------------------------------------------------------ A
def option_a():
    p = plans.plan_a()
    plans.check_a(p)
    weeds = {(3, 15), (4, 15), (2, 16), (3, 18), (21, 9), (22, 10), (21, 16), (22, 16), (20, 18), (9, 21), (10, 21), (17, 21), (14, 29),
             (15, 29), (16, 29), (8, 24), (9, 24), (3, 33), (12, 36), (19, 38), (20, 39)}
    weeds -= {c for *_, c in p.finds}
    deep = art.sea(p, weeds)
    art.wreck(deep, p)
    top = art.hall(p)
    art.dress(top, p, 10, (4, 19), ((9, 41), (15, 41)), 12, [(12, 7), (12, 20), (12, 31)])
    keep = [("swimmer_m_land", 12, 31), ("swimmer_f_land", 12, 20), ("sailor", 12, 7)]
    guide = (person("gym_guy", "down"), 17, 42, 0)
    folk = [(person(s, "down"), x, y, 0) for s, x, y in keep] + [(person(LEADER, "down"), 12, 2, 0), guide]
    surf = crowd(top, folk)
    down = [(icon(f), x, y, -4) for _, _, f, (x, y) in p.finds] + \
           [(person("swimmer_m" if k != 1 else "swimmer_f", d[2]), d[0], d[1], 0) for k, d in enumerate(p.divers)]
    deep = crowd(deep, down)

    a, b = Marks(surf), Marks(deep)
    n = 0
    for r in p.legs:
        for lay, cells in legs(r):
            (a if lay == 0 else b).way(cells)
    for r in p.legs:
        ls = legs(r)
        for (l0, c0), (l1, c1) in zip(ls, ls[1:]):
            n += l0 == 0
            (a.dot if l0 == 0 else b.dot)(*c0[-1], str(n), (136, 224, 255) if l0 == 0 else GOOD)
    for k, d in enumerate(p.divers):
        for _, x, y in p.sight(d):
            b.cell(x, y, MUST if k == 0 else MAY)
    good = {it for _, it in p.keepers}
    for bas, it, _, (x, y) in p.finds:
        ok = it == p.keepers[bas][1]
        b.tag(x, y, it, GOOD if ok else FG, 0, -30)
    for k, (s, x, y) in enumerate(keep):
        a.tag(x, y, p.keepers[k][0], MAY, 78, 0)
    a.tag(12, 2, "Marina", FG, 60, -8)
    a.tag(17, 42, "Guide", FG, 48, 0)

    def top_with(x, y, who, face, lines, extra=folk):
        return shot(crowd(top, extra), x, y, who, face, lines)
    shots = [("1  The keeper's hint", top_with(12, 32, "brendan/walking", "up", ["Something got under its skin, and it", "fussed over it for years. Bring it to me!"])),
             ("2  On the sea floor, at the Pearl", shot(deep, 20, 33, "diver", "right", ["A Pearl, still in the sand.", "Take it up? You can carry one find."])),
             ("3  A wrong answer", top_with(12, 32, "brendan/walking", "up", ["That's a Nugget. Does it look fussed", "over to you? Right, let's battle!"])),
             ("4  In the wreck: Uncle Raj's find", shot(deep, 13, 15, "diver", "down"))]
    sheet("01_option_a_lost_and_found.png", "A   Lost and found   (your idea)",
          "Three keepers each stand in a gate and hint at something they want. Dive, work out which find they mean, bring it up. Right: they "
          "step aside. Wrong: they battle you, then step aside.",
          [("The pool hall", a.im), ("The sea floor under it", b.im), ("", shots)],
          ["White line: the way through with every answer right. Blue numbers: dive here. Green numbers: come up here. Dark water over lit sand is "
           "the only place you can dive or surface.",
           "Green names are the right answers. Keeper hints:  Wei Jie, \"Something got under its skin, and it fussed over it for years.\"   Nadia, \"The one who "
           "wore it never swims alone. Couples adore them.\"",
           "Uncle Raj, \"It has a mouth, but never says a word. It's had a belly full of sea for six hundred years.\"   Red squares: a diver you must pass. "
           "Yellow squares: divers you can slip round.",
           "In the second basin the left hole leads to the far right and the right hole leads to the far left. In the wreck, a bulkhead splits the cabins, so "
           "which hole you swim in by decides which two you can search."])


# ------------------------------------------------------------------ B
def option_b():
    p = plans.plan_b()
    plans.check_b(p)
    deep = art.sea(p)
    seen = deep.copy()
    for d in p.divers:
        art.shadow(seen, d[0], d[1])
    top = art.hall(p, art.glass(seen))
    art.dress(top, p, 8, (3, 16), ((6, 40), (14, 40)), 10)
    folk = [(person(LEADER, "down"), 10, 2, 0), (person("gym_guy", "down"), 13, 42, 0)]
    surf = crowd(top, folk)
    bare = deep
    deep = crowd(deep, [(person("swimmer_m" if k % 2 else "swimmer_f", d[2]), d[0], d[1], 0) for k, d in enumerate(p.divers)])
    a, b = Marks(surf), Marks(deep)
    for lay, cells in legs(p.full):
        (a if lay == 0 else b).way(cells)
    for k, d in enumerate(p.divers):
        for _, x, y in p.sight(d):
            b.cell(x, y, MAY)
    for k, name in enumerate("S23M"):
        x, y = p.pools[name]
        a.dot(x + 1, y, str(k + 1), (136, 224, 255), 16, 0)
        b.dot(x + 1, y, str(k + 1), (136, 224, 255), 16, 0)
    a.tag(10, 2, "Marina", FG, 60, -8)
    a.tag(13, 42, "Guide", FG, 48, 0)
    way = [c[1:] for c in p.full if c[0] == 1]
    spot = next(c for c in way if c[1] == 36 and c[0] == 14)
    d = next(v for v in p.divers if v[2] in ("left", "right"))
    i, j = plans.FACE[d[2]]
    face = {"down": "up", "up": "down", "left": "right", "right": "left"}[d[2]]
    met = crowd(bare, [(person("swimmer_m", d[2]), d[0] + i * 2, d[1] + j * 2, 0)])     # he has swum up to you
    shots = [("1  Reading the maze from the glass", shot(surf, *spot, "brendan/walking", "down")),
             ("2  The same place, in the dark", shot(deep, *spot, "diver", "up", dark=40)),
             ("3  A wrong turning", shot(met, d[0] + i * 3, d[1] + j * 3, "diver", face, ["Took a wrong turn? They all do.", "I've been waiting down here for ages!"], dark=40)),
             ("4  Up for another look", shot(surf, p.pools["2"][0] + 1, 29, "surfer", "up", ))]
    sheet("02_option_b_through_the_glass.png", "B   Through the glass",
          "The sea floor is pitch dark, but you can see all of it from the glass floor above. Learn the way, dive, and swim it from memory. "
          "Three galleries, each longer than the last.",
          [("The glass galleries", a.im), ("The sea floor under them (lit here so you can read it)", b.im), ("", shots)],
          ["White line: the way through. Pools 1 to 4 are the only places to dive and surface, and each gallery is walled off, so diving is the only way on. "
           "Yellow squares: what the divers see.",
           "Divers wait in wrong turnings. You can spot their shadows through the glass, so someone who reads it well meets none of them, and someone who guesses "
           "meets most of them.",
           "Forgot the way? Swim back to the pool and look again. Nothing resets, and there is always a way back."])


# ------------------------------------------------------------------ B, round 2
TUNNEL = [(255, 255, 255), (136, 232, 255), (255, 224, 96), (160, 240, 144), (255, 168, 200), (200, 200, 208)]


def option_b2(seed=None):
    import plan_b2
    p = plan_b2.plan(seed=seed or plan_b2.SEED)
    plan_b2.check(p)
    deep = art.sea(p)
    seen = deep.copy()
    for d in p.divers:
        art.shadow(seen, d[0], d[1])
    top = art.hall(p, art.glass(seen))
    art.dress(top, p, 14, (6, 25), ((11, 42), (21, 42)), 16)
    prize = plan_b2.PRIZE
    folk = [(person(LEADER, "down"), 16, 2, 0), (person("gym_guy", "down"), 19, 42, 0), (icon("big_pearl"), *prize, -4)]
    surf = crowd(top, folk)
    bare = deep
    deep = crowd(deep, [(person("swimmer_m" if k % 2 else "swimmer_f", d[2]), d[0], d[1], 0) for k, d in enumerate(p.divers)])
    a, b = Marks(surf), Marks(deep)
    for d in p.divers:
        for _, x, y in p.sight(d):
            b.cell(x, y, MAY)
    k = -1
    for lay, cells in legs(p.full):
        k += lay
        if lay:
            b.way(cells, TUNNEL[k])
        elif len(cells) > 1:                                      # walk round the other pools, not over them
            other = {(0, x, y) for q in p.pairs for c in q if c[1] not in (cells[0][1], cells[-1][1]) or c == p.pairs[5][0]
                     for x in range(c[0] - 1, c[0] + 5) for y in (c[1] - 1, c[1])}
            a.way([c[1:] for c in p.route((0, *cells[0]), (0, *cells[-1]), other)])
    for k, pr in enumerate(p.pairs):
        for x, y in pr:
            for m in (a, b):
                m.dot(x + 1, y, "12345P"[k], TUNNEL[k], 16, 0)
    a.tag(16, 2, "Marina", FG, 60, -8)
    a.tag(19, 42, "Guide", FG, 48, 0)
    a.tag(*prize, "Prize", FG, 0, -30)
    for name, s in (("E2", "Room 1"), ("W3", "Room 2"), ("W2", "Room 3"), ("E3", "Room 4"), ("L", "Lobby glass")):
        x0, y0, x1, y1 = plan_b2.ROOMS[name]
        a.tag((x0 + x1) // 2, y0 - 1, s, FG, 0, 0)

    leg = p.legs[3]
    names = {"E2": "Room 1", "W3": "Room 2", "W2": "Room 3", "E3": "Room 4"}
    spot, room = next((c, n) for n in ("E2", "W2") for c in leg for x0, y0, x1, y1 in [plan_b2.ROOMS[n]] if x0 <= c[0] <= x1 and y0 <= c[1] <= y1
                      and p.t(*c) == "g" and plan_b2.open_(p, *c) > 2)
    d = max(p.divers, key=lambda d: d[3])
    i, j = plans.FACE[d[2]]
    face = {"down": "up", "up": "down", "left": "right", "right": "left"}[d[2]]
    met = crowd(bare, [(person("swimmer_m", d[2]), d[0] + i, d[1] + j, 0)])
    x, y = p.pairs[1][1]
    shots = [("1  A fork on tunnel 4, read from " + names[room], shot(surf, *spot, "brendan/walking", "down")),
             ("2  The same fork, in the dark", shot(deep, *spot, "diver", "up", dark=40)),
             ("3  In Room 2: which pool leads on?", shot(surf, x + 4, y - 3, "brendan/walking", "up")),
             ("4  A wrong turning", shot(met, d[0] + i * 2, d[1] + j * 2, "diver", face, ["Took a wrong turn? They all do.", "I've been waiting down here for ages!"], dark=40))]
    sheet("05_option_b_round_2.png", "B   Through the glass, round 2",
          "Closed glass rooms, most with two pools, over six tunnels that never meet. Come up, work out which pool leads on, learn that tunnel, "
          "and dive again.",
          [("The glass rooms", a.im), ("The sea floor under them (lit here so you can read it)", b.im), ("", shots)],
          plan_b2.notes(p))


# ------------------------------------------------------------------ C
def option_c():
    p = plans.plan_c()
    plans.check_c(p)
    deep = art.sea(p)
    vents = art.Layer(deep.width, deep.height)
    for x, y in sorted(p.vents, key=lambda v: v[1]):
        art.vent(vents, x, y)
    deep = deep.convert("RGBA")
    deep.alpha_composite(vents.im)
    deep = deep.convert("RGB")
    top = art.hall(p)
    art.dress(top, p, 8, (3, 16), ((5, 43), (15, 43)), 10)
    looks = ["swimmer_f_land", "swimmer_m_land", "sailor", "swimmer_f_land", "swimmer_m_land"]
    folk = [(person(LEADER, "down"), 10, 2, 0), (person("gym_guy", "down"), 13, 45, 0)]
    rooms = sorted(p.rooms, key=lambda r: -r[2])
    for (x, (cx, cy), _), s in zip(rooms, looks):
        folk.append((person(s, "left"), x + 2, cy, 0))
    surf = crowd(top, folk)
    a, b = Marks(surf), Marks(deep)
    a.way([(10, 46), (10, 43), (8, 43), (8, 42)])
    cells = [c for c, _ in p.way]
    b.way(cells)
    last = 0
    for k, (c, left) in enumerate(p.way):
        if p.s(*c) in "ov" and k:
            mid = cells[(last + k) // 2]
            b.tag(*mid, str(k - last), MAY)
            last = k
    for x, (cx, cy), _ in rooms:
        on = (cx, cy) in p.used
        a.tag(x, cy, "air" if on else "a detour", GOOD if on else MAY, 0, 34)
    a.way([(8, 6), (8, 4), (10, 4), (10, 3)])
    a.tag(10, 2, "Marina", FG, 60, -8)
    a.tag(13, 45, "Guide", FG, 48, 0)
    v = next(c for c in p.used if p.s(*c) == "v")
    k = cells.index(v)
    near = cells[k - 2]
    r0 = next(r for r in rooms if r[1] in p.used)
    k2 = cells.index(r0[1])

    def gauge(im, n):                                             # a small window: breath left, as a row of bubbles
        im = im.resize((240, 160), Image.NEAREST)
        d = ImageDraw.Draw(im)
        d.rounded_rectangle((4, 4, 109, 23), 4, fill=(255, 255, 255), outline=(74, 82, 98))
        bub = Image.open(os.path.join(art.ROOT, "graphics", "weather", "bubble.png")).crop((0, 0, 8, 8))
        mask = Image.frombytes("L", (8, 8), bytes(255 if q else 0 for q in bub.tobytes()))
        for i in range(12):
            if i < (n + 1) // 2:
                d.ellipse((9 + i * 8, 10, 15 + i * 8, 16), fill=(136, 200, 248), outline=(74, 106, 180))
            else:
                d.ellipse((9 + i * 8, 10, 15 + i * 8, 16), outline=(200, 200, 208))
        return big(im)
    far = min((i for i in range(len(p.way))), key=lambda i: p.way[i][1])
    shots = [("1  Breath left, shown as bubbles", gauge(shot(deep, *cells[9], "diver", "up"), p.way[9][1])),
             ("2  A vent: fresh air", gauge(shot(deep, *near, "diver", "right" if v[0] > near[0] else "left" if v[0] < near[0] else "up" if v[1] < near[1] else "down"), p.way[k - 2][1])),
             ("3  Coming up in a side room", shot(surf, *r0[1], "surfer", "down")),
             ("4  Out of breath", shot(deep, *cells[far], "diver", "up", ["You're out of breath!", "Wailmer carried you back to the last pool."]))]
    sheet("03_option_c_one_breath.png", "C   One breath",
          "House rule: one breath per dive. It lasts 24 strokes. Only pools and bubble vents give it back, so the puzzle is which of them link up.",
          [("The hall: closed rooms, each with one pool", a.im), ("The sea floor: one big maze", b.im), ("", shots)],
          ["White line: the shortest way that works. The yellow numbers are strokes between one breath and the next; none may be over 24. "
           "It can't be done without both the pools and the vents.",
           "Run out and you are carried back to the last pool you came up in, so nobody gets stuck. Each side room holds one trainer, who battles you as you "
           "come up.",
           "This needs the most new code: the stroke counter, the bubble gauge, the rescue and the vents."])


def emulator():
    im = Image.open(os.path.join(OUT, "raw_run.png")).convert("RGB")
    caps = ["1  Standing in the test Gym", "2  Surfing indoors", "3  Dived: same spot, sea floor", "4  A trainer sees you and swims up",
            "5  Underwater battle", "6  Back on the sea floor after it", "7  No way up from dark sand", "8  Surfaced indoors, still surfing"]
    tiles = [im.crop((k % 3 * 490, k // 3 * 330, k % 3 * 490 + 480, k // 3 * 330 + 320)) for k in range(8)]
    cols = [(None, [(caps[k], tiles[k]) for k in (c, c + 4)]) for c in range(4)]
    sheet("04_diving_tested.png", "Does diving work in an indoor Gym?   Yes: run in the emulator",
          "A rough test room built in a throwaway copy of the game, with no engine changes. All three options rest on this.", cols,
          ["The art here is a placeholder. The run also turned on the cave-darkness circle underwater, which option B needs: the engine ran it, but this "
           "emulator's screenshots can't draw it."])


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    option_a()
    option_b()
    option_b2()
    option_c()
    emulator()
    assert not plans.FAILS, plans.FAILS
    by = {}
    for t, n, pal in art.USED:
        by.setdefault(t, set()).add((n, pal))
    for name, pair in (("hall", art.HALL), ("sea", art.SEA), ("ship", art.SHIP)):
        for part in ("p", "s"):
            got = by.get(id(getattr(pair, part)), set())
            print("%s %s: %d tiles, palettes %s" % (name, {"p": "primary", "s": "secondary"}[part], len({n for n, _ in got}), sorted({q for _, q in got})))
