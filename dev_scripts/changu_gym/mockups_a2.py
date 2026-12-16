"""Round 2 of option A -> mockups/06 (the floors and the rules) and 07 (the best route, swap by swap). Run after editing plan_a2.py."""
import os

from PIL import Image, ImageDraw

import kit
import plan_a2 as A
from mockups import BG, C, DIM, FG, OUT, font, line, notes, sheet, tag, up

START = [d[3] for d in A.DESKS]
WORD = {"V": "Visitor", "B": "Blue", "Y": "Yellow", "R": "Red", "G": "Green", "D": "Director"}
WHERE = {k: "%dF" % d[0] for k, d in enumerate(A.DESKS)}


def draw(fl, worn, on, folk=True):
    A.dress(fl, on)
    return up(kit.render(fl, fl.people if folk else (), worn=frozenset(A.live(fl, worn, on))))


def rule():
    """the same corner of 2F twice, full size: the pass on the desk decides the door"""
    fl = A.floors()[2]
    out = Image.new("RGB", (29 * C, 22 * C), BG)
    d = ImageDraw.Draw(out)
    y0 = 0
    for k, (on, cap) in enumerate((("G", "Green lies on 2F's desk: the yellow doors are shut"), ("Y", "You left Yellow there: 2F's yellow doors now stay open, whatever you wear"))):
        o = list(START)
        o[3] = on
        im = draw(fl, "V", o)
        d.text((6, y0 + 4), cap, font=font(28, True), fill=kit.PASSES[A.COL[on]][1])
        out.paste(im.crop((9 * C, C, 28 * C, int(10.2 * C))), (0, y0 + 44))
        y0 += 44 + int(9.2 * C) + 22
    return out


def floors_sheet(fs, path, seen, stuck):
    panels = []
    for f, fl in fs.items():
        im = draw(fl, "V", START)
        d = ImageDraw.Draw(im)
        for s, x, y, face, r in fl.trainers:
            tag(d, x, y - 1.45, "T", (40, 40, 60), n=18)
        for k in fl.desk:
            x, y = fl.desk[k][1]
            c = START[k]
            tag(d, x, y + .1, WORD[c], kit.PASSES[A.COL[c]][2], n=22)
        panels.append(("%s: %d doors" % (A.NAMES[f], len(fl.doors)), im))
    w, h = max(p.width for _, p in panels), max(p.height for _, p in panels)
    swaps = len(A.legs(path)) - 1
    doors = sum(len(f.doors) for f in fs.values())
    txt = notes(w, h, [
        ("How it plays", [
            "You still wear one pass, and a pass desk still swaps its pass for yours. There is now one swap desk on every floor, plus the Director's.",
            "NEW: a pass left on a desk also holds that floor's doors of its colour open. So you carry passes from floor to floor and park them to open the way for later.",
            "The Director's Pass is on 2F, in plain sight over the wall from the stairs you take first. The way to it goes through the whole building and back.",
            "Lift stops: Visitor 2F; Green 2F, 4F; Blue 4F; Yellow 4F, 5F; Red 3F, 5F; Director 6F (Larry). Any pass goes down to 1F. The stairs are free, but each stairwell lands in a different part of the floor."]),
        ("Compared with round 1", [
            "Floors 3 to 4, rooms 18 to 36, pass doors 8 to %d, fewest swaps 5 to %d. Round 1 visited each desk once; now you go back to every floor's desk, and each swap is on a different floor from the last." % (doors, swaps)]),
        ("If you get it wrong", [
            "Any swap can be undone at the same desk, and Reception on 1F resets every pass. A visitors' book by each lift says which pass is on which floor."]),
        ("Checked by script", [
            "%s positions, %d with no way on. Best route: %d swaps, %d steps. Beaten trainers never block a way. Not tried in the game yet." % (format(len(seen), ","), stuck, swaps, len(path) - 1)]),
        ("New art", ["As in round 1: the lift's doors in 4 colours, and the pass on a desk. Larry's office moves up to 6F, and the lobby loses its stairs."]),
    ], 25)
    sheet("06_option_a_round_2_floors.png", "A, round 2  One pass at a time", "Four floors as you first find them. T = trainer. A label on a desk = the pass lying there at the start.",
          panels + [("The new rule, on 2F", rule()), ("", txt)])


def route_sheet(fs, path):
    """one row a leg: every floor it crosses, with the doors as they stand at that moment"""
    rows = []
    for leg in A.legs(path):
        worn, on = leg[0][2], leg[0][3]
        parts, cur = [], []
        for s in leg:
            if cur and s[0] != cur[-1][0]:
                parts.append(cur)
                cur = []
            cur.append(s)
        parts.append(cur)
        rows.append((worn, on, [p for p in parts if p[0][0] not in (1, 6)]))
    z = 2 / 3                                          # drawn at 3x, shown at 2x
    pw, ph = int(30 * C * z), int(22 * C * z)
    gap = 18
    # legs share a line while there is room: the caption goes above each leg
    per, lines, cur, n = 5, [], [], 0
    for i, r in enumerate(rows):
        if n + len(r[2]) > per:
            lines.append(cur)
            cur, n = [], 0
        cur.append((i, r))
        n += len(r[2])
    lines.append(cur)
    W, cap = per * (pw + gap) + 48, 96
    im = Image.new("RGB", (W, 130 + len(lines) * (ph + cap + 26)), BG)
    d = ImageDraw.Draw(im)
    d.text((24, 16), "A, round 2  The best route, swap by swap", font=font(52, True), fill=FG)
    d.text((24, 80), "Line colour = the pass you wear. Doors are drawn as they stand at that moment. The number is the swap that ends the leg.", font=font(30), fill=DIM)
    y = 130
    for ln in lines:
        x = 24
        for i, (worn, on, parts) in ln:
            c = kit.PASSES[A.COL[worn]]
            w = len(parts) * (pw + gap) - gap
            d.rectangle((x, y + 4, x + 14, y + cap - 14), fill=c[1])
            d.text((x + 26, y), "%s  Wearing %s" % ("Start" if i == 0 else "After swap %d" % i, WORD[worn]), font=font(34, True), fill=c[1] if worn != "V" else FG)
            d.text((x + 26, y + 44), "On the desks:  " + "   ".join("%s %s" % (WHERE[j], WORD[on[j]]) for j in (3, 4, 2, 1, 0)), font=font(24), fill=DIM)
            for j, p in enumerate(parts):
                f = p[0][0]
                fl = fs[f]
                pic = draw(fl, worn, on)
                q = ImageDraw.Draw(pic)
                line(q, [s[1] for s in p], c[1] if worn not in "VD" else c[0], width=14)
                a, b = p[0][1], p[-1][1]
                q.ellipse((a[0] * C + 8, a[1] * C + 8, a[0] * C + C - 8, a[1] * C + C - 8), fill=(255, 255, 255), outline=(20, 22, 34), width=3)
                if j == len(parts) - 1 and i + 1 < len(rows):
                    tag(q, b[0], b[1], " %d " % (i + 1), kit.PASSES[A.COL[rows[i + 1][0]]][2], n=34)
                q.rounded_rectangle((8, pic.height - 62, 92, pic.height - 8), 10, fill=(20, 22, 34))
                q.text((50, pic.height - 35), "%dF" % f, font=font(38, True), fill=FG, anchor="mm")
                pic = pic.resize((int(pic.width * z), int(pic.height * z)), Image.LANCZOS)
                im.paste(pic, (x + j * (pw + gap), y + cap))
            x += w + gap
        y += ph + cap + 26
    im.save(os.path.join(OUT, "07_option_a_round_2_route.png"))
    print("07_option_a_round_2_route.png", im.size)


if __name__ == "__main__":
    fs = A.floors()
    path, seen, stuck = A.solve(fs)
    assert not stuck and not A.parked(fs)
    floors_sheet(fs, path, seen, stuck)
    route_sheet(fs, path)
    import plans
    print("in a set of its own: tiles %d of 1024, palettes %d of 13, clashes %d, metatiles %d" % kit.budget([plans.lobby(), plans.top()] + list(fs.values())))
