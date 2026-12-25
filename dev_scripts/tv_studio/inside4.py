"""10: round 4. The owner on round 3b: "exterior looks good and interiors all good except for the TVs in front of the
presenters in the studios - get rid of those. and do a perspective pass on the studio lights, and add some extra NPCs in
here that say what their role is in the studio and what they do."

  - the news desk on 2F loses its two laptops: five plain counter tops (the laptop counter's own top, laptop layer left off)
  - the studio lights get a perspective pass (art4.light_v2): V1 sheet = the lights as they are, V2 = rebuilt as solids
  - nine more people, each saying what their job is and what they do (lines in README_inside4.md), plus a boom stand for
    the sound engineer (art4.boom_v1 / boom_v2)
  - the second news presenter's Teachy TV host sprite is FRLG-only (inside `#if IS_FRLG`), so it becomes the Beauty;
    her lines are unchanged

Everything else is round 3b as approved. Run: .venv/bin/python inside4.py (writes 10_floors_v1.png, 10_floors_v2.png,
10_lights_v1_v2.png and 10_checks.png and prints the counts).
"""
import os

from kit import *
import inside2 as I
import inside3 as T
import inside3b as R
import art4 as A
import depth

D = T.D
blue, mint = T.blue, T.mint
CORR = R.CORR
L4 = 2               # 1: the lights as they are and the boom at its first pass; 2: both after the perspective pass

# ------------------------------------------------------------------ people: (sprite, x, y, frame, flip), role
NEW = {
    "1F": [(("policeman", 10, 12, 0), "Security guard")],
    "2F": [(("man_3", 10, 7, 2, True), "Sound engineer, at the boom"),
           (("man_4", 15, 8, 1), "Lighting technician"),
           (("woman_3", 26, 7, 1), "Make-up artist"),
           (("cameraman", 25, 11, 1), "Camera operator, camera three")],
    "3F": [(("fat_man", 8, 8, 1), "Autocue operator"),
           (("woman_5", 11, 8, 1), "Graphics operator"),
           (("man_1", 17, 4, 0), "News editor"),
           (("woman_4", 21, 8, 0), "Researcher")],
}
PLAYER = "brendan/walking"
ROLES = {("1F", 7, 6): "receptionist", ("1F", 13, 6): "guest waiting",
         ("2F", 9, 4): "weather presenter", ("2F", 17, 5): "news presenter", ("2F", 19, 5): "second presenter",
         ("2F", 24, 5): "chat show host", ("2F", 26, 5): "chat show guest", ("2F", 9, 11): "camera one",
         ("2F", 18, 11): "camera two", ("2F", 24, 10): "floor manager",
         ("3F", 9, 8): "director", ("3F", 10, 8): "vision mixer", ("3F", 21, 4): "producer", ("3F", 19, 10): "runner"}
for fl, lst in NEW.items():
    for args, role in lst:
        ROLES[fl, args[1], args[2]] = role.split(",")[0].lower() + " (new)" if "camera three" not in role else "camera three (new)"


def light(b, x, y, face):
    if L4 == 2:
        T.stamp(b, A.light_v2(face), x, y, T.PB2, "studio light (round 4)")
        I.shade(b, x, y, A.light_shadow(face))
    else:
        T.stamp(b, A.light_v1(face), x, y, T.PB2, "studio light (round 2)")


def boom(b, x, y):
    if L4 == 2:
        T.stamp(b, A.boom_v2(), x, y, T.PB2, "boom stand (round 4)")
        I.shade(b, x, y, A.boom_shadow())
    else:
        T.stamp(b, A.boom_v1(), x, y, T.PB2, "boom stand (round 4)")


def f1():
    b = R.f1()
    for (args, _) in NEW["1F"]:
        b.who(*args)
    return b


def f2():
    """round 3b's studio (inside3b.f2), the laptops off the news desk, the lights and the boom from art4, more people"""
    W, H = 29, 15
    b = Board(W, H)
    T.floor(b, 0, W, 4, CORR, "blue")
    T.floor(b, 0, 5, 4, CORR, "mint")
    T.floor(b, 0, W, CORR, H, "mint")
    T.back_wall(b, 0, W, "blue")
    T.back_wall(b, 0, 5, "mint")
    T.lift(b, 1, 2)
    # weather bay x6-13, the boom to the presenter's right
    T.green_screen(b, 8)
    T.inside.wall_map(b, 11, 1)
    light(b, 7, 5, 1), light(b, 13, 5, -1), T.cam(b, 9, 9)
    boom(b, 10, 3)
    # news bay x15-21: the same five-wide desk with no laptops on it
    T.video_wall(b, 16, 5)
    T.laptop_desk(b, 16, 5, blue, "---")
    light(b, 15, 5, 1), light(b, 21, 5, -1), T.cam(b, 18, 9)
    # interview bay x23-28
    T.emblem(b, 24, 1, half=True)
    b.put(D, 0x364, 24, 5, under=(D, blue(24, 5)))
    b.put(D, 0x364, 26, 5, under=(D, blue(26, 5)), flip=True)
    b.put(D, 0x356, 25, 5, under=(D, blue(25, 5)))
    light(b, 23, 5, 1), light(b, 27, 5, -1), T.cam(b, 25, 9)
    for x in (5, 14, 22):
        T.partition(b, x, CORR - 1, (lambda x, y: mint(x, y)) if x == 5 else (lambda x, y: blue(x, y)))
    T.stamp(b, T.onair_v2(), 5, CORR - 3, T.P7, "on-air light (round 3)")
    for x in (5, 14, 22):
        T.wall_shadow(b, x, CORR - 1, None)
    for args in (("reporter_f", 9, 4, 0),                                    # weather presenter
                 ("reporter_m", 17, 5, 0), ("beauty", 19, 5, 0),             # news presenters, now at the desk (row 4 in 3b)
                 ("singer", 24, 5, 2, True), ("gentleman", 26, 5, 2),        # chat show host and guest
                 ("cameraman", 9, 11, 1), ("cameraman", 18, 11, 1),          # cameras one and two
                 ("man_2", 24, 10, 1)):                                      # floor manager
        b.who(*args)
    for (args, _) in NEW["2F"]:
        b.who(*args)
    b.who(PLAYER, 2, 4, 0)
    return b


def f3():
    b = R.f3()
    for (args, _) in NEW["3F"]:
        b.who(*args)
    return b


FLOORS = (("1F  reception", f1), ("2F  studio", f2), ("3F  gallery and newsroom", f3), ("lift car", T.car))
OLD = {"1F  reception": 2, "2F  studio": 8, "3F  gallery and newsroom": 4, "lift car": 0}
OBJECTS = {k: v + len(NEW.get(k[:2], [])) for k, v in OLD.items()}


# ------------------------------------------------------------------ walkability: where people stand and where you can go
WARPS = {"1F  reception": [(7, 13), (8, 13), (2, 3)], "2F  studio": [(2, 3)], "3F  gallery and newsroom": [(2, 3)],
         "lift car": []}
START = {"1F  reception": (7, 12), "2F  studio": (2, 4), "3F  gallery and newsroom": (2, 4), "lift car": (2, 5)}
KEEP_CLEAR = {                                   # doorway fronts, the lift's own cell, the walkway
    "1F  reception": [(7, 12), (8, 12), (2, 4), (7, 11), (8, 11)],
    "2F  studio": [(1, 4), (2, 4), (3, 4)] + [(x, y) for x in range(29) for y in (13, 14)],
    "3F  gallery and newsroom": [(1, 4), (2, 4), (3, 4)] + [(x, y) for x in range(24) for y in (13, 14)],
    "lift car": [(2, 5), (2, 6)],
}


def floor_cell(b, x, y):
    """a cell you can walk on: every quarter a single plain floor layer (or the floor darkened by a shadow)"""
    for q in range(4):
        st = b.q.get((x, y, q))
        if not st or len(st) != 1:
            return False
        if st[0].src != "floor shadow" and canon(st[0].t) not in FLOOR_TILES:
            return False
    return True


def _floor_tiles():
    out = set()
    for f in (blue, mint):
        for y in range(4, 16):
            for x in range(2):
                for q in range(4):
                    out.add(canon(D.quad(f(x, y), 0, q).t))
    for m in (0x34C, 0x34D, 0x342, 0x343):
        for q in range(4):
            out.add(canon(D.quad(m, 0, q).t))
    return out


FLOOR_TILES = _floor_tiles()


def walk_check(name, b):
    people = {(x, y): n for y, x, n, _, _ in b.sprites if n != PLAYER}
    free = {(x, y) for x in range(b.w) for y in range(4, b.h) if floor_cell(b, x, y)} | set(WARPS[name])
    free.add(START[name])

    def reach(blocked):
        seen, todo = set(), [START[name]]
        while todo:
            c = todo.pop()
            if c in seen or c not in free or c in blocked:
                continue
            seen.add(c)
            x, y = c
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
        return seen
    open_all = reach(set())
    open_now = reach(set(people))
    cut = open_all - open_now - set(people)
    on_clear = [(c, people[c]) for c in people if c in KEEP_CLEAR[name] or c in WARPS[name]]
    talk = {}
    for (x, y), n in people.items():
        if any(c in open_now for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))):
            talk[x, y] = "next to them"
        elif any((x, y + k) in open_now and all((x, y + j) not in free for j in range(1, k)) for k in (2, 3)):
            talk[x, y] = "across the desk"
        else:
            talk[x, y] = "NOT REACHABLE"
    return dict(free=free, open=open_now, all=open_all, cut=cut, on_clear=on_clear, talk=talk, people=people)


# ------------------------------------------------------------------ sheets
def in_context(art, x, y, shadow=None, who=None, w=6, h=6, extra=None):
    b = Board(w, h)
    T.floor(b, 0, w, 4, h, "blue")
    T.back_wall(b, 0, w, "blue")
    if extra:
        extra(b)
    if art is not None:
        T.stamp(b, art, x, y, T.PB2, "round 4")
        if shadow:
            I.shade(b, x, y, shadow)
    for wh in who or ():
        b.who(*wh)
    T.tidy(b)
    b.settle()
    return b.render()


def lights_sheet():
    rows = []
    for face, lab in ((1, "left of its set"), (-1, "right of its set (mirrored)")):
        who = [("reporter_f", 4 if face > 0 else 1, 4, 0)]
        lx = 2 if face > 0 else 3
        rows.append(("studio light, %s: 1 x 2 cells, primary palette 2" % lab,
                     [in_context(A.light_v1(face), lx, 4, who=who),
                      in_context(A.light_v2(face), lx, 4, A.light_shadow(face), who=who)]))
    bw = [("reporter_f", 1, 4, 0), ("man_3", 1, 7, 2, True)]
    rows.append(("boom stand (new, for the sound engineer): 2 x 5 cells, primary palette 2",
                 [in_context(A.boom_v1(), 2, 3, who=bw, h=9), in_context(A.boom_v2(), 2, 3, A.boom_shadow(), who=bw, h=9)]))

    def cam(b):
        T.cam(b, 2, 4)
    rows.append(("for comparison: the approved camera, same palette. Lamp strip: vanilla Dome, kept",
                 [in_context(None, 0, 0, extra=cam, who=[("cameraman", 2, 6, 1)], h=7),
                  in_context(None, 0, 0, extra=cam, who=[("cameraman", 2, 6, 1)], h=7)]))
    im = depth.sheet("Round 4: studio lights and the boom",
                     "V1 = as now / first pass.  V2 = solids via depth.Stage, turned, tube: matte, no black.",
                     rows, 4, ("V1", "V2"))
    im.save(os.path.join(OUT, "10_lights_v1_v2.png"))
    print("10_lights_v1_v2.png", im.size)


def walk_map(name, b, wc, s=10):
    """a small plan: floor you can reach (pale), blocked (grey), people (red), the player's way in (blue)"""
    im = Image.new("RGB", (b.w * s, b.h * s), (90, 90, 100))
    d = ImageDraw.Draw(im)
    for x in range(b.w):
        for y in range(b.h):
            c = (90, 90, 100)
            if (x, y) in wc["open"] or ((x, y) in wc["people"] and (x, y) in wc["all"]):
                c = (214, 236, 214)
            elif (x, y) in wc["free"]:
                c = (240, 200, 120)
            if (x, y) in WARPS[name]:
                c = (120, 170, 230)
            d.rectangle((x * s, y * s, x * s + s - 2, y * s + s - 2), fill=c)
    for (x, y) in wc["people"]:
        d.ellipse((x * s + 2, y * s + 2, x * s + s - 4, y * s + s - 4), fill=(200, 40, 40))
    return im


def checks_sheet(stats, walks, boards, sec, secpal, sec1):
    W = 2300
    o = Image.new("RGB", (W, 1500), (245, 243, 238))
    d = ImageDraw.Draw(o)
    m = T.mono
    y = 20
    d.text((24, y), "Round 4 checks (V2). 8 x 8 tiles, flips merged. A clash is a quarter needing a third layer or a colour "
                    "outside its palette.", font=m(22), fill=(40, 40, 48))
    y += 44
    d.text((24, y), "%-26s %-8s %-11s %-9s %-8s %-15s %s" % ("map", "size", "tiles V1/V2", "palettes", "clashes",
                                                            "people (+2)", "palettes used"), font=m(17), fill=(40, 40, 48))
    y += 28
    for name, size, t1, t2, npal, clash, names in stats:
        d.text((24, y), "%-26s %-8s %-11s %-9d %-8d %-15s %s" % (name, size, "%d / %d" % (t1, t2), npal, clash,
                                                                "%d + 2 of 16" % OBJECTS[name] if OBJECTS[name] else "-",
                                                                ", ".join(names)), font=m(17), fill=(60, 60, 70))
        y += 26
    y += 12
    own = [p for p in secpal if not p.startswith("Building")]
    d.text((24, y), "Interior's own secondary, all four maps: %d of 512 tiles (V1 sheet: %d; round 3b: 223), so %d left. "
                    "Palettes: %d of 7 (%s), so %d slots left." % (len(sec), sec1, 512 - len(sec), len(own), ", ".join(own),
                                                                   7 - len(own)), font=m(17), fill=(40, 40, 48))
    y += 26
    d.text((24, y), "The lights and the boom are drawn in Building primary palette 2 (the camera's), so they take no slot. "
                    "Building palettes used as they are: " + ", ".join(p for p in secpal if p.startswith("Building")),
           font=m(17), fill=(60, 60, 70))
    y += 40
    d.text((24, y), "Where people stand. Pale: floor you can reach from the way in. Amber: floor nobody can reach. "
                    "Grey: furniture or wall. Blue: warps. Red: people.", font=m(17), fill=(40, 40, 48))
    y += 30
    x = 24
    for (name, _), b in zip(FLOORS[:3], boards[:3]):
        wc = walks[name]
        im = walk_map(name, b, wc)
        d.text((x, y), name, font=m(17), fill=(40, 40, 48))
        o.paste(im, (x, y + 26))
        yy = y + 36 + im.height
        lines = ["on a doorway, the lift or the walkway: %d" % len(wc["on_clear"]),
                 "floor cut off by people: %d cells" % len(wc["cut"])]
        for (px, py), how in sorted(wc["talk"].items(), key=lambda kv: (kv[0][1], kv[0][0])):
            lines.append("(%2d,%2d) %-22s %s" % (px, py, ROLES.get((name[:2], px, py), wc["people"][px, py]), how))
        for t in lines:
            d.text((x, yy), t, font=m(14), fill=(60, 60, 70) if "NOT" not in t else (200, 40, 40))
            yy += 19
        x += max(im.width, 420) + 40
        ymax = max(yy, locals().get("ymax", 0))
    d.text((24, ymax + 14), "'Across the desk': the news presenters sit at the counter, so the counter's front row needs counter "
                            "behaviour (as at a Mart) to talk over it. Everyone else is talked to from the next cell.",
           font=m(15), fill=(60, 60, 70))
    o = o.crop((0, 0, W, min(1500, ymax + 50)))
    o.save(os.path.join(OUT, "10_checks.png"))
    print("10_checks.png", o.size)


if __name__ == "__main__":
    T.FLOORS = FLOORS
    T.OBJECTS = OBJECTS
    T.V = I.V = 2
    res = {}
    for v in (1, 2):
        L4 = v
        boards, cells = [], []
        for name, f in FLOORS:
            b = T.build(f)
            boards.append(b)
            c, pals, clash = T.per_map(b)
            res.setdefault(name, {})[v] = (b, c, pals)
            print("V%d %-26s %2d x %2d  tiles %3d  palettes %d  clashes %d" % (v, name, b.w, b.h, c["tiles"], len(pals),
                                                                           c["clashes"]))
            cells.append(("%s  (%d x %d)" % (name, b.w, b.h), b.render()))
        rows, sec, secpal, by = T.report(boards)
        print("V%d secondary across all maps: %d of 512, palettes %s" % (v, len(sec), secpal))
        if v == 1:
            sec1 = len(sec)
        T.row_sheet("10_floors_v%d.png" % v, "TV studio inside, round 4 (%s)" % (
            "V1: the lights as they are, the boom at its first pass" if v == 1 else
            "V2: the lights and the boom after the perspective pass"),
            cells, 3, "No laptops on the news desk. Nine more people at work (lines in README_inside4.md). "
                      "Everything else as round 3b.")
    stats, walks = [], {}
    for name, _ in FLOORS:
        b2, c2, pals2 = res[name][2]
        c1 = res[name][1][1]
        stats.append((name, "%d x %d" % (b2.w, b2.h), c1["tiles"], c2["tiles"], len(pals2), c2["clashes"],
                      sorted(T.PALN.get(k, "?") for k in pals2)))
        walks[name] = walk_check(name, b2)
        wc = walks[name]
        print(name, "on clear:", wc["on_clear"], "cut:", len(wc["cut"]), {k: v for k, v in wc["talk"].items()
                                                                          if v != "next to them"})
    checks_sheet(stats, walks, boards, sec, secpal, sec1)
    lights_sheet()
