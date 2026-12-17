#!/usr/bin/env python3
"""Battle Resort and the Pokétopia connections: round 1 mockups (docs/orchid/battle_resort.md).

Drafts only: reads the installed maps and tilesets, writes PNGs into mockups/ and touches nothing else.
Run from the repo root: .venv/bin/python -B dev_scripts/battle_resort/mockups.py
"""
import json, os, re, struct, sys
from PIL import Image, ImageDraw, ImageFont
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
os.chdir(ROOT); sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio
OUT = "dev_scripts/battle_resort/mockups/"
LAY = {l["id"]: l for l in json.load(open("data/layouts/layouts.json"))["layouts"] if l}
# the Battle Park as it was before it became a theme park: the Spire, the Garden, the Centre and the palace are still cut from it
LAY["LAYOUT_POKETOPIA_PARK"] = LAY["LAYOUT_POKETOPIA_PARK"] | {"width": 56, "height": 44, "primary_tileset": "gTileset_General",
    "secondary_tileset": "gTileset_BattleFrontierOutsideEast", "blockdata_filepath": "dev_scripts/battle_resort/old_park.bin"}
HDR = open("src/data/tilesets/headers.h").read(); MT = open("src/data/tilesets/metatiles.h").read()


def ts_path(t):
    m = re.search(r"struct Tileset " + t + r"\s*=\s*\{(.*?)\};", HDR, re.S)[1]
    n = re.search(r"\.metatiles\s*=\s*(\w+)", m)[1]
    return os.path.dirname(re.search(n + r'\[\]\s*=\s*INCBIN_U16\("([^"]+)"', MT)[1]).replace("data/tilesets/", "")


_P = {}
def pair(sec, pri="gTileset_General"):
    if (pri, sec) not in _P: _P[pri, sec] = tsio.Pair(ts_path(pri), ts_path(sec))
    return _P[pri, sec]


_M = {}
def meta(i, sec="gTileset_TosaPort", pri="gTileset_General"):
    k = (i, sec, pri)
    if k not in _M:
        t = Image.new("RGBA", (16, 16)); pair(sec, pri).render_meta(t, i, 0, 0); _M[k] = t.convert("RGB")
    return _M[k]


def render_map(name):
    d = json.load(open(f"data/maps/{name}/map.json")); l = LAY[d["layout"]]
    b = open(l["blockdata_filepath"], "rb").read(); w, h = l["width"], l["height"]
    im = Image.new("RGB", (w * 16, h * 16))
    for i, v in enumerate(struct.unpack("<%dH" % (w * h), b[:w * h * 2])):
        im.paste(meta(v & 0x3FF, l["secondary_tileset"], l["primary_tileset"]), (i % w * 16, i // w * 16))
    return im


def grab(name, x, y, w, h):
    return render_map(name).crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16))


def sheet(sec, c, r, w, h):
    im = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w): im.paste(meta(512 + (r + y) * 16 + c + x, sec), (x * 16, y * 16))
    return im


class Draft:
    """Ground codes: '.' grass, 's' sand, 'w' sea, 'c' cobble, 'p' sand path, 'b' boardwalk."""

    def __init__(self, w, h, fill="."):
        self.w, self.h = w, h; self.g = [[fill] * w for _ in range(h)]; self.st = []; self.tr = []; self.pp = []

    def box(self, ch, x0, y0, x1, y1):
        for y in range(max(0, y0), min(self.h, y1 + 1)):
            for x in range(max(0, x0), min(self.w, x1 + 1)): self.g[y][x] = ch
        return self

    def at(self, x, y):
        return self.g[min(max(y, 0), self.h - 1)][min(max(x, 0), self.w - 1)]

    def stamp(self, im, x, y): self.st.append((im, x, y))
    def tree(self, x, y): self.tr.append((x, y))
    def trees(self, x0, y0, x1, y1):
        for y in range(y0, y1 + 1, 2):
            for x in range(x0, x1 + 1, 2): self.tree(x, y)

    def cell(self, x, y):
        ch = self.g[y][x]; a = self.at
        if ch == "w": return meta(368)
        if ch == "b": return meta(512 + 29 * 16 + 10)
        if ch in "cp":
            o = lambda dx, dy: a(x + dx, y + dy) not in (ch, "#")
            base = 520 if ch == "c" else 280
            col = 0 if o(-1, 0) and not o(1, 0) else 2 if o(1, 0) and not o(-1, 0) else 1
            row = 0 if o(0, -1) and not o(0, 1) else 2 if o(0, 1) and not o(0, -1) else 1
            return meta(base + row * 8 + col)
        if ch == "s":
            w = lambda dx, dy: a(x + dx, y + dy) == "w"
            col = 0 if w(-1, 0) else 2 if w(1, 0) else 1; row = 0 if w(0, -1) else 2 if w(0, 1) else 1
            if (col, row) == (1, 1):
                if w(-1, 1): return meta(325)
                if w(1, 1): return meta(326)
                if w(-1, -1): return meta(317)
                if w(1, -1): return meta(318)
            return meta(283 + row * 8 + col)
        return meta(1)

    def draw(self):
        im = Image.new("RGB", (self.w * 16, self.h * 16))
        for y in range(self.h):
            for x in range(self.w): im.paste(self.cell(x, y), (x * 16, y * 16))
        for x, y in sorted(self.tr, key=lambda t: t[1]): im.paste(TREE[0], (x * 16, y * 16), TREE[1])
        for s, x, y in self.st: im.paste(s, (int(x * 16), int(y * 16)))
        for n, x, y in self.pp:
            s = person(n)
            if s: im.paste(s, (x * 16 + 8 - s.width // 2, y * 16 + 16 - s.height), s)
        return im


def person(n):
    p = f"graphics/object_events/pics/people/{n}.png"
    if not os.path.exists(p): return None
    im = Image.open(p); fw = 16; im2 = im.crop((0, 0, fw, im.height)); k = im2.convert("RGBA"); px = im2.load(); q = k.load()
    for y in range(k.height):
        for x in range(k.width):
            if px[x, y] == 0: q[x, y] = (0, 0, 0, 0)
    return k


def key_grass(im):
    """A mask that drops the grass round a piece, so it sits on whatever is under it."""
    m = Image.new("L", im.size, 255); g = {p for _, p in meta(1).getcolors(99)}; px, q = im.load(), m.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y] in g: q[x, y] = 0
    return m


_t = grab("CorralCity", 22, 28, 2, 3)      # the free-standing tree on the green
TREE = (_t, key_grass(_t))
FONT = ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial Bold.ttf", 15)
SMALL = ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial.ttf", 13)


def tag(d, x, y, t, f=None, fg="white", bg=(20, 30, 28)):
    f = f or SMALL; b = d.textbbox((0, 0), t, font=f); w, h = b[2] - b[0] + 8, b[3] + 6
    d.rectangle((x - w // 2, y, x - w // 2 + w, y + h), fill=bg); d.text((x - w // 2 + 4, y + 2), t, font=f, fill=fg)


def resort(stage):
    """stage 1: the day the player gets the keys. stage 4: every room of the villa furnished."""
    r = Draft(50, 44); full = stage >= 4
    r.box("w", 0, 0, 5, 43).box("w", 0, 39, 49, 43)                          # sea, west and south
    r.box("s", 6, 4, 8, 38).box("s", 6, 35, 49, 38)                           # beach
    r.box("s", 43, 33, 49, 35).box("w", 43, 36, 49, 38)                      # steps up to meet the Gate's beach
    r.box("c", 18, 19, 31, 28).box("c", 11, 26, 49, 27).box("c", 24, 15, 25, 19)   # plaza, the road out, the villa's drive
    r.box("c", 43, 11, 44, 26).box("c", 24, 28, 25, 34).box("c", 11, 18, 12, 26)
    r.trees(6, -1, 48, 1); r.trees(46, 3, 48, 21); r.trees(46, 28, 48, 31)
    r.tree(10, 4); r.tree(12, 6); r.tree(36, 5); r.tree(38, 7); r.tree(34, 3)
    if not full: [r.tree(*t) for t in ((19, 13), (29, 13), (15, 9), (33, 9))]
    VILLA = grab("PoketopiaPark", 20, 22, 14, 9)
    r.stamp(VILLA, 18, 5.6)
    r.stamp(grab("PoketopiaPark", 26, 37, 4, 4), 41.6, 7)                     # lodge to the Battle Park
    r.stamp(grab("JuranCity", 12, 23, 5, 10), 38, 14.8)                         # the hotel
    r.stamp(grab("TimahCity", 8, 25, 5, 5), 12, 28.9)                      # the cafe
    r.stamp(grab("TimahCity", 8, 25, 5, 5), 32, 28.9)                      # the Exchange Service Corner
    shut = grab("TimahCity", 26, 24, 4, 4)
    r.stamp(shut, 10, 13.9)                                                  # shut villa: the syndicate's later
    r.stamp(shut, 38, 28.9)                                                  # shut villa: furniture dealer later
    tent = sheet("gTileset_Slateport", 1, 23, 5, 3)
    if full: r.stamp(tent, 31, 15.9)
    um = [sheet("gTileset_Slateport", c, 14, 2, 2) for c in (2, 4, 6)]
    spots = [(12, 35), (16, 36), (28, 35), (32, 36), (37, 35), (40, 36), (45, 33), (20, 35)]
    for i, (x, y) in enumerate(spots if full else spots[:2]): r.stamp(um[i % 3], x, y)
    yacht = sheet("gTileset_Slateport", 8, 19, 3, 2)
    for x in range(2, 6): r.g[22][x] = r.g[23][x] = "b"
    r.stamp(yacht, 2, 19.5)
    if full:
        r.stamp(yacht, 1, 25); r.stamp(yacht, 14, 41)
        for x in (19, 27): r.stamp(grab("CorralCity", 17, 5, 1, 1), x, 18); r.stamp(grab("CorralCity", 17, 5, 1, 1), x + 1, 18)
    crowd = ["sailor", "gentleman"] + (["rich_boy", "lass", "woman_5", "expert_m", "pokefan_f", "tuber_f", "beauty", "artist", "cameraman"] if full else [])
    at = [(4, 22), (36, 26), (21, 22), (28, 24), (14, 27), (33, 20), (24, 17), (30, 37), (27, 21), (20, 26), (34, 25)]
    r.pp = [(n, *p) for n, p in zip(crowd, at)]
    r.pp.append(("brendan/walking", 25, 24))
    return r


def coast(kind):
    """Pokétopia Gate (road at y 14-15, beach at 21) to Corral City (road at y 10-11 here, beach at 23)."""
    if kind == "boardwalk":
        r = Draft(40, 36, "w"); r.box("b", 0, 18, 39, 19)
        r.box("b", 16, 12, 23, 24)
        return r
    r = Draft(40, 36); r.box("w", 0, 28, 39, 35).box("s", 0, 25, 39, 27)
    r.box(".", 20, 25, 39, 26).box("s", 20, 27, 39, 29)                      # the beach steps down two rows to meet Corral's
    r.box("c", 0, 18, 18, 19).box("c", 17, 14, 18, 19).box("c", 17, 14, 39, 15)
    r.trees(0, -1, 38, 5); r.trees(0, 7, 8, 11); r.trees(24, 7, 38, 8)
    for t in ((4, 21), (11, 22), (22, 20), (28, 21), (34, 20), (12, 9), (20, 9)): r.tree(*t)
    grass = meta(13)
    for x in range(22, 34):
        for y in range(17, 20): r.stamp(grass, x, y)
    for i, (x, y) in enumerate(((6, 25), (14, 25), (27, 27))): r.stamp(sheet("gTileset_Slateport", 2 + 2 * i, 14, 2, 2), x, y)
    return r


def island(opt):
    """The whole island at 4 px a tile. Maps that only join through a door are drawn apart, with a dotted line."""
    S = 4; W, H = 190, 118; im = Image.new("RGB", (W * S, H * S + 30), (79, 108, 214)); d = ImageDraw.Draw(im); oy = 30
    def put(src, x, y): im.paste(src.resize((src.width // 16 * S, src.height // 16 * S), Image.BOX), (x * S, y * S + oy))
    P = {"gate": (60, 68), "park": (64, 18), "coast": (92, 64), "corral": (132, 58), "resort": (10, 56)}
    if opt == "B": P["resort"] = (8, 18)
    if opt == "C": P["resort"] = (134, 4)
    put(render_map("PoketopiaGate"), *P["gate"]); put(render_map("PoketopiaPark"), *P["park"]); put(render_map("CorralCity"), *P["corral"])
    put(coast("boardwalk" if opt == "B" else "road").draw(), *P["coast"]); put(resort(4).draw(), *P["resort"])
    def dots(a, b, col=(255, 235, 120)):
        (x0, y0), (x1, y1) = a, b; n = max(1, int(max(abs(x1 - x0), abs(y1 - y0)) / 2))
        for i in range(n + 1):
            x, y = (x0 + (x1 - x0) * i / n) * S, (y0 + (y1 - y0) * i / n) * S + oy; d.ellipse((x - 2.5, y - 2.5, x + 2.5, y + 2.5), fill=col, outline=(60, 40, 0))
    dots((85, 75), (92, 59))                                                  # Gate lodge to the park
    dots((110, 57), (142, 63))                                                # park and Corral both open on the safari's lodge
    if opt == "A": dots((54, 65), (64, 52))
    if opt == "B": dots((52, 30), (64, 36))
    if opt == "C": dots((154, 94), (154, 104)); dots((154, 104), (182, 104)); dots((182, 104), (182, 44))
    tag(d, 126 * S, 49 * S + oy, "Night Safari lodge", SMALL, bg=(70, 40, 90))
    for k, t in (("gate", "Pokétopia Gate"), ("park", "Battle Park"), ("coast", "Boardwalk (new)" if opt == "B" else "Coast road (new)"), ("corral", "Corral City"), ("resort", "Battle Resort (new)")):
        w = {"gate": 32, "park": 56, "coast": 40, "corral": 44, "resort": 50}[k]; new = "new" in t
        tag(d, int((P[k][0] + w / 2) * S), P[k][1] * S + oy + 4, t, FONT, bg=(168, 62, 10) if new else (20, 30, 28))
    ttl = {"A": "A. One island you can walk round: the resort is west of the Gate, with a back way into the Battle Park",
           "B": "B. The Gate and Corral City joined by a boardwalk over the sea; the resort is reached only from the Battle Park",
           "C": "C. The resort is an islet of its own, reached by boat from Corral City's marina"}[opt]
    d.rectangle((0, 0, im.width, 29), fill=(20, 30, 28)); d.text((8, 6), ttl, font=SMALL, fill="white")
    return im


def main():
    ims = [island(o) for o in "ABC"]
    o = Image.new("RGB", (ims[0].width, sum(i.height for i in ims) + 20), "white"); y = 0
    for i in ims: o.paste(i, (0, y)); y += i.height + 10
    o.save(OUT + "1_island.png"); print("1_island", o.size)
    a, b = resort(1).draw(), resort(4).draw(); o = Image.new("RGB", (a.width * 2 + 16, a.height + 30), (20, 30, 28)); o.paste(a, (0, 30)); o.paste(b, (a.width + 16, 30)); d = ImageDraw.Draw(o)
    d.text((8, 6), "The day you get the keys", font=FONT, fill="white"); d.text((a.width + 24, 6), "Every room of the villa furnished", font=FONT, fill="white")
    common = [(25, 13.3, "Villa de Pula (stand-in art)"), (14.5, 34, "Café"), (34.5, 34, "Exchange Corner"), (40.5, 25, "Hotel"), (43.6, 11.2, "To the Battle Park"), (4.5, 24.3, "Jetty"), (46.6, 28, "To the Gate")]
    for x, y, t in common + [(12, 18, "Shut villa"), (40, 33, "Shut villa")]: tag(d, int(x * 16), int(y * 16) + 30, t)
    for x, y, t in common + [(12, 18, "Ribbon syndicate"), (40, 33, "Furniture dealer"), (33.5, 19, "Contest hall")]: tag(d, int(x * 16) + a.width + 16, int(y * 16) + 30, t)
    o.save(OUT + "2_resort.png"); print("2_resort", o.size)
    c = coast("road").draw(); c.save(OUT + "3_coast_road.png"); print("3_coast_road", c.size)


if __name__ == "__main__":
    main()
