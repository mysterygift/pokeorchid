"""Turns a yard (the solver's world file) and the machines' positions into map cells, then into pictures.

A thing at height h is drawn h rows further up (map row = y - h), and whatever is nearest the camera hides the rest, the same
rule as yard.h. cells() returns {(map x, map y): metatile label}; render() draws them and adds the people and the crane."""
import os

from PIL import Image

import art
import kit
from kit import ROOT

HERE = os.path.dirname(os.path.abspath(__file__))
LV, SKY = 5, 5                                            # block levels; map rows of wall above the yard
DX, DY = (0, 1, 0, -1), (-1, 0, 1, 0)
PK, DATA, ATTRS, DS = art.pack()
ID = {m.label: i for i, m in enumerate(DS)}
PEOPLE, PALS = "graphics/object_events/pics/people/", "graphics/object_events/palettes/"


class World:
    def __init__(self, path):
        toks = open(path).read().split()
        self.lad, self.cr, self.loose, self.pl, self.con, self.npc, self.face, self.link, self.term, self.sight, self.belt = [], [], [], [], [], [], [], [], [], [], [0] * 4
        i = 0
        while i < len(toks):
            k = toks[i]
            if k == "cr":                                             # mast, container, positions [(x, y, level, 1 = north-south)], first
                x, y, kind, n = map(int, toks[i + 1:i + 5])
                q = list(map(int, toks[i + 5:i + 6 + 4 * n]))
                self.cr.append(dict(x=x, y=y, kind=kind, p=[tuple(q[4 * j:4 * j + 4]) for j in range(n)], at=q[-1]))
                i += 6 + 4 * n
                continue
            n = {"size": 2, "lad": 3, "loose": 4, "pl": 5, "con": 5, "npc": 3, "face": 2, "link": 6, "belt": 2, "start": 3, "goal": 3, "term": 2, "sight": 2}[k]
            v = list(map(int, toks[i + 1:i + 1 + n]))
            i += 1 + n
            if k == "size":
                self.w, self.d = v
                self.t = toks[i:i + self.d]
                i += self.d
            elif k == "belt":
                self.belt[v[0]] = v[1]
            elif k in ("start", "goal"):
                setattr(self, k, tuple(v))
            else:
                getattr(self, k).append(tuple(v))
        self.kinds = [c["kind"] for c in self.cr] + [q[0] for q in self.loose]

    def state(self):
        return dict(belts=0, pose=[c["at"] for c in self.cr], loose=[list(q[1:]) for q in self.loose], pl=[list(p[2:]) for p in self.pl])

    def floors(self):
        """a tower's floors stand side by side in the solver's grid, sharing their side walls"""
        cols = [x for x in range(self.w) if all(r[x] == "#" for r in self.t[:-1])]
        return list(zip(cols, cols[1:]))

    def floor(self, f, s):
        """(World, state) of one floor, with only the machines and loads that are on it"""
        a, b = self.floors()[f]
        v = object.__new__(World)
        v.__dict__.update(self.__dict__)
        v.w, v.t = b - a + 1, ["#" + r[a + 1:b] + "#" if y < self.d - 1 else "=" * (b - a + 1) for y, r in enumerate(self.t)]
        inn = lambda x: a < x < b                                     # noqa: E731
        mv = lambda q: (q[0] - a, *q[1:])                             # noqa: E731
        v.lad, v.con = [mv(q) for q in self.lad if inn(q[0])], [mv(q) for q in self.con if inn(q[0])]
        v.npc, v.link = [mv(q) for q in self.npc if inn(q[0])], [mv(q) for q in self.link if inn(q[0])]
        on = [i for i, k in enumerate(s["pose"]) if inn(self.cr[i]["p"][k][0])]
        v.cr = [dict(self.cr[i], p=[mv(self.cr[i]["p"][s["pose"][i]])], at=0) for i in on]
        lo = [i for i, q in enumerate(s["loose"]) if inn(q[0])]
        v.kinds = [self.cr[i]["kind"] for i in on] + [self.loose[i][0] for i in lo]
        pl = [i for i, q in enumerate(s["pl"]) if inn(q[0])]
        v.pl, v.loose = [self.pl[i] for i in pl], [self.loose[i] for i in lo]
        v.marks = {(x - a, y): m for (x, y), m in getattr(self, "marks", {}).items() if inn(x)}
        v.start = mv(self.start) if inn(self.start[0]) else (-9, -9, 0)
        v.goal = mv(self.goal) if inn(self.goal[0]) else (-9, -9, 0)
        return v, dict(belts=s["belts"], pose=[0] * len(on), loose=[list(mv(s["loose"][i])) for i in lo], pl=[list(mv(s["pl"][i])) for i in pl])

    def boxes(self, s):
        """[(x, y, level, 1 = north-south)] of every container, cranes' first"""
        return [c["p"][k] for c, k in zip(self.cr, s["pose"])] + [(x, y, 0, o) for x, y, o in s["loose"]]


def base(c):
    return {"1": 1, "2": 2, "3": 3, "M": 3, "#": LV, "=": LV}.get(c, 0)


def blocks(w, s):
    """{(x, y, level): what}: 'deck', 'wall', 'mast' or ('box', i, part -1..1)"""
    v = {}
    for y in range(w.d):
        for x in range(w.w):
            c = w.t[y][x]
            for lv in range(base(c)):
                v[x, y, lv] = "mast" if c == "M" else "wall" if c in "#=" else "deck"
    for i, (x, y, lv, o) in enumerate(w.boxes(s)):
        for k in (-1, 0, 1):
            v[x + (0 if o else k), y + (k if o else 0), lv] = ("box", i, k)
    return v


def frozen(w, s):
    out = set()
    for i, (x, y, lv, o) in enumerate(w.boxes(s)):
        if w.kinds[i] == 2 and lv == 0:
            for k in (-1, 0, 1):
                for dx, dy in ((0, 0), (0, 1), (1, 0), (0, -1), (-1, 0)):
                    out.add(w.t[y + (k if o else 0) + dy][x + (0 if o else k) + dx])
    return out & set("vw")


WALLS = ["Wall", "Wall_Pipes", "Wall_Pipes", "Wall_Frost", "Vent_L", "Vent_R", "Wall", "Wall_Gauge", "Wall_Pipes", "Wall", "Wall_Frost"]


def cells(w, s):
    v, ice, g = blocks(w, s), frozen(w, s), {}
    T = lambda x, y: w.t[y][x] if 0 <= x < w.w and 0 <= y < w.d else "#"       # noqa: E731

    def top_same(x, y, h):
        return v.get((x, y, h - 1)) == "deck" and base(T(x, y)) == h

    def floor(x, y):
        c = T(x, y)
        n, we = v.get((x, y - 1, 0)), v.get((x - 1, y, 0))
        for i, p in enumerate(w.pl):
            if p[0] == 0 and s["pl"][i][:2] == [x, y]:
                return "Platform_" + "NESW"[s["pl"][i][2]]
        sh = ("N" if n else "") + ("W" if we else "")
        if c in "_T":
            if c == "T":
                ways = "".join(d for k, d in enumerate("NESW") if T(x + DX[k], y + DY[k]) == "T")
                return f"Track{'_' if T(x, y - 1) not in '_T' else ''}_{ways}"
            return "Pit_" + ("N" if T(x, y - 1) not in "_T" else "") + ("W" if T(x - 1, y) not in "_T" else "")
        if c in "vw" and c not in ice:
            return "Pool_" + ("N" if T(x, y - 1) != c else "") + ("W" if T(x - 1, y) != c else "")
        if c in "ABCD":
            k = "ABCD".index(c)
            return "Belt_" + "NESW"[(w.belt[k] + 2 * (s["belts"] >> k & 1)) & 3]
        if any(v.get((x, y, lv)) and isinstance(v[x, y, lv], tuple) for lv in (1, 2)) and c == ".":
            return "Floor_Under"
        if c in "~vw":
            return "Ice" + ("_Shade" + sh if sh else "_B" if (x * 7 + y * 3) % 5 == 0 else "")
        if not sh and (x, y) in getattr(w, "marks", {}):
            return "Bay_" + w.marks[x, y]
        return "Floor" + ("_Shade" + sh if sh else "")

    def walkable_floor(x, y):
        c = T(x, y)
        return (c in ".~ABCD" or c in ice) and (x, y, 0) not in v and 0 <= y < w.d

    for my in range(-SKY, w.d):
        for x in range(w.w):
            lab = None
            for lv in range(LV, -1, -1):
                y = my + lv
                if not 0 <= y < w.d:
                    continue
                b = v.get((x, y, lv)) if lv < LV else None
                u = v.get((x, y, lv - 1)) if lv else None
                plat = next((i for i, p in enumerate(w.pl) if lv and p[0] == lv and s["pl"][i][:2] == [x, y]), None)
                if b == "wall" or (u == "wall" and not b):
                    if y == w.d - 1:
                        if lv == 0:
                            lab = "Cap_SW" if x == 0 else "Cap_SE" if x == w.w - 1 else "Cap_S"
                        elif 0 < x < w.w - 1:
                            continue
                    if x in (0, w.w - 1) and lab is None:
                        lab = "Cap_" + ("N" if my == -SKY else "") + ("W" if x == 0 else "E")
                    if y == 0 and lab is None:
                        k = WALLS[(x - 1) % len(WALLS)]
                        row = "Upper" if my == -SKY + 1 else "Lower" if my == 0 else None
                        lab = "Cap_N" if my == -SKY else "Wall_Mid" if not row else \
                            f"Wall_Vent_{row}_{k[-1]}" if k.startswith("Vent") else f"{k}_{row}"
                elif b == "mast":
                    lab = "Mast_Foot" if lv == 0 else "Mast_Shaft"
                elif b == "deck":
                    op = "".join(d for d, dx in (("E", 1), ("W", -1)) if v.get((x + dx, y, lv)) != "deck")
                    op = "".join(c for c in "EW" if c in op)
                    lad = any((lx, ly, lh) == (x, y, lv) for lx, ly, lh in w.lad)
                    lab = f"Side{'Foot' if lv == 0 else 'Mid'}_{op}" + ("_Ladder" if lad else "")
                elif isinstance(b, tuple) or isinstance(u, tuple):
                    _, i, k = b if isinstance(b, tuple) else u
                    kind, o = art.KINDS[w.kinds[i]], w.boxes(s)[i][3]
                    if isinstance(b, tuple):
                        if o and k < 1:
                            continue                                 # hidden by the next part south anyway
                        lab = f"{kind}_V_Face_S" if o else f"{kind}_H_Face_{'LMR'[k + 1]}"
                    else:
                        lab = f"{kind}_V_Top_{'NMS'[k + 1]}" if o else f"{kind}_H_Top_{'LMR'[k + 1]}"
                    if walkable_floor(x, my):
                        lab += "_Over"
                elif u == "mast":
                    lab = "Mast_Top"
                elif plat is not None:
                    lab = "Platform_" + "NESW"[s["pl"][plat][2]]
                elif u == "deck":
                    op = "".join(d for k, d in enumerate("NESW") if not top_same(x + DX[k], y + DY[k], lv))
                    lab = f"Deck{lv}_{op}"
                elif lv == 0:
                    lab = floor(x, y)
                if lab:
                    break
            # a panel stands on its surface
            g[x, my] = lab or "Void"
    for x, h in [(q[0], q[2]) for q in w.link] + ([(w.goal[0], w.goal[2])] if getattr(w, "door", True) and w.goal[1] == 1 else []):
        for my, lab in ((-h, "Door_Lower"), (-h - 1, "Door_Upper")):
            if g[x, my].startswith("Wall"):                # a load may be hanging in front of it
                g[x, my] = lab
    if w.start[1] == w.d - 2:
        g[w.start[0], w.d - 1] = "Exit"
    for cx, cy, h, kind, arg in w.con:
        g[cx, cy - h] = f"Panel_{('Crane', 'Belt', 'Plat', 'Reset')[kind]}_{h}"
    for cx, cy in w.term:
        g[cx, cy] = "Panel_Reset_0"
    return g


def person(name, frame=0, flip=False, pal=None):
    if name == "frea":                                     # her own sprite, copied from the dev branch
        return kit.sprite(os.path.join(HERE, "ref", "frea.png"), os.path.join(HERE, "ref", "frea.pal"), frame, hflip=flip)
    if pal is None:
        pal = {"port_worker": "npc_blue", "worker_m": "npc_white", "worker_f": "npc_green", "construction_worker": "npc_construction_worker", "scientist_1": "npc_3", "devon_employee": "npc_2", "brendan/walking": "brendan"}.get(name, "npc_1")
    return kit.sprite(PEOPLE + name + ".png", PALS + pal + ".pal", frame, hflip=flip)


_mt = {}


def meta(lab, layers=(0, 1)):
    if (lab, layers) not in _mt:
        _mt[lab, layers] = PK.render_metatile(DATA[ID[lab]], layers)
    return _mt[lab, layers]


GAP = 2                                                   # cells between the floors of a tower in a picture


def at(w, x, y, h):
    """(column, row) in the picture of the cell where something at height h on (x, y) is drawn"""
    if len(w.floors()) > 1:
        f = next(i for i, (a, b) in enumerate(w.floors()) if a <= x <= b)
        x = x - w.floors()[f][0] + f * (w.floors()[0][1] + 1 + GAP)
    return x, y - h + SKY


def render(w, s, people=(), cranes=True):
    fl = w.floors()
    if len(fl) > 1:
        ims = []
        for f, (a, b) in enumerate(fl):
            v, t = w.floor(f, s)
            ims.append(render(v, t, [(sp, x - a, y, h) for sp, x, y, h in people if a < x < b], cranes))
        im = Image.new("RGBA", (sum(i.width for i in ims) + GAP * 16 * (len(fl) - 1), ims[0].height), (30, 32, 44, 255))
        for f, i in enumerate(ims):
            im.paste(i, (f * (i.width + GAP * 16), 0))
        return im
    """people: [(sprite, x, y, h)]. Walkers on the floor go under the top layer, higher ones over it, as in the game"""
    g = cells(w, s)
    im = Image.new("RGBA", (w.w * 16, (w.d + SKY) * 16), (0, 0, 0, 255))
    for (x, my), lab in g.items():
        im.alpha_composite(meta(lab, (0,)), (x * 16, (my + SKY) * 16))
        if DS[ID[lab]].layer != kit.LAYER_NORMAL:
            im.alpha_composite(meta(lab, (1,)), (x * 16, (my + SKY) * 16))
    order = sorted(people, key=lambda p: p[2])
    for sp, x, y, h in order:
        if h == 0:
            im.alpha_composite(sp, (x * 16, (y - h + SKY - 1) * 16))
    for (x, my), lab in g.items():
        if DS[ID[lab]].layer == kit.LAYER_NORMAL:
            im.alpha_composite(meta(lab, (1,)), (x * 16, (my + SKY) * 16))
    for sp, x, y, h in order:
        if h:
            im.alpha_composite(sp, (x * 16, (y - h + SKY - 1) * 16))
    if cranes:
        import crane
        for i in range(len(w.cr)):
            crane.draw(im, w, s, i, SKY)
    return im
