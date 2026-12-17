"""Desalination Plant mockups: what the sheets are painted with. Nothing here changes the game.

Everything that exists already is drawn out of the installed tilesets (tsio). A Room keeps count of which tile of which tileset it used, so
every sheet can say how much of a new secondary tileset it would take: tiles (flips merged), palettes, blocks."""
import importlib.util
import json
import os
import re
import struct
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
OUT = MINE = os.path.join(HERE, "mockups")
os.chdir(ROOT)
for d in ("dev_scripts/rail_tileset", "dev_scripts/tile_depth"):
    sys.path.insert(0, os.path.join(ROOT, d))
import depth  # noqa: E402,F401
import tsio  # noqa: E402

T = 16
_pairs = {}


def pair(sec):
    if sec not in _pairs:
        _pairs[sec] = tsio.Pair("primary/building" if sec in ("changu_cargo", "cold_storage") else "primary/general", "secondary/" + sec)
    return _pairs[sec]


_meta = {}


def meta(sec, n, top=None):
    """one block as RGBA. top=True: only its upper layer, the rest see-through"""
    k = sec, n, top
    if k not in _meta:
        im, p = Image.new("RGBA", (T, T), (0, 0, 0, 0)), pair(sec)
        px = im.load()
        for q, e in enumerate(p.meta(n)):
            if top and q < 4 or top is False and q >= 4:
                continue
            t, c = p.tile(e & 1023), p.pal(e >> 12)
            for j in range(8):
                for i in range(8):
                    v = t[7 - j if e & 0x800 else j][7 - i if e & 0x400 else i]
                    if v or q < 4 and not top:
                        px[q % 2 * 8 + i, q % 4 // 2 * 8 + j] = tuple(c[v]) + (255,)
        _meta[k] = im
    return _meta[k]


def lift(im, grounds):
    """a piece without its floor. grounds: the floor blocks (16 x 16) it may stand on; a pixel goes if it matches one of them there"""
    out = im.copy()
    p, gs = out.load(), [g.load() for g in grounds]
    for y in range(im.height):
        for x in range(im.width):
            if any(p[x, y][:3] == g[x % T, y % T][:3] for g in gs):
                p[x, y] = (0, 0, 0, 0)
    return out


def recolour(im, m):
    out = im.copy()
    p = out.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3] and p[x, y][:3] in m:
                p[x, y] = tuple(m[p[x, y][:3]]) + (255,)
    return out


def flips(t):
    f = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
    return min(f)


class Room:
    """w x h blocks. Ground is whole blocks; pieces go over it. solid: what stops people"""

    def __init__(self, w, h, sec, fill, solid=False):
        self.w, self.h, self.sec = w, h, sec
        self.im = Image.new("RGBA", (w * T, h * T))
        self.topim = Image.new("RGBA", (w * T, h * T))
        self.solid = [[solid] * w for _ in range(h)]
        self.people, self.tiles, self.pals, self.blocks, self.new = [], set(), set(), set(), {}
        self.arts = []
        for y in range(h):
            for x in range(w):
                self.block(x, y, fill, solid)

    def count(self, sec, n):
        self.blocks.add((sec, n))
        for e in pair(sec).meta(n):
            if e & 1023 >= 512:
                self.tiles.add((sec, e & 1023))
            if e & 1023 and e >> 12 > 5:
                self.pals.add((sec, e >> 12))

    def block(self, x, y, n, solid=None, sec=None):
        if not (0 <= x < self.w and 0 <= y < self.h):
            return
        sec = sec or self.sec
        self.im.paste(meta(sec, n), (x * T, y * T))
        self.count(sec, n)
        if solid is not None:
            self.solid[y][x] = solid

    def rows(self, x, y, text, solid=None, sec=None):
        """blocks as hex, . = leave alone"""
        for j, r in enumerate(text.strip().split("\n")):
            for i, c in enumerate(r.split()):
                if c != ".":
                    self.block(x + i, y + j, int(c, 16), solid, sec)

    def over(self, x, y, n, sec, grounds, solid=None):
        """a block from another set, laid over this room's floor"""
        im = lift(meta(sec, n), grounds)
        self.im.alpha_composite(im, (x * T, y * T))
        self.count(sec, n)
        if solid is not None:
            self.solid[y][x] = solid

    def art(self, im, px, py, name, pal=None, solid=None, top=False):
        """new art at a pixel place. Its tiles are counted once however often it is used. solid: rows of '#', '.' or ' ' (leave alone)"""
        (self.topim if top else self.im).alpha_composite(im, (px, py)) if px >= 0 and py >= 0 else None
        self.new.setdefault(name, (im, px % 8, py % 8))
        if solid:
            for j, r in enumerate(solid):
                for i, c in enumerate(r):
                    if c != " ":
                        self.solid[py // T + j][px // T + i] = c == "#"

    def who(self, im, x, y, solid=True):
        self.people.append((y, im, x * T + 8 - im.width // 2, y * T + 14 - im.height + (2 if im.width != 16 else 0)))
        if solid:
            self.solid[y][x] = True

    def render(self, people=True):
        out = self.im.copy()
        if people:
            for _, a, x, y in sorted(self.people, key=lambda q: q[0]):
                b = Image.new("RGBA", out.size)
                b.paste(a, (x, y))
                out.alpha_composite(b)
        out.alpha_composite(self.topim)
        return out

    def budget(self):
        """-> tiles reused, tiles new, palettes reused, blocks reused"""
        new = set()
        for im, ox, oy in self.new.values():
            b = Image.new("RGBA", ((im.width + ox + 7) // 8 * 8, (im.height + oy + 7) // 8 * 8))
            b.paste(im, (ox, oy))
            p = b.load()
            for y in range(0, b.height, 8):
                for x in range(0, b.width, 8):
                    t = tuple(tuple(p[x + i, y + j] if p[x + i, y + j][3] else 0 for i in range(8)) for j in range(8))
                    if any(map(any, t)):
                        new.add(flips(tuple(tuple(c if c else (0, 0, 0, 0) for c in r) for r in t)))
        seen = set()
        for sec, n in self.tiles:                           # the same picture in two sets counts once
            seen.add(flips(tuple(map(tuple, pair(sec).tile(n)))))
        return len(seen), len(new), len({tuple(map(tuple, pair(s).pal(n))) for s, n in self.pals}), len(self.blocks)

    def flat(self):
        """a check on budget(), and always the higher of the two: every different 8 x 8 picture in the finished map that isn't one of General's"""
        p = self.im.convert("RGB").load()
        own = set()
        for n, t in enumerate(pair(self.sec).p.tiles):
            for c in range(6):
                q = pair(self.sec).pal(c)
                own.add(flips(tuple(tuple(q[v] for v in r) for r in t)))
        seen = set()
        for y in range(0, self.h * T, 8):
            for x in range(0, self.w * T, 8):
                seen.add(flips(tuple(tuple(p[x + i, y + j] for i in range(8)) for j in range(8))))
        return len(seen - own)

    def reach(self, start, also=()):
        """every square that can be walked to from start"""
        seen, st = {start}, [start]
        while st:
            x, y = st.pop()
            for i, j in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= i < self.w and 0 <= j < self.h and (i, j) not in seen and not self.solid[j][i]:
                    seen.add((i, j))
                    st.append((i, j))
        return seen


# ------------------------------------------------------------------ maps the game had, or has
def layouts(old=False):
    raw = subprocess.check_output(["git", "show", "1d1d50b3a2^:data/layouts/layouts.json"]) if old else open("data/layouts/layouts.json").read()
    return {l["name"][:-7]: l for l in json.loads(raw)["layouts"] if l}


def grid(name, old=False):
    """a map's block numbers, its solid squares and its secondary tileset"""
    l = layouts(old)[name]
    raw = subprocess.check_output(["git", "show", "1d1d50b3a2^:" + l["blockdata_filepath"]]) if old else open(l["blockdata_filepath"], "rb").read()
    v = struct.unpack("<%dH" % (l["width"] * l["height"]), raw[:l["width"] * l["height"] * 2])
    w = l["width"]
    sec = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", l["secondary_tileset"][9:]).lower()
    return [[c & 1023 for c in v[y * w:y * w + w]] for y in range(l["height"])], [[bool(c >> 10 & 3) for c in v[y * w:y * w + w]] for y in range(l["height"])], sec


# ------------------------------------------------------------------ people and Pokémon
PICS = os.path.join(ROOT, "graphics", "object_events", "pics")
PAL = dict(re.findall(r"\[(\w+)\] = (\w+)", ""))
PALS = {"brendan/walking": "brendan", "team_aqua/aqua_member_m": "npc_4", "team_aqua/aqua_member_f": "npc_4", "team_magma/magma_member_f": "npc_2",
        "wally": "npc_1", "worker_m": "npc_white", "worker_f": "npc_green", "scientist_1": "npc_3", "port_worker": "npc_blue", "construction_worker": "npc_construction_worker",
        "mo": "mo", "frea": "frea", "swimmer_m_water": "npc_1", "fisherman": "npc_3"}


def info_pals():
    """the palette the game gives each people sprite, from its own table"""
    g = open("src/data/object_events/object_event_graphics_info.h").read()
    e = open("src/event_object_movement.c").read()
    tag = dict(re.findall(r"\{(gObjectEventPal_\w+),\s*(OBJ_EVENT_PAL_TAG_\w+)\}", e))
    inc = open("src/data/object_events/object_event_graphics.h").read()
    pal = dict(re.findall(r"(gObjectEventPal_\w+)\[\] = INCBIN_U16\(\"graphics/object_events/palettes/(\w+)\.gbapal", inc))
    by = {t: pal.get(n) for n, t in tag.items()}
    out = {}
    for n, t in re.findall(r"gObjectEventGraphicsInfo_(\w+) = \{.*?paletteTag = (\w+)", g, re.S):
        out[n.lower()] = by.get(t)
    return out


INFO = info_pals()


def person(name="brendan/walking", facing="down", frame=None, pal=None):
    im = Image.open(os.path.join(PICS, "people", name + ".png"))
    i = {"down": 0, "up": 1, "left": 2, "right": 2}[facing] if frame is None else frame
    key = name.split("/")[-1].replace("_", "")
    p = pal or PALS.get(name) or INFO.get(key) or "npc_1"
    cols = p if isinstance(p, list) else tsio.load_pal(os.path.join(PICS, "..", "palettes", p + ".pal"))
    w = 16 if im.height <= 32 else 32
    out = Image.new("RGBA", (w, im.height), (0, 0, 0, 0))
    for y in range(im.height):
        for x in range(w):
            v = im.getpixel((i * w + x, y)) & 15
            if v:
                out.putpixel((x, y), tuple(cols[v]) + (255,))
    return out.transpose(Image.FLIP_LEFT_RIGHT) if facing == "right" else out


def pokemon(name, frame=0):
    d = os.path.join(ROOT, "graphics", "pokemon", name)
    im = Image.open(os.path.join(d, "overworld.png"))
    h, cols = im.height, tsio.load_pal(os.path.join(d, "overworld_normal.pal"))
    out = Image.new("RGBA", (h, h), (0, 0, 0, 0))
    for y in range(h):
        for x in range(h):
            v = im.getpixel((frame * h + x, y))
            if v:
                out.putpixel((x, y), tuple(cols[v]) + (255,))
    return out


# ------------------------------------------------------------------ sheets
BG, FG, DIM, GOLD = (32, 32, 44), (232, 232, 232), (160, 160, 176), (248, 216, 120)


def font(n):
    return ImageFont.load_default(size=n)


def keep(im, path):
    """a sheet is never redrawn once the owner may have seen it: their picks point at it. Use a new number, or delete a sheet nobody has been shown"""
    if OUT == MINE and os.path.exists(os.path.join(OUT, path)):       # only this plant's own folder: other plans use this file too
        return print("kept as it was:", path)
    im.save(os.path.join(OUT, path))


def sheet(path, title, cells, scale=2, cols=1, notes=(), gap=14):
    """cells: [(caption, image 1x)], laid out in columns"""
    ims = [(c, i.convert("RGBA").resize((i.width * scale, i.height * scale), Image.NEAREST)) for c, i in cells]
    rows = [ims[i:i + cols] for i in range(0, len(ims), cols)]
    w = max(sum(i.width + gap for _, i in r) + gap for r in rows)
    w = max(w, 20 + int(font(22).getlength(title)), *[20 + int(font(14).getlength(n)) for n in notes] or [0])
    h = 44 + 18 * len(notes) + sum(max(i.height for _, i in r) + 24 + gap for r in rows)
    im = Image.new("RGB", (w, h), BG)
    d = ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=FG, font=font(22))
    y = 40
    for n in notes:
        d.text((gap, y), n, fill=DIM, font=font(14))
        y += 18
    for r in rows:
        x = gap
        for c, i in r:
            d.text((x, y + 2), c, fill=GOLD, font=font(15))
            im.paste(i, (x, y + 24), i)
            x += i.width + gap
        y += max(i.height for _, i in r) + 24 + gap
    os.makedirs(OUT, exist_ok=True)
    keep(im, path)
    print(path, im.size)
    return im
