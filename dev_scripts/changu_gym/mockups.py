"""Round 1 mockups of the Changu City Gym -> mockups/*.png and a gif of option C. Nothing is written outside this folder."""
import os
import textwrap

from PIL import Image, ImageDraw, ImageFont

import kit
import plan_a
import plans

OUT = os.path.join(kit.HERE, "mockups")
BG, FG, DIM = (30, 32, 44), (244, 244, 244), (190, 198, 214)
YOU = "brendan/walking"
Z = 3
C = 16 * Z


def font(n, bold=False):
    return ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial%s.ttf" % (" Bold" if bold else ""), n)


def up(im, z=Z):
    return im.resize((im.width * z, im.height * z), Image.NEAREST)


def tag(d, x, y, text, fill, ink=(255, 255, 255), n=24):
    """a marker centred on cell (x, y)"""
    cx, cy = x * C + C // 2, y * C + C // 2
    w = max(17, d.textlength(text, font=font(n, True)) / 2 + 9)
    d.rounded_rectangle((cx - w, cy - 17, cx + w, cy + 17), 16, fill=fill, outline=(20, 22, 34), width=2)
    d.text((cx, cy), text, font=font(n, True), fill=ink, anchor="mm")


def line(d, pts, colour, off=0, width=7):
    p = [(x * C + C // 2 + off, y * C + C // 2 + off) for x, y in pts]
    if len(p) > 1:
        d.line(p, fill=(20, 22, 34), width=width + 4, joint="curve")
        d.line(p, fill=colour, width=width, joint="curve")


def arrow(d, a, b, colour):
    """an arrowhead at b, coming from a"""
    dx, dy = b[0] - a[0], b[1] - a[1]
    x, y = b[0] * C + C // 2, b[1] * C + C // 2
    d.polygon([(x + dx * 18, y + dy * 18), (x - dx * 6 - dy * 15, y - dy * 6 - dx * 15), (x - dx * 6 + dy * 15, y - dy * 6 + dx * 15)],
              fill=colour, outline=(20, 22, 34))


def tint(im, cells, rgba):
    lay = Image.new("RGBA", im.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(lay)
    for x, y in cells:
        d.rectangle((x * C, y * C, x * C + C - 1, y * C + C - 1), fill=rgba)
    return Image.alpha_composite(im.convert("RGBA"), lay).convert("RGB")


def notes(w, h, blocks, n=25):
    """blocks: (heading, [lines])"""
    im = Image.new("RGB", (w, h), BG)
    d = ImageDraw.Draw(im)
    y = 4
    wide = int(w / (n * .475))
    for head, lines in blocks:
        d.text((10, y), head, font=font(n + 3, True), fill=(248, 216, 120))
        y += n + 13
        for t in lines:
            for i, r in enumerate(textwrap.wrap(t, wide - 3)):
                d.text((10 if i == 0 else 30, y), ("•  " if i == 0 else "") + r, font=font(n), fill=FG)
                y += n + 6
            y += 3
        y += 12
    if y > h:
        print("   notes overflow by", y - h)
    return im


def sheet(name, title, sub, panels, cols=2):
    pad = 24
    w, h = max(p.width for _, p in panels), max(p.height for _, p in panels)
    rows = -(-len(panels) // cols)
    im = Image.new("RGB", (cols * (w + pad) + pad, 118 + rows * (h + 44 + pad)), BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 16), title, font=font(42, True), fill=FG)
    d.text((pad, 72), sub, font=font(25), fill=DIM)
    for i, (cap, p) in enumerate(panels):
        x, y = pad + i % cols * (w + pad), 118 + i // cols * (h + 44 + pad)
        d.text((x, y + 6), cap, font=font(27, True), fill=FG)
        im.paste(p, (x, y + 44))
    im.save(os.path.join(OUT, name))
    print(name, im.size)


# ------------------------------------------------------------------ 1: the look, shared by every option
def look():
    lob, t = plans.lobby(), plans.top()
    a, b = kit.render(lob, lob.people), kit.render(t, t.people)
    wall = kit.Floor(11, 5, [(1, 2, 9, 3)])
    wall.things("hall window 1,0; strip board 2,0; plant | carpet, wall 9,1; filing cabinet | wall 8,1")
    wall.put("lift, shut", 5, 0)
    three = Image.new("RGB", (11 * C * 2 + 24, 2 * (5 * C + 44)), BG)
    d = ImageDraw.Draw(three)
    for i, (cap, how) in enumerate((("The airport tower today", ""), ("Stripe only, Gym roof tan", "stripe"), ("Stripe and warm panels (used on every sheet)", "cream"))):
        x, y = i % 2 * (11 * C + 24), i // 2 * (5 * C + 44)
        kit.SKIN = "cream" if how else None
        three.paste(up(kit.render(wall, how=how or None)), (x, y + 36))
        d.text((x, y + 2), cap, font=font(22, True), fill=FG)
    kit.SKIN = "cream"
    cast = Image.new("RGB", (18 * 16, 5 * 16))
    for x in range(18):
        for y in range(5):
            kit.TOWER.render_meta(cast, 0x200, x * 16, y * 16)
    who = [("gym_leaders/norman", "Larry*"), ("executive", "Executive"), ("recruit", "Recruit"), ("gentleman", "Gentleman"), ("maniac", "IT"),
           ("influencer", "Marketing"), ("construction_worker", "Facilities"), ("teala", "Reception"), ("woman_5", "HR")]
    for i, (s, _) in enumerate(who):
        kit.person(cast, s, i * 2 + .5, 1.9, "down")
    cast = up(cast)
    d = ImageDraw.Draw(cast)
    for i, (_, n) in enumerate(who):
        d.text((i * 2 * C + C, 3.2 * C), n, font=font(17, True), fill=FG, anchor="mm")
    d.text((12, 4 * C), "*Norman's walking sprite, because Larry already uses Norman's battle picture. He is Man 3 today.", font=font(19), fill=FG)
    low = Image.new("RGB", (max(three.width, 10), three.height + 10), BG)
    low.paste(three, (0, 0))
    sheet("01_look_lobby_and_top_floor.png", "Changu City Gym: the office block (the same in every option)",
          "All Orchid and Emerald art: the Changu Airport tower's office set as installed, with the teal stripe swapped for the Gym roof's tan.",
          [("1F  Lobby: Reception, the Gym Guide, the lift and the stairs", up(a)),
           ("5F  Larry, at the window, watching the planes leave for Paldea", up(b)), ("Wall colours", low), ("Who works here (all Emerald or Orchid sprites)", cast)])
    return [lob, t]


# ------------------------------------------------------------------ 2: option A
def option_a():
    fs = plan_a.floors()
    path, states, stuck = plan_a.solve(fs)
    panels, plain = [], []
    swaps = [(i, a, b) for i, (a, b) in enumerate(zip(path, path[1:])) if a[2] != b[2]]
    names = {2: "2F  Arrive here by lift (Visitor Pass)", 3: "3F", 4: "4F  The Director's Pass is by the lift, past the red door"}
    for f, fl in fs.items():
        im = kit.render(fl, fl.people, worn="none")
        plain.append(fl)
        im = up(im)
        d = ImageDraw.Draw(im)
        leg = []
        for a, b in zip(path, path[1:] + [path[-1]]):
            here = a[0] == f
            if here:
                leg.append(a[1])
            if leg and (b[0] != f or b[2] != a[2] or not here):
                col = kit.PASSES[plan_a.COL[a[2]]]
                k = "VBGYRD".index(a[2])
                line(d, leg, col[1] if a[2] not in "VD" else col[0], off=(k - 2) * 5, width=6)
                leg = [b[1]] if b[0] == f and here else []
        for n, (i, a, b) in enumerate(swaps, 1):
            if a[0] == f:
                tag(d, a[1][0], a[1][1], str(n), kit.PASSES[plan_a.COL[b[2]]][2])
        for s, x, y, face, r in fl.trainers:
            tag(d, x, y - 1.45, "T", (40, 40, 60), n=18)
        panels.append((names[f], im))
    txt = notes(panels[0][1].width, panels[0][1].height, [
        ("How it plays", [
            "You may wear one pass. Every pass desk swaps the pass on it for the one round your neck, so taking a new pass means leaving the old one there.",
            "Doors of your colour slide open, every other door shuts. The lift only stops where your pass allows: Visitor, Blue and Yellow 2F; Green 2F, 3F; Red 2F, 4F; Director 5F.",
            "Best route: 5 swaps in this order (line colour = pass worn): 1 Blue, 2 Green, 3 Yellow, 4 Red, 5 Director."]),
        ("If you get it wrong", ["Nothing is lost: any swap can be undone at the same desk, and Reception resets every pass."]),
        ("Checked by script", ["%s positions (place, pass worn, pass on every desk): %d have no way on. Beaten trainers never block a way." % (format(states, ","), stuck)]),
        ("New art", ["The lift's doors in 4 colours, shut and open; the pass on a desk."]),
    ], 23)
    sheet("02_option_a_one_pass_at_a_time.png", "A  One pass at a time", "A logic puzzle over three floors. Locked doors, one lanyard, and desks that only ever swap.",
          panels + [("", txt)])
    return plain


# ------------------------------------------------------------------ 3: option B
def option_b():
    assert len(plans.orders(plans.MEMOS)) == 1
    order = plans.orders(plans.MEMOS)[0]
    spots = {"2F": [("A", 14, 1), ("B", 14, 6)], "3F": [("C", 14, 1), ("D", 20, 6)], "4F": [("E", 14, 1), ("F", 20, 6)]}
    desk = {"Sales": (5, 11), "HR": (19, 8), "Accounts": (7, 9), "IT": (16, 11), "Legal": (6, 8), "Facilities": (15, 9)}
    panels, plain = [], []
    for fl in plans.floors_b():
        im = kit.render(fl, fl.people)
        plain.append(fl)
        im = up(im)
        d = ImageDraw.Draw(im)
        for k, x, y in spots[fl.name]:
            tag(d, x, y - .3, k, (57, 98, 172))
        for dep in fl.depts:
            x, y = desk[dep]
            tag(d, x + 1.3, y - .9, "%d" % (order.index(dep) + 1), (156, 49, 57))
        x, y = fl.people[0][1:3]
        tag(d, x, y - 1.45, "T", (40, 40, 60), n=18)
        panels.append(("%s  %s (left), %s (right)" % (fl.name, *fl.depts), im))
    memos = ["%s: %s" % (k, m[1]) for k, m in zip("ABCDEF", plans.MEMOS)]
    txt = notes(panels[0][1].width, panels[0][1].height, [
        ("How it plays", ["Reception hands you Form N-7, Request to Battle the Leader (Normal). Six departments must sign it in the right order, and nobody tells you the order.",
                          "The memos on the notice boards (blue letters) do. Red numbers are the answer: %s." % ", ".join(order)]),
        ("The memos", memos),
        ("If you get it wrong", ["That department rejects the form, battles you (once each) and shreds it. Pick up a new form on any floor and start again."]),
        ("Checked by script", ["Of 720 orders exactly 1 fits; take any live memo away and it no longer does. New art: none."]),
    ], 20)
    sheet("03_option_b_form_n7.png", "B  Form N-7", "A reading puzzle. Six signatures, one order, and an office that writes memos instead of talking.", panels + [("", txt)])
    return plain


# ------------------------------------------------------------------ 4: option C
def run(fl, r):
    """one unseen run from the moment with the longest wait"""
    T = r["period"]
    t = max(range(T), key=lambda t: r["starts"][t] or 0)
    c, out = fl.start, [(fl.start, t)]
    while c != fl.goal:
        here = r["dist"][c, t % T]
        opts = [((c[0] + dx, c[1] + dy), t + 1) for dx, dy in list(plans.DIRS.values()) + [(0, 0)]]
        c, t = next(o for o in opts if r["dist"].get((o[0], o[1] % T)) == here - 1)
        out.append((c, t))
    return out


RED, SAFE = (222, 74, 74), (90, 189, 106)


def option_c():
    panels, plain, floors = [], [], plans.floors_c()
    info = []
    for fl in floors:
        r = plans.check_c(fl)
        go = run(fl, r)
        info.append(r)
        t0 = go[len(go) // 3][1]
        folk = [(p[0], *plans.patrol_at(fl, p, t0)[0], plans.patrol_at(fl, p, t0)[1]) for p in fl.patrols]
        plain.append(fl)
        im = up(kit.render(fl))
        im = tint(im, r["ever"], (222, 74, 74, 46))
        im = tint(im, fl.chairs, (90, 230, 110, 120))
        im = tint(im, [c for p in fl.patrols for c in plans.sight(fl, *plans.patrol_at(fl, p, t0))], (255, 226, 90, 130))
        small = Image.new("RGBA", (fl.w * 16, fl.h * 16), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        for p in fl.patrols:
            line(d, p[1] + p[1][:1], RED, width=4)
            for k in range(3, len(p[1]), 8):
                arrow(d, p[1][k - 1], p[1][k], RED)
        pts = [c for i, (c, _) in enumerate(go) if i == 0 or c != go[i - 1][0]]
        line(d, pts, (246, 246, 255), off=6, width=5)
        for s, x, y, face in folk + [(YOU, *go[len(go) // 3][0], "right")]:
            p = Image.new("RGB", (16, 32), (1, 2, 3))
            kit.person(p, s, 0, 1, face)
            p = up(p)
            m = Image.frombytes("L", p.size, bytes(0 if p.getpixel((i % p.width, i // p.width)) == (1, 2, 3) else 255 for i in range(p.width * p.height)))
            im.paste(p, (x * C, (y - 1) * C), m)
        panels.append(("%s: %d on patrol" % (fl.name, len(fl.patrols)), im))
    pct = [100 - round(100 * r["naive_ok"] / r["period"]) for r in info]
    txt = notes(panels[0][1].width, panels[0][1].height, [
        ("How it plays", [
            "The lift is out of order (since March), so it is the stairs: cross each floor from the way up you came to the next one.",
            "Management walks the aisles on fixed rounds (red) and sees 5 squares straight ahead (yellow). Desks and cabinets block the view.",
            "Sit on any office chair (green) and you look busy: they walk straight past. White is one clean run."]),
        ("If you get caught", ["\"Have you got a minute?\" The first time, that supervisor battles you. After that it is a meeting: back to the stairs you came up by. Nothing else is lost."]),
        ("Checked by script", [
            "Every floor can be crossed unseen whatever moment you arrive, walking, in %d to %d steps with the waiting." % (min(r["longest"] for r in info), max(r["longest"] for r in info)),
            "Walking straight across without looking gets you caught %d%%, %d%% and %d%% of the time." % tuple(pct)]),
        ("New art", ["None."]),
    ], 23)
    sheet("04_option_c_look_busy.png", "C  Look busy", "A stealth puzzle. Cross the open-plan floors without being called into a meeting.", panels + [("", txt)])
    gif(floors[1], info[1])
    return plain


def gif(fl, r):
    """one clean run of the second floor at the game's walking pace, 4 pictures a step"""
    go, T, frames = run(fl, r), r["period"], []
    base = kit.render(fl).convert("RGB")
    for (c, t), (n, _) in zip(go, go[1:]):
        for k in range(4):
            im = base.copy()
            folk = []
            for p in fl.patrols:
                (a, face), (b, _) = plans.patrol_at(fl, p, t), plans.patrol_at(fl, p, t + 1)
                folk.append((p[0], a[0] + (b[0] - a[0]) * k / 4, a[1] + (b[1] - a[1]) * k / 4, face))
            d = next((q for q, v in plans.DIRS.items() if v == (n[0] - c[0], n[1] - c[1])), "down")
            folk.append((YOU, c[0] + (n[0] - c[0]) * k / 4, c[1] + (n[1] - c[1]) * k / 4, d))
            for f in sorted(folk, key=lambda f: f[2]):
                kit.person(im, *f)
            frames.append(up(im, 2).quantize(128, dither=Image.Dither.NONE))
    frames[0].save(os.path.join(OUT, "05_option_c_in_motion.gif"), save_all=True, append_images=frames[1:] + [frames[-1]] * 8, duration=70, loop=0)
    print("gif", len(frames), "frames")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    shared = look()
    for name, f in (("A", option_a), ("B", option_b), ("C", option_c)):
        print("option", name, "in a set of its own: tiles %d of 1024, palettes %d of 13, clashes %d, metatiles %d" % kit.budget(shared + f()))
