"""Moongrove City Gym (Tork, Ground): round 1 mockups -> mockups/*.png, with the tile and palette report.

    .venv/bin/python dev_scripts/moongrove_gym/mockups.py
"""
import os

from PIL import Image, ImageDraw, ImageFont

import art
import maze
from art import GEN, GRASS, HERE, TIM, Art

OUT = os.path.join(HERE, "mockups")
BG, FG, DIM = (34, 38, 48), (240, 240, 240), (176, 184, 200)
MUST, MAY, WAY = (248, 88, 72), (248, 200, 72), (255, 255, 255)
CREW = ["people/fisherman.png", "people/hiker.png", "people/pokemon_ranger_f.png", "people/camper.png", "people/pokemon_ranger_m.png"]
WATER = 0x170
PAC = art.tsio.Pair("primary/general", "secondary/pacifidlog")
CURRENT = {"^": 0x25C, "v": 0x26C, "<": 0x263, ">": 0x265}        # Pacifidlog's sea-route currents, as they are
FACE = {"s": 0, "n": 1, "w": 2, "e": 2}


def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


# ------------------------------------------------------------------ the room
# Timah Gym's grass and sand, so its statue and mat come away clean
TIMSAND = {c for r in art.lift(TIM, [(0x215, 0x20E, 0x210, 0x235, 0x212, 0x220)]).px[:3] for c in r if c} | GRASS | {art.P5[12], art.P5[13], art.P3[12], art.P3[13]}


def wall():
    """Tosa Reserve's timber wall (0x360-0x36C), run the whole width"""
    a = Art(26 * 16, 32)
    for x in range(26):
        k = 1 + x % 3
        a.paste(art.lift(GEN, [(0x360 + k,), (0x368 + k,)], GRASS, 1), x * 16, 0)
    return a


def deck(w, h, rail=(), front=True):
    """the approved stilt lookout's boards (0x3D8-0x3E1). rail: columns of the front row that have the railing"""
    a = Art(w * 16, h * 16)
    for y in range(h):
        for x in range(w):
            k = 0 if x == 0 else 2 if x == w - 1 else 1
            n = 0x3D8 + k if y == 0 else 0x3DB + k
            if y == h - 1 and x in rail:
                n = 0x3DE + k
            a.paste(art.lift(GEN, [(n,)], (), 1), x * 16, y * 16)
    return a


def lily(m):
    """blocks to dress: pads in the blind arms, reeds against the deck. Walkable pads would hide the route, so few"""
    out = []
    for j, r in enumerate(m.b):
        for i, c in enumerate(r):
            if c == "." and sum(m.b[j + y][i + x] in ".Bd<>^v" for x, y in maze.STEP.values()) == 1:
                out.append((i * 2 + (i + j) % 2, maze.TOP_OF[j] + (i % 2 if maze.HEIGHT[j] == 2 else 1)))
    return [p for p in out if p not in m.spots and not any(p in t["seen"] for t in m.trainers)]


def scenery(m):
    """everything that becomes tiles, over the sea"""
    a = Art(m.w * 16, m.h * 16)
    a.paste(wall(), 0, 0)
    for j, r in enumerate(m.b):                                     # trees, far rows first
        if "#" not in r:
            continue
        i, y = 0, (maze.TOP_OF[j] + maze.HEIGHT[j] - 3) * 16
        if j == 1:                                                  # beside Tork's deck the two rows of blocks share one line of trees
            continue
        while i < 13:
            n = 0
            while i + n < 13 and r[i + n] == "#":
                n += 1
            x = i * 32
            for t in art.run(n * 2) if n else ():
                a.paste(t, x, y)
                x += t.w
            i += n or 1
    for x, y in lily(m):
        a.paste(art.lift(GEN, [(0x330 + (x + y) % 2,)], (), 1), x * 16, y * 16)
    # Tork's deck: cells 6-19, rows 2-4, stilts in row 5, steps in the middle
    a.paste(deck(14, 3, rail=[x for x in range(14) if x not in (6, 7)]), 96, 32)
    for x in range(14):
        k = 0x3E6 if x in (6, 7) else 0x3E2 if x == 0 else 0x3E3 if x == 13 else 0x3E4 if x in (4, 9) else 0x3E5
        for yy in range(16):                                        # the shade under the boards
            for xx in range(16):
                a.put(96 + x * 16 + xx, 80 + yy, art.P4[9] if yy < 10 else art.P4[8])
        a.paste(art.lift(GEN, [(k,)], GRASS, 1), 96 + x * 16, 80)
    # the boathouse floor
    a.paste(deck(26, 4), 0, (m.h - 4) * 16)
    a.paste(art.lift(TIM, [(0x253, 0x254, 0x255)], TIMSAND), 12 * 16 - 8, (m.h - 1) * 16)
    for x in (9, 16):
        a.paste(art.lift(TIM, [(0x24D,), (0x24E,)], TIMSAND), x * 16, (m.h - 4) * 16)
    return a


def person(path, face):
    a = art.sprite(path, FACE[face])
    return art.flip(a) if face == "e" else a


def folk(m, player):
    """(foot row, art, x, y) of everybody, for drawing in order. player = (x, y, face) on the water, or None = at the mooring"""
    out = [(4, person("people/fisherman.png", "s"), 12 * 16 + 8, 2 * 16 - 8)]
    for i, t in enumerate(m.trainers):
        out.append((t["y"], art.rower(t["face"], i % 2, CREW[i]), t["x"] * 16 - 8, t["y"] * 16 - 16))
    if player:
        x, y, f = player
        out.append((y, art.rower(f, 0), x * 16 - 8, y * 16 - 16))
    else:
        x, y = m.start
        back, front = art.boat("n")
        for b in (back, front):
            out.append((y, b, x * 16 - 8, y * 16 - 8))
        out.append((y + 1, person("people/brendan/walking.png", "n"), x * 16, (y + 1) * 16 - 16))
    out.append((m.h - 2, person("people/gym_guy.png", "s"), 15 * 16, (m.h - 2) * 16 - 16))
    return sorted(out, key=lambda o: o[0])


def room(m, player=None, people=True):
    im = Image.new("RGB", (m.w * 16, m.h * 16))
    for y in range(m.h):
        for x in range(m.w):
            c = m.at(x, y)
            (PAC if c in CURRENT else GEN).render_meta(im, CURRENT.get(c, WATER), x * 16, y * 16)
    s = scenery(m).image()
    im.paste(s, (0, 0), s)
    if people:
        for _, a, x, y in folk(m, player):
            p = a.image()
            im.paste(p, (x, y), p)
    return im


def plan(m, z):
    """the same room, dimmed, with the way through, the trainers and what each one sees"""
    im = room(m, people=True).resize((m.w * 16 * z, m.h * 16 * z), Image.NEAREST)
    im = Image.blend(im, Image.new("RGB", im.size, BG), .35)
    d, c = ImageDraw.Draw(im, "RGBA"), 16 * z
    for t in m.trainers:
        col = MUST if t["must"] else MAY
        for x, y in t["seen"]:
            d.rectangle((x * c + 2, y * c + 2, x * c + c - 3, y * c + c - 3), fill=col + (130,))
    pts = [(x * c + c // 2, y * c + c // 2) for x, y in m.route()]
    d.line(pts + [(pts[-1][0], 4 * c)], fill=WAY, width=3 * z // 2, joint="curve")
    for i, t in enumerate(m.trainers):
        x, y, col = t["x"] * c + c // 2, t["y"] * c + c // 2, MUST if t["must"] else MAY
        d.ellipse((x - 9 * z, y - 9 * z, x + 9 * z, y + 9 * z), fill=col, outline=BG, width=z)
        d.text((x, y), str(i + 1), font=font(13 * z), fill=BG, anchor="mm")
    d.text((13 * c, 3 * c), "TORK", font=font(13 * z), fill=FG, anchor="mm", stroke_width=z, stroke_fill=BG)
    return im


def sheet(m, name, z=2):
    lines, bad = m.check()
    assert not bad, bad
    a, b = room(m).resize((m.w * 16 * z, m.h * 16 * z), Image.NEAREST), plan(m, z)
    im = Image.new("RGB", (a.width * 2 + 48, a.height + 150), BG)
    d = ImageDraw.Draw(im)
    d.text((16, 12), m.name, font=font(30), fill=FG)
    d.text((16, 50), m.sub, font=font(19), fill=DIM)
    d.text((16, 78), "%d squares to Tork by the shortest way.  %d trainers." % (len(m.route()) - 1, len(m.trainers)), font=font(19), fill=DIM)
    x = 32 + a.width
    for col, text in ((MUST, "must be fought"), (MAY, "can be avoided"), (WAY, "the way through")):
        d.rectangle((x, 82, x + 16, 98), fill=col)
        d.text((x + 24, 79), text, font=font(19), fill=DIM)
        x += 200
    d.text((16, 110), "As the player sees it", font=font(19), fill=FG)
    d.text((32 + a.width, 110), "Map of the maze: shaded squares are what each trainer sees", font=font(19), fill=FG)
    im.paste(a, (16, 138)), im.paste(b, (32 + a.width, 138))
    im.save(os.path.join(OUT, name))


def screens(name):
    """240x160 game screens"""
    m, z = maze.A, 3
    shots = [("1  Walk up to the boat and press A", None, (12, 33)), ("2  Row between the mangroves", (4, 20, "w"), (4, 20)),
             ("3  A trainer rows over to you", (22, 17, "n"), (20, 17)), ("4  Step off at Tork's deck", (12, 6, "n"), (12, 6))]
    im = Image.new("RGB", (2 * (240 * z + 16) + 16, 2 * (160 * z + 44) + 70), BG)
    d = ImageDraw.Draw(im)
    d.text((16, 14), "On the game's own screen (layout A)", font=font(28), fill=FG)
    for i, (cap, pl, (cx, cy)) in enumerate(shots):
        if pl:
            assert m.wet(*pl[:2]), pl
        far = m.trainers[2]["y"]
        if i == 2:                                                  # trainer 3 has rowed up to the player
            m.trainers[2]["y"] = pl[1] - 1
        r = room(m, pl)
        m.trainers[2]["y"] = far
        x0 = max(0, min(r.width - 240, cx * 16 + 8 - 120))
        y0 = max(0, min(r.height - 160, cy * 16 + 8 - 88))
        x, y = 16 + i % 2 * (240 * z + 16), 60 + i // 2 * (160 * z + 44)
        d.text((x, y), cap, font=font(19), fill=FG)
        im.paste(r.crop((x0, y0, x0 + 240, y0 + 160)).resize((240 * z, 160 * z), Image.NEAREST), (x, y + 28))
    im.save(os.path.join(OUT, name))


def pieces(name):
    """the supplied trees beside the ones in the room, and the rowboat"""
    z = 5
    im = Image.new("RGB", (1080, 1010), BG)
    d = ImageDraw.Draw(im)
    d.text((16, 12), "The pieces", font=font(28), fill=FG)

    def on(cols, rows, arts, bg=WATER):
        s = Image.new("RGB", (cols * 16, rows * 16))
        for y in range(rows):
            for x in range(cols):
                GEN.render_meta(s, bg, x * 16, y * 16)
        for a, x, y in arts:
            p = a if isinstance(a, Image.Image) else a.image()
            s.paste(p, (x, y), p)
        return s.resize((s.width * z, s.height * z), Image.NEAREST)
    src = Image.open(os.path.join(HERE, "willow_source.png")).convert("RGB")
    own = Image.new("RGB", (80, 48))
    own.paste(src.crop((0, 0, 80, 32)), (0, 0)), own.paste(src.crop((0, 64, 80, 80)), (0, 32))
    d.text((16, 56), "Your trees, as pasted", font=font(19), fill=FG)
    im.paste(own.resize((80 * z, 48 * z), Image.NEAREST), (16, 84))
    d.text((440, 56), "In the game: same pixels, pool colours matched to the game's sea", font=font(19), fill=FG)
    im.paste(on(7, 3, [(art.WIDE, 0, 0), (art.SLIM, 48, 0), (art.SLIM, 80, 0)]), (440, 84))
    d.text((16, 350), "The rowboat (new): plain wood, with the player's own sitting sprite unchanged", font=font(19), fill=FG)
    d.text((16, 560), "Second look: a red stripe at the waterline", font=font(19), fill=FG)
    d.text((16, 770), "Trainers row the same boat, in their own vanilla sprites", font=font(19), fill=FG)
    for y, k, who in ((378, art.HULL, None), (588, art.PAINT, None)):
        im.paste(on(11, 2 + 0, [(art.rower(f, b, who, k), 6 + i * 42, -6) for i, (f, b) in enumerate((("s", 0), ("n", 0), ("w", 0), ("e", 1)))]), (16, y))
    im.paste(on(13, 2, [(art.rower(f, 0, w), 4 + i * 41, -6) for i, (f, w) in enumerate(zip("swnes", CREW))]), (16, 798))
    im.save(os.path.join(OUT, name))


def report():
    """unique 8x8 tiles with flips merged, colours, and clashes, for the whole of each room"""
    for m in maze.ALL:
        a, seen, clash, cols_all = scenery(m), set(), 0, set()
        for y in range(0, a.h, 8):
            for x in range(0, a.w, 8):
                t = tuple(tuple(a.px[y + j][x:x + 8]) for j in range(8))
                cols = {c for r in t for c in r if c}
                if not cols:
                    continue
                clash += len(cols) > 15
                cols_all |= cols
                fl = [t, t[::-1], tuple(r[::-1] for r in t), tuple(r[::-1] for r in t[::-1])]
                seen.add(min(fl, key=str))
        print(m.key, "tiles", len(seen), "of 512 | colours", len(cols_all), "| tiles over 15 colours", clash)
    tree = {c for a in (art.WIDE, art.SLIM) for r in a.px for c in r if c}
    print("mangrove palette", len(tree), "of 15 colours")
    for k, n in ((art.HULL, "plain"), (art.PAINT, "red stripe")):
        c = {c for f in "snw" for b in (0, 1) for a in art.boat(f, b, k) for r in a.px for c in r if c}
        print("boat", n, len(c), "of 15 colours")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    for m in maze.ALL:
        m.check()
    report()
    sheet(maze.A, "01_option_a_creek.png")
    sheet(maze.B, "02_option_b_lagoon.png")
    sheet(maze.C, "03_option_c_streams.png")
    screens("04_on_screen.png")
    pieces("05_pieces.png")
