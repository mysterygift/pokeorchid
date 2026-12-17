"""A third pass for the plant's other new pieces, as a mockup: the outline made slate all the way round, as vanilla's machines have it, and nothing else.
Not in the game. Draws indoor_vanilla.png (pieces beside vanilla's) and indoor_before_after.png (rooms), and counts whether it would fit.
usage: .venv/bin/python -B dev_scripts/power_plant/third.py [--fit]"""
import colorsys, contextlib, os, sys, types
import art, base_art as BA, interior as I, ppkit as K
from art import RED, SLATE, STEEL
from PIL import Image, ImageDraw, ImageFont

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups"); T = 16
DARK = {STEEL: (32, 32, 48), SLATE: (41, 49, 90)}                       # B1F: slate is its floor's own colour


def ink_out(a, open_="", low=False, skip=lambda x, y: False):
    """the edge a piece shows to the outside (not its mesh or gaps) goes to slate; red parts keep a red edge. open_: sides where it joins the next one"""
    at = lambda x, y: 0 <= x < a.w and 0 <= y < a.h and a.px[y][x]
    out = {(x, y) for x in range(-1, a.w + 1) for y in range(-1, a.h + 1) if not (0 <= x < a.w and 0 <= y < a.h)}; todo = list(out)
    while todo:
        x, y = todo.pop()
        for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= q[0] < a.w and 0 <= q[1] < a.h and q not in out and not at(*q): out.add(q); todo.append(q)
    side = {"n": lambda x, y: y < 0, "s": lambda x, y: y >= a.h, "w": lambda x, y: x < 0, "e": lambda x, y: x >= a.w}
    edge = [(x, y) for y in range(a.h) for x in range(a.w) if at(x, y) and any(q in out and not any(side[s](*q) for s in open_) for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))]
    for x, y in edge:
        if not skip(x, y): a.px[y][x] = RED if a.px[y][x][0] > a.px[y][x][2] + 60 else DARK[STEEL] if low else STEEL
    return a


LOW = [False]; OLD = types.SimpleNamespace(panel=art.panel_v2, gate=art.gate_v2, pipe=art.pipe_v2, arc=BA.arc_v2, trunk=BA.trunk_v2, house=BA.housing_v2, plate=I.Floor.plate)
ENDS = lambda kind: {"h": "ew", "v": "ns"}.get(kind, kind)


def lamp(a):
    """the bulb on top keeps its colour: the rows above the case"""
    top = min(y for y in range(a.h) if sum(1 for c in a.px[y] if c) > 4); return lambda x, y: y < top


def arc(*k, **kw):
    a = OLD.arc(*k, **kw); posts = OLD.arc(*(k[:1] or (True,)), live=False); return ink_out(a, low=True, skip=lambda x, y: not posts.px[y][x])


def trunk(kind, *k, **kw):
    a = OLD.trunk(kind, *k, **kw); ends = kind; return ink_out(a, ends, True)


def plate(self, x0, y0, x1, y1, drop=True, tone=None):
    OLD.plate(self, x0, y0, x1, y1, drop, tone); px = self.low.load()
    if tone != "dark":
        for x in range(x0 * T, (x1 + 1) * T): px[x, y0 * T] = STEEL
        for y in range(y0 * T, (y1 + 1) * T): px[x0 * T, y] = STEEL


@contextlib.contextmanager
def third(low=False):
    art.panel_v2 = lambda *k, **kw: (lambda a: ink_out(a, low=low, skip=lamp(a)))(OLD.panel(*k, **kw))
    art.gate_v2 = lambda *k, **kw: ink_out(OLD.gate(*k, **kw), low=low)
    art.pipe_v2 = lambda kind, *k, **kw: ink_out(OLD.pipe(kind, *k, **kw), ENDS(kind), low)
    BA.arc_v2 = arc
    BA.trunk_v2 = trunk; BA.housing_v2 = lambda *k, **kw: ink_out(OLD.house(*k, **kw), low=True); I.Floor.plate = plate
    try: yield
    finally: art.panel_v2, art.gate_v2, art.pipe_v2, BA.arc_v2, BA.trunk_v2, BA.housing_v2, I.Floor.plate = OLD.panel, OLD.gate, OLD.pipe, OLD.arc, OLD.trunk, OLD.house, OLD.plate


def measure(px):
    on = {(x, y): c[:3] for y, r in enumerate(px) for x, c in enumerate(r) if c}; near = lambda x, y: ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))
    edge = [c for q, c in on.items() if any(n not in on for n in near(*q))]; sat = sum(colorsys.rgb_to_hsv(*[v / 255 for v in c])[1] for c in on.values()) / len(on)
    return "%d%% dark edge, %d%% colour" % (round(100 * sum(sum(c) < 330 for c in edge) / len(edge)), round(100 * sat))


def vanilla(rows):
    """a piece of the old hideout's, without its floor: the upper layer of its blocks"""
    rr = [r.split() for r in rows.split("/")]; a = art.Art(16 * max(map(len, rr)), 16 * len(rr)); pr = K.P("gTileset_Facility", "gTileset_Building")
    for j, r in enumerate(rr):
        for i, n in enumerate(r):
            if n == ".": continue
            z = [Image.new("RGB", (16, 16), c) for c in ((255, 0, 255), (0, 255, 0))]
            for q in z:
                for k in range(4): pr.render_entry(q, pr.meta(int(n, 16))[4 + k], k % 2 * 8, k // 2 * 8, True)
            for y in range(16):
                for x in range(16):
                    if z[0].getpixel((x, y)) == z[1].getpixel((x, y)): a.px[j * 16 + y][i * 16 + x] = z[0].getpixel((x, y))
    return a


def row(*parts):
    """pieces side by side as one drawing: (piece, x, y) ..."""
    a = art.Art(max(p.w + x for p, x, _ in parts), max(p.h + y for p, _, y in parts))
    for p, x, y in parts:
        for j in range(p.h):
            for i in range(p.w):
                if p.px[j][i]: a.put(x + i, y + j, p.px[j][i])
        a.shadow |= {(x + i, y + j) for i, j in p.shadow}
    return a


def on(a, low):
    tile = I.BASE(512) if low else I.NM(528); w, h = (a.w + 24) // 16 * 16 + 16, (a.h + 24) // 16 * 16; im = Image.new("RGB", (w, h))
    for y in range(0, h, 16):
        for x in range(0, w, 16): im.paste(tile, (x, y))
    px = im.load(); X, Y = (w - a.w) // 2, (h - a.h) // 2
    for i, j in a.shadow:
        if 0 <= X + i < w and 0 <= Y + j < h: px[X + i, Y + j] = tuple(int(v * .72) for v in px[X + i, Y + j])
    b = art.Art(a.w, a.h); b.px = a.px; art.lay(im, b, X, Y); return im


def slab():
    f = I.Floor(5, 4); [f.meta(x, y, "BikeShop", 528) for x in range(5) for y in range(4)]; f.plate(1, 1, 3, 2); return f.im


PIECES = [("Power board", lambda: row((art.panel_v2(0), 0, 0), (art.panel_v2(1), 24, 0)), 0), ("Gate", lambda: art.gate_v2(), 0), ("Gate, going up the screen", lambda: art.gate_v2(False), 0), ("Pipe", lambda: row((art.pipe_v2("h", collar=True), 0, 0), (art.pipe_v2("h"), 16, 0), (art.pipe_v2("ws"), 32, 0), (art.pipe_v2("v", valve=True), 32, 16)), 0),
          ("Gantry", None, 0), ("Arc gate (B1F)", lambda: BA.arc_v2(), 1), ("Cable trunk (B1F)", lambda: row((BA.trunk_v2("ew", "hot"), 0, 0), (BA.trunk_v2("ws", "hot"), 16, 0), (BA.trunk_v2("ew", "live"), 0, 20), (BA.trunk_v2("ws", "live"), 16, 20)), 1), ("Generator housing (B1F)", lambda: BA.housing_v2(), 1)]


if __name__ == "__main__":
    font = lambda s: ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial.ttf", s); BG, FG, DIM, GOLD = (30, 32, 42), (240, 240, 240), (160, 164, 176), (240, 208, 110)
    if "--probe" in sys.argv:                              # blocks of a vanilla set with their numbers
        sec, prim, lo, hi = sys.argv[2], sys.argv[3], int(sys.argv[4], 16), int(sys.argv[5], 16); n = hi - lo; im = Image.new("RGB", (16 * 52, (n + 15) // 16 * 64)); d = ImageDraw.Draw(im)
        for k in range(n):
            b, t, _ = I.two_layers(sec, lo + k, prim); b = b.copy(); b.paste(t, (0, 0), t); im.paste(b.resize((48, 48), 0), (k % 16 * 52, k // 16 * 64)); d.text((k % 16 * 52, k // 16 * 64 + 49), "%X" % (lo + k), fill=FG, font=font(12))
        im.save(sys.argv[6]); sys.exit()
    V = vanilla("282 283/288 289/290 291"); R = vanilla("265 266 2A4/268 269 26A"); cells = []
    for name, f, low in PIECES:
        ims = []
        for k, cap in enumerate(("now", "redrawn")):
            with third() if k else contextlib.nullcontext():
                if f: a = f(); ims.append((cap, on(a, low), measure(a.px)))
                else: ims.append((cap, slab(), ""))
        v = R if name in ("Gate", "Gantry", "Pipe", "Cable trunk (B1F)") else V; ims.append(("vanilla: the old hideout's " + ("rails" if v is R else "machine"), on(v, low), measure(v.px)))
        s = 3 if name[:3] != "Gen" else 2; cw = [max(i.width * s, 225) for _, i, _ in ims]; c = Image.new("RGB", (sum(cw) + 30, 66 + max(i.height * s for _, i, _ in ims)), (22, 24, 32)); d = ImageDraw.Draw(c); x = 6; d.text((6, 3), name, fill=GOLD, font=font(16))
        for (cap, i, m), w in zip(ims, cw): d.text((x, 24), cap, fill=FG, font=font(13)); c.paste(i.resize((i.width * s, i.height * s), 0), (x, 42)); d.text((x, 45 + i.height * s), m, fill=DIM, font=font(13)); x += w + 9
        cells.append(c)
    W = 2 * max(c.width for c in cells) + 36; pairs = [cells[i:i + 2] for i in range(0, len(cells), 2)]; im = Image.new("RGB", (W, 70 + sum(max(c.height for c in p) + 12 for p in pairs)), BG); d = ImageDraw.Draw(im); y = 66
    d.text((12, 8), "Senoko Power Plant: the indoor pieces beside vanilla Emerald's", fill=FG, font=font(22)); d.text((12, 38), "Only the outline changes. Dark edge: how much of the outline is dark, as vanilla's is. Mockup, not in the game.", fill=DIM, font=font(14))
    for p in pairs:
        for k, c in enumerate(p): im.paste(c, (12 + k * (W // 2 - 6), y))
        y += max(c.height for c in p) + 12
    im.save(OUT + "/indoor_vanilla.png"); print(im.size)
    # ---- rooms
    ROOMS = [("The Switching Station", lambda: I.station(("fans",), False), (0, 0, 39, 15)), ("The Generating Hall, upstairs", lambda: I.main2((), False), (6, 4, 42, 24)), ("The basement", lambda: I.basement(people=False), (17, 13, 45, 33))]
    shots = []
    for name, f, (x0, y0, x1, y1) in ROOMS:
        for k in (0, 1):
            with third(name == "The basement") if k else contextlib.nullcontext(): shots.append((name + (", redrawn" if k else ", now"), f().im.crop((x0 * T, y0 * T, x1 * T, y1 * T))))
    W = max(i.width for _, i in shots) * 2 + 36; im = Image.new("RGB", (W * 1, 12 + sum(shots[i][1].height + 30 for i in (0, 2, 4)) ), BG); d = ImageDraw.Draw(im); y = 6
    for i in (0, 2, 4):
        for k in (0, 1): n, q = shots[i + k]; d.text((12 + k * W // 2, y), n, fill=GOLD, font=font(14)); im.paste(q, (12 + k * W // 2, y + 20))
        y += shots[i][1].height + 30
    im.resize((im.width * 2, im.height * 2), 0).save(OUT + "/indoor_before_after.png"); print(im.size)
    if "--fit" in sys.argv:                                # B1F is the fullest set: would it go in?
        import re, repaint as P
        B = P.Map("PowerPlant_Basement_Layout", "power_plant_basement", "power_plant_basement"); places = []
        for x, y, v in re.findall(r"\{(\d+), (\d+), 0x([0-9A-F]+)", open(K.ROOT + "/src/data/power_plant_basement.h").read()): B.seen[int(x), int(y)].add(int(v, 16) & 1023)
        import basement_board as BB
        for kw in [dict(), dict(over=True)] + [dict(on=(n,)) for n in ("Timah and Faber", "Tosa Port and Moongrove", "Pinestamp", "Telok, Juran and Corral", "Changu and Bura", "Senoko")] + [dict(flip=w) for w in BB.GATES]:
            if "over" not in kw: kw["spare"] = BB.TOTAL
            a = I.basement(people=False, **kw)
            with third(True): b = I.basement(people=False, **kw)
            p, q = (types.SimpleNamespace(w=a.w * T, h=a.h * T, px=[[None] * (a.w * T) for _ in range(a.h * T)]) for _ in "ab"); u, v = a.im.load(), b.im.load()
            for y in range(p.h):
                for x in range(p.w):
                    if u[x, y] != v[x, y]: p.px[y][x], q.px[y][x] = u[x, y], v[x, y]
            places.append((p, q, 0, 0))
        strip = Image.open(K.ROOT + "/data/tilesets/primary/power_plant_basement/anim/0.png"); print("B1F:", *P.repaint(B, places, range(1, 1 + strip.width * strip.height // 64)))
