"""The mockup sheets: every picture is rendered from the metatiles in art.py by paint.py, with the solver's own positions.

    sheets.py <design> <title> <subtitle> <name=hall.txt> [name=hall.txt ...]      writes mockups/<design>_*.png"""
import json
import os
import sys

from PIL import Image, ImageDraw, ImageFont

import halls
import paint
from paint import SKY, kit, person

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "mockups")
FONT = "/System/Library/Fonts/Supplemental/Arial Bold.ttf"
F = {n: ImageFont.truetype(FONT, n) for n in (20, 24, 26, 34, 52)}
BG, INK, SOFT = (30, 32, 44), (238, 240, 246), (170, 178, 196)
HCOL = [(120, 130, 150), (240, 200, 64), (96, 160, 216), (232, 240, 248)]
HNAME = ["Floor", "Level 1 (yellow edge)", "Level 2 (blue edge)", "Level 3 (white edge)"]
CAST = ["port_worker", "construction_worker", "scientist_1", "devon_employee", "sailor"]
MACHINE = ("Crane", "Belt", "Platform", "Reset")


def names(w):
    """what each control tile is called: Crane 1, Belt 1 ..."""
    out = []
    for c in w.con:
        out.append(MACHINE[c[3]] + (f" {c[4] + 1}" if c[3] == 0 or sum(q[3] == c[3] for q in w.con) > 1 else ""))
    return out


def people(w, s=None, at=None, leader=False, cast=0):
    out = [(person("brendan/walking", {"S": 0, "N": 1, "W": 2, "E": 2}["N"]), *(at or w.start))]
    face = dict(w.face)
    for i, (x, y, h) in enumerate(w.npc):
        d = face.get(i, 2)
        who = "frea" if leader and i == 0 else CAST[(cast + i) % len(CAST)]
        out.append((person(who, {2: 0, 0: 1, 3: 2, 1: 2}[d], d == 1), x, y, h))
    return out


def marks(w):
    """yellow corners on every plain floor bay a crane can set its load down on"""
    m = {}
    for c in w.cr:
        for x, y, lv, _ in c["p"]:
            if lv == 0:
                for n, dx, dy in (("NW", -1, -1), ("NE", 1, -1), ("SW", -1, 1), ("SE", 1, 1)):
                    if 0 < x + dx < w.w - 1 and 0 < y + dy < w.d - 1 and w.t[y + dy][x + dx] == ".":
                        m[x + dx, y + dy] = n
    w.marks = m


def tag(d, x, y, text, font=F[20], fill=INK, back=(20, 22, 32), anchor="mm"):
    b = d.textbbox((x, y), text, font=font, anchor=anchor)
    d.rectangle((b[0] - 5, b[1] - 4, b[2] + 5, b[3] + 4), fill=back, outline=(90, 98, 120))
    d.text((x, y), text, font=font, fill=fill, anchor=anchor)


def xy(w, x, y, h, k):
    """middle of a cell in a picture scaled k times"""
    c, r = paint.at(w, x, y, h)
    return (c * 16 + 8) * k, (r * 16 + 8) * k


def label(im, w, k, only=None, s=None):
    """names over the control tiles and cranes of a picture already scaled k times"""
    d = ImageDraw.Draw(im)
    floors(d, w, k)
    for (x, y, h, kind, a), n in zip(w.con, names(w)):
        if only is None or n in only:
            px, py = xy(w, x, y, h, k)
            tag(d, px, py - 8 * k - 13, n)
            if kind == 0:
                c = w.cr[a]
                fl = w.floors()
                for f in range(len(fl)):
                    px, py = xy(w, c["x"] + fl[f][0], c["y"], 0, k)
                    tag(d, px, py - 8 * k + 12, n.replace("Crane ", "C"), fill=(250, 214, 110))
            if kind == 2 and s:
                px, py = xy(w, *s["pl"][a][:2], w.pl[a][0], k)
                tag(d, px, py + 8 * k + 8, n.replace("Platform ", "P"), fill=(250, 214, 110))
    return im


def canvas(wd, hg, title, sub=""):
    im = Image.new("RGB", (wd, hg), BG)
    d = ImageDraw.Draw(im)
    d.text((40, 30), title, font=F[52], fill=INK)
    if sub:
        for i, line in enumerate(sub.split("\n")):
            d.text((40, 98 + i * 34), line, font=F[26], fill=SOFT)
    return im


def floors(d, w, k):
    """Floor 1, Floor 2 ... over the floors of a tower"""
    if w.link:
        for f, (a, b) in enumerate(w.floors()):
            x0, x1 = xy(w, a, 0, 0, k)[0], xy(w, b - 1, 0, 0, k)[0] + 16 * k
            tag(d, (x0 + x1) // 2, 14, f"FLOOR {f + 1}", back=(60, 70, 100))


def many(n, one):
    return f"{n} {one}" + ("" if n == 1 else "s")


def whole(design, title, ws, caps, sub):
    ims = []
    for i, w in enumerate(ws):
        im = kit.up(paint.render(w, w.state(), people(w, leader=w.leader, cast=i * 2)).convert("RGB"), 3)
        ims.append(label(im, w, 3, s=w.state()))
    wd, hg = sum(i.width + 40 for i in ims) + 40, max(i.height for i in ims)
    out = canvas(max(wd, 1800), hg + 330, title, sub)
    d, x = ImageDraw.Draw(out), 40
    for im, (cap, line) in zip(ims, caps):
        y = 240 + hg - im.height
        d.text((x, y - 8 if im.height < hg else 196), cap, font=F[34], fill=INK, anchor="ls" if im.height < hg else "la")
        out.paste(im, (x, y))
        d.multiline_text((x, 240 + hg + 12), line, font=F[20], fill=SOFT, spacing=6)
        x += im.width + 40
    out.save(f"{OUT}/{design}_1_whole_gym.png")


def levels(design, title, ws, caps):
    """one picture per height: everything you can stand on at that height is lit, the rest is dark"""
    rows = []
    for w, (cap, _) in zip(ws, caps):
        base = paint.render(w, w.state(), (), True).convert("RGB")
        row = []
        for h in range(4):
            im = Image.blend(base, Image.new("RGB", base.size, (16, 18, 28)), 0.72)
            full = paint.render(w, w.state(), (), False).convert("RGB")
            cells = [(x, y) for x, y, hh in w.sol["cells"] if hh == h]
            for x, y in cells:
                cx, cy = paint.at(w, x, y, h)
                b = (cx * 16, cy * 16, cx * 16 + 16, cy * 16 + 16)
                im.paste(Image.blend(full.crop(b), Image.new("RGB", (16, 16), HCOL[h]), 0.28), b[:2])
            im = kit.up(im, 2)
            d = ImageDraw.Draw(im)
            floors(d, w, 2)
            for (x, y, hh, *_), n in zip(w.con, names(w)):
                if hh == h:
                    tag(d, *xy(w, x, y, h, 2), n)
            if w.start[2] == h:
                tag(d, *xy(w, *w.start, 2), "IN", fill=(140, 230, 150))
            if w.goal[2] == h and not w.partial:
                tag(d, *xy(w, *w.goal, 2), "FREA" if w.leader else "OUT", fill=(250, 150, 140))
            row.append(im)
        for k in range(0, 4, 2 if w.link else 4):
            rows.append((cap, k, row[k:k + (2 if w.link else 4)]))
    wd = max(sum(i.width + 24 for i in r) for _, _, r in rows) + 80
    hg = sum(r[0].height + 100 for _, _, r in rows) + 200
    out = canvas(wd, hg, title + ": the four heights", "Lit = every place you can stand at that height once the machines have moved. Containers show where they start.")
    d, y = ImageDraw.Draw(out), 170
    for cap, k, row in rows:
        x = 40
        for h, im in enumerate(row, k):
            d.text((x, y), (cap + ": " if h == 0 else "") + (HNAME[h] if h else "floor"), font=F[24], fill=HCOL[h] if h else INK)
            out.paste(im, (x, y + 36))
            x += im.width + 24
        y += row[0].height + 100
    out.save(f"{OUT}/{design}_2_heights.png")


def crop(w, s, box, ppl=()):
    x0, y0, x1, y1 = box
    return kit.up(paint.render(w, s, ppl).convert("RGB").crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)), 3)


def move(a, b, c, wide=0):
    """what changes between two crane positions, in words"""
    lift = (b[0] // wide) - (a[0] // wide) if wide else 0
    if wide:
        a, b = (a[0] % wide, *a[1:]), (b[0] % wide, *b[1:])
    hd = lambda p: 0 if p[1] < c["y"] else 2 if p[1] > c["y"] else 1 if p[0] > c["x"] else 3             # noqa: E731
    out, k = [], (hd(b) - hd(a)) % 4
    if k:
        out.append({1: "swing right", 2: "swing half round", 3: "swing left"}[k])
    if (a[3] != b[3]) != (k % 2 == 1):
        out.append("turn the load")
    if lift:
        out.append(("up " if lift > 0 else "down ") + f"{abs(lift)} floor" + ("s" if abs(lift) > 1 else ""))
    elif a[2] != b[2]:
        out.append(("raise " if b[2] > a[2] else "lower ") + str(abs(a[2] - b[2])))
    return " + ".join(out)


def machines(design, title, ws, caps):
    """every machine, every position, side by side"""
    rows = []
    for w, (cap, _) in zip(ws, caps):
        for (cx, cy, ch, kind, a), n in zip(w.con, names(w)):
            s0, cells = w.state(), []
            if kind == 0:
                c = w.cr[a]
                box = (max(0, c["x"] - 6), max(0, c["y"] - 9 + SKY), min(w.floors()[0][1] + 1, c["x"] + 7), min(w.d + SKY, c["y"] + 7 + SKY))
                for j in range(len(c["p"])):
                    s = json.loads(json.dumps(s0))
                    k = (c["at"] + j) % len(c["p"])
                    s["pose"] = [k if i == a else -1 for i in range(len(w.cr))]
                    vw, vs, fl = only(w, a), dict(s, pose=[k]), ""
                    if w.link:
                        f = next(i for i, (p, q) in enumerate(w.floors()) if p < c["p"][k][0] < q)
                        (vw, vs), fl = vw.floor(f, vs), f"\non floor {f + 1}"
                    cells.append((crop(vw, vs, box), ("start" if j == 0 else f"press {j}: " + move(c["p"][k - 1], c["p"][k], c, w.floors()[0][1] if w.link else 0)) + f"\nload's roof at height {c['p'][k][2] + 1}" + fl))
                n += " carries " + ("a long container", "a ladder container", "a reefer (icy roof, freezes coolant)")[c["kind"]]
            elif kind == 1:
                ys = [(x, y) for y in range(w.d) for x in range(w.w) if w.t[y][x] == "ABCD"[a]]
                box = (max(0, min(x for x, _ in ys) - 2), min(y for _, y in ys) - 3 + SKY, min(w.w, max(x for x, _ in ys) + 3), min(w.d + SKY, max(y for _, y in ys) + 3 + SKY))
                for j in range(2):
                    s = dict(json.loads(json.dumps(s0)), belts=j << a)
                    for q, (bx, by, o) in zip(s["loose"], list(s["loose"])):
                        if w.t[by][bx] == "ABCD"[a]:
                            dr = (w.belt[a] + 2 * j) & 3
                            run = [(x, y) for x, y in ys if (x == bx if dr % 2 == 0 else y == by)]
                            end = (max if dr in (1, 2) else min)(run, key=lambda p: p[0] + p[1])
                            q[0], q[1] = end[0] - paint.DX[dr], end[1] - paint.DY[dr]
                    cells.append((crop(*onfloor(only(w, None), dict(s, pose=[]), box)), "start" if j == 0 else "press 1: runs the other way"))
                n += " carries you and the loose container" if s0["loose"] else " carries you"
            else:
                px, py, _ = s0["pl"][a]
                ph = w.pl[a][0]
                seen, todo = {(px, py)}, [(px, py)]
                while todo:
                    x, y = todo.pop()
                    for dx, dy in zip(paint.DX, paint.DY):
                        if (x + dx, y + dy) not in seen and w.t[y + dy][x + dx] == "T":
                            seen.add((x + dx, y + dy)), todo.append((x + dx, y + dy))
                box = (max(0, min(x for x, _ in seen) - 3), max(0, min(y for _, y in seen) - 3 - ph + SKY), min(w.w, max(x for x, _ in seen) + 4), min(w.d + SKY, max(y for _, y in seen) + 4 - ph + SKY))
                for j in range(4 // w.pl[a][1]):
                    s = json.loads(json.dumps(s0))
                    s["pl"][a][2] = (s["pl"][a][2] + j * w.pl[a][1]) & 3
                    cells.append((crop(*onfloor(only(w, None), dict(s, pose=[]), box)), "start" if j == 0 else f"press {j}: arrow {'reversed' if w.pl[a][1] == 2 else 'turned'}"))
                n += " sets off the way its arrow points when you step on"
            rows.append((cap + ": " + n, cells))
    wd = max(sum(i.width + 24 for i, _ in r) for _, r in rows) + 80
    # two columns, so the sheet stays readable
    cols, hs = [[], []], [0, 0]
    for r in rows:
        k = hs.index(min(hs))
        cols[k].append(r)
        hs[k] += max(i.height for i, _ in r[1]) + 150
    out = canvas(wd * 2, max(hs) + 190, title + ": every machine, every position", "One press of A on its control tile moves a machine to its next position, and after the last one it goes back to the first.")
    d = ImageDraw.Draw(out)
    for k, col in enumerate(cols):
        y = 180
        for cap, r in col:
            d.text((40 + k * wd, y), cap, font=F[26], fill=(250, 214, 110))
            x = 40 + k * wd
            for im, t in r:
                out.paste(im, (x, y + 42))
                d.multiline_text((x, y + 48 + im.height), t, font=F[20], fill=SOFT, spacing=4)
                x += im.width + 24
            y += max(i.height for i, _ in r) + 150
    out.save(f"{OUT}/{design}_3_machines.png")


def onfloor(w, s, box):
    """the floor of a tower that the box (in solver columns) is on"""
    if not w.link:
        return w, s, box
    f = next(i for i, (a, b) in enumerate(w.floors()) if a <= (box[0] + box[2]) // 2 <= b)
    a, b = w.floors()[f]
    return (*w.floor(f, s), (max(0, box[0] - a), box[1], min(b - a + 1, box[2] - a), box[3]))


def only(w, a):
    """the hall with one crane's load in it (its mast stays where it is), for the side-by-side pictures"""
    v = object.__new__(paint.World)
    v.__dict__.update(w.__dict__)
    v.cr = [w.cr[a]] if a is not None else []
    v.kinds = [c["kind"] for c in v.cr] + [q[0] for q in w.loose]
    return v


def steps(design, title, i, w, cap):
    """the shortest way through, one picture per stop: the walk before the press, then what the press does"""
    r, nm = w.sol, names(w)
    walks, shots, k = halls.route(r), [], 0
    acts = [s["how"].split("|")[0] for s in r["steps"][1:]] + [r["end"].split("|")[0]]
    while k < len(acts):                                   # presses in a row at one tile share a picture
        n, a = k + 1, acts[k].split(", ")[-1]
        while n < len(acts) and acts[n] == a and a.startswith("press"):
            n += 1
        s = r["steps"][k]
        im = paint.render(w, s, people(w, at=tuple(s["at"]), leader=w.leader, cast=i * 2)).convert("RGB")
        im = kit.up(im, 2)
        d = ImageDraw.Draw(im)
        path = [tuple(s["at"])] + [c for c in walks[k]]
        pts = [xy(w, *c, 2) for c in path]
        for col, wide in (((20, 22, 32), 8), ((250, 110, 90), 4)):
            for p, q in zip(pts, pts[1:]):
                if abs(p[0] - q[0]) + abs(p[1] - q[1]) < 200 or not w.link:
                    d.line((p, q), fill=col, width=wide)
        x, y = pts[-1]
        d.ellipse((x - 8, y - 8, x + 8, y + 8), fill=(250, 110, 90), outline=(20, 22, 32), width=2)
        if a.startswith("press"):
            t = f"{len(shots) + 1}. {nm[int(a.split()[1]) - 1]}, press {'once' if n - k == 1 else 'twice' if n - k == 2 else str(n - k) + ' times'}"
        elif a.startswith("ride"):
            t = f"{len(shots) + 1}. Ride {('platform ' + a.split()[-1]) if len(w.pl) > 1 else 'the platform'}"
        else:
            t = f"{len(shots) + 1}. " + ("Walk up to Frea" if w.leader else "Walk out" if not w.partial else "Up the stairs")
        shots.append((label(im, w, 2, only=[nm[int(a.split()[1]) - 1]] if a.startswith("press") else []), t))
        k = n
    c = 2 if w.link else 6 if len(shots) > 8 else 4
    iw, ih = shots[0][0].size
    rows = (len(shots) + c - 1) // c
    out = canvas(c * (iw + 24) + 56, rows * (ih + 60) + 190, f"{title.split(':')[0]}, {cap.replace(': ', ' (') + (')' if ': ' in cap else '')}: the shortest way through",
                 f"{many(r['presses'], 'press').replace('presss', 'presses')}, {many(r['rides'], 'platform ride')}, {r['walk']} steps. Each picture shows the hall just before that press, and the walk to it.")
    d = ImageDraw.Draw(out)
    for j, (im, t) in enumerate(shots):
        x, y = 40 + j % c * (iw + 24), 180 + j // c * (ih + 60)
        d.text((x, y), t, font=F[24], fill=INK)
        out.paste(im, (x, y + 34))
    out.save(f"{OUT}/{design}_4_solution_{i + 1}.png")


def load(paths):
    ws = []
    for p in paths:
        w = paint.World(p)
        w.leader, w.partial = w.goal[1] == 2, False
        w.sol = halls.solve(p)
        marks(w)
        ws.append(w)
    return ws


def main(design, title, sub, args):
    os.makedirs(OUT, exist_ok=True)
    caps, (nms, paths) = [], zip(*(a.split("=") for a in args))
    ws = load(paths)
    for n, w in zip(nms, ws):
        r = w.sol
        caps.append((n, f"{r['presses']} presses at {r['used']} of {len(w.con)} control tiles, {many(r['rides'], 'platform ride')}, {r['walk']} steps\n{r['states']:,} positions possible, dead ends: {r['stuck']}"))
    whole(design, title, ws, caps, sub)
    levels(design, title, ws, caps)
    machines(design, title, ws, caps)
    for i, w in enumerate(ws):
        steps(design, title, i, w, caps[i][0])


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:])
