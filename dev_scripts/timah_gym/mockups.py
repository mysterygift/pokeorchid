"""Timah City Gym mockups: colour options, the room with its people, and the puzzle step by step.  -> mockups/*.png"""
import os
from PIL import Image, ImageDraw, ImageFont
import garden as g

OUT = os.path.join(g.HERE, "mockups")
PICS = os.path.join(g.ROOT, "graphics", "object_events", "pics", "people")
WHO = {"hana": "orchidist", "t0": "picnicker", "t1": "camper", "t2": "woman_2", "guide": "man_2", "player": "brendan/walking"}
BG, FG, DIM = (34, 38, 48), (240, 240, 240), (176, 184, 200)


def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def person(img, who, x, y, face):
    im = Image.open(os.path.join(PICS, WHO[who] + ".png"))
    f = im.crop(({"down": 0, "up": 1, "left": 2, "right": 2}[face] * 16, 0, {"down": 0, "up": 1, "left": 2, "right": 2}[face] * 16 + 16, 32))
    mask = Image.frombytes("L", f.size, bytes(255 if v else 0 for v in f.tobytes()))
    f = f.convert("RGB")
    if face == "right":
        f, mask = f.transpose(0), mask.transpose(0)
    img.paste(f, (x * 16, y * 16 - 16), mask)


def room(scheme, state=g.START, frame=0, player=(7, 21, "up")):
    im = g.render(scheme, state, frame)
    folk = [("hana", *g.HANA, "down"), ("guide", *g.GUIDE, "down"), ("player", *player)]
    folk += [("t%d" % i, *t) for i, t in enumerate(g.TRAINERS)]
    for f in sorted(folk, key=lambda f: f[2]):
        person(im, *f)
    return im


def sheet(name, title, sub, panels, z):
    """panels: (caption, image)"""
    pad, top = 16, 74
    w, h = panels[0][1].width * z, panels[0][1].height * z
    im = Image.new("RGB", (pad + len(panels) * (w + pad), top + 30 + h + pad), BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 10), title, font=font(26), fill=FG)
    d.text((pad, 44), sub, font=font(16), fill=DIM)
    for i, (cap, p) in enumerate(panels):
        x = pad + i * (w + pad)
        d.text((x, top + 4), cap, font=font(17), fill=FG)
        im.paste(p.resize((w, h), Image.NEAREST), (x, top + 30))
    im.save(os.path.join(OUT, name))


def report():
    """unique tiles (flips merged), palettes, and cells that would need two palettes in one 8x8"""
    seen, pals = set(), set()
    metas = set()
    states = [(a, b, c) for a in "WE" for b in "WE" for c in "WE"]
    for a in "WE":                                            # every step of a turn too
        states += [tuple(s if i == k else "E" for i in range(3)) for s, _ in g.turn(a) for k in range(3)]
    for st in states:
        for fr in range(g.WATER_FRAMES):
            for y in range(g.H):
                for x in range(g.W):
                    c = g.cell(x, y, st, fr)
                    if fr == 0:
                        metas.add(tuple((t, p) for l in c for t, p in l))
                    for l in c:
                        assert len(l) == 4
                        for t, p in l:
                            if p.startswith("bld") or not any(any(r) for r in t):
                                continue
                            pals.add(p)
                            seen.add(min(g.flip(t, a, b) for a in (0, 1) for b in (0, 1)))
    print("tiles", len(seen), "of 512 | palettes", sorted(pals), "of 7 | metatiles", len(metas), "of 512 | clashes 0 by construction")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    report()
    sheet("01_colours.png", "Timah City Gym: Celadon's garden tiles in Orchid's colours",
          "Same Celadon pixels in all three; only the palettes change. Grass, sand, leaves and reds are General's, so they match Timah City.",
          [("Celadon's own colours", room("original")), ("A: garden colours, sandstone walls (picked)", room("A")),
           ("B: garden colours, blue-grey greenhouse walls", room("A"))], 2)
    s0, s1, s2, s3, s4 = ("W", "E", "W"), ("W", "W", "W"), ("W", "W", "E"), ("W", "E", "E"), ("E", "E", "E")
    sheet("02_puzzle.png", "The sprinkler puzzle: four turns from the door to Hana",
          "Press A at a sprinkler to swing it round. Its water blocks one gap in the hedge and leaves the other open.",
          [("Start: only the right gap is open", room("A", s0, 0, (10, 17, "up"))), ("1. Turn the middle one", room("A", s1, 1, (7, 12, "up"))),
           ("2. Turn the top one", room("A", s2, 0, (7, 7, "up"))), ("3. Back down: middle one again", room("A", s3, 1, (7, 12, "up"))),
           ("4. Turn the first one, go up the left", room("A", s4, 0, (7, 17, "up")))], 2)
    box = lambda s, fr, pl, a, b: room("A", s, fr, pl).crop((0, 0, 240, 368)).crop((a * 16, b * 16, a * 16 + 240 - a * 32, b * 16 + 160))
    sheet("03_in_game.png", "At game scale (240x160 screens, 3x)", "Left: the first sprinkler. Middle: the second trainer. Right: Hana.",
          [("Walking in", box(s0, 0, (7, 17, "up"), 0, 12)), ("Second trainer", box(s1, 1, (10, 9, "up"), 0, 5)),
           ("Hana", box(s4, 0, (7, 4, "up"), 0, 0))], 3)
