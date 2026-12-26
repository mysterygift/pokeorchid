"""Mockups for the Regidrago / Regieleki / Regigigas battle transitions, drawn the way vanilla's
B_TRANSITION_REGIROCK/REGICE/REGISTEEL draw: one 32x32 dot (graphics/battle_transitions/regis.png,
colours 10 rim, 11 ring, 12 fill of BG palette 15) placed on a 30x20 tilemap, woven in with a sine
wave on BG0HOFS while it alpha-blends over the field, then a shrinking circle to black.

Simulates PatternWeave_Blend1/Blend2/FinishAppear/CircularMask frame by frame over a render of
each Regi's own encounter spot. Writes PNGs to mockups/. Mockups only: nothing here writes data/.

run:  .venv/bin/python dev_scripts/regi_transitions/mockups.py
"""
import math, os, struct, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(HERE, "mockups")
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "z2_fixes", "art", "props"))
import ts  # noqa: E402

BT = os.path.join(ROOT, "graphics", "battle_transitions")


def q8(c):  # GBA 5-bit colour, as the game will show it
    return tuple((v >> 3) << 3 for v in c)


# ------------------------------------------------------------------ dots
def vanilla_dot():
    """the 32x32 dot from regis.png as a 2D list of palette indices (0 clear)"""
    im = Image.open(os.path.join(BT, "regis.png"))
    px = im.load()
    return [[px[8 + x, y] for x in range(32)] for y in range(32)]


def small_dot(box=24, d=22, ring=2.4):
    """a box x box dot in the vanilla dot's style: 1px rim, a ring, flat fill. For Regigigas's
    face dots, which sit too close together for the 32px dot."""
    g = [[0] * box for _ in range(box)]
    c, r = (box - 1) / 2.0, d / 2.0
    for y in range(box):
        for x in range(box):
            dist = math.hypot(x - c, y - c)
            if dist <= r:
                g[y][x] = 10 if dist > r - 1.15 else 11 if dist > r - ring else 12
    return g


DOTS = {4: vanilla_dot(), 3: small_dot(24, 22), 2: small_dot(16, 15, 2.2)}


def vanilla_map(name):
    raw = open(os.path.join(BT, name + ".bin"), "rb").read()
    e = struct.unpack("<1024H", raw)
    pts = []
    for r in range(20):
        for c in range(30):
            if e[r * 32 + c] & 0x3FF == 1:
                pts.append((c, r))
    return pts


def vanilla_pal(name):
    lines = open(os.path.join(BT, name + ".pal")).read().split()
    cols = [tuple(int(v) for v in lines[3 + 3 * i: 6 + 3 * i]) for i in range(16)]
    return cols[10], cols[11], cols[12]


# ------------------------------------------------------------------ designs
# Each design: dots = [(tile x, tile y, size, (rim, ring, fill))]; size 4 = vanilla 32px dot, 3 = 24px.
def ramp(fill, k1=0.75, k2=0.5):
    """vanilla's dot ramp: ring ~3/4 and rim ~1/2 of the fill (Regirock 230,156,0 / 156,98,0 / 74,49,0)"""
    return (q8(tuple(int(v * k2) for v in fill)), q8(tuple(int(v * k1) for v in fill)), q8(fill))


def fit(points, size, box=(0, 0, 30, 20), sx=None, sy=None):
    """scale sprite-pixel dot centres onto the tile grid, centred, keeping their offsets"""
    xs, ys = [p[0] for p in points], [p[1] for p in points]
    mx, my = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
    bx0, by0, bw, bh = box
    sx = sx or (bw - size - 2) / max(1, max(xs) - min(xs))
    sy = sy or (bh - size - 2) / max(1, max(ys) - min(ys))
    out = []
    for x, y in points:
        tx = round(bx0 + bw / 2 + (x - mx) * sx - size / 2)
        ty = round(by0 + bh / 2 + (y - my) * sy - size / 2)
        out.append((tx, ty))
    return out


# sprite dot centres, read off graphics/pokemon/*/front.png / anim_front.png (frame 1)
DRAGO_SPRITE = [(22, 33), (29, 34), (25, 35), (22, 37), (28, 38), (25, 39), (26, 42)]
ELEKI_SPRITE = [(16.5, 22.5), (20.5, 24.5), (25.5, 24.5), (29.5, 21.5), (28.5, 28.5), (16.5, 29.5)]
GIGAS_FACE = [(29.0, 7.5), (31.5, 9.5), (27.5, 13.5), (28.5, 17.5), (29.5, 21.5), (29.5, 26.5)]
GIGAS_GEMS = [(23, 20), (39, 20), (22, 26.5), (38.5, 25.5), (23.5, 33), (37.5, 32)]

# sprite colours (normal.pal)
DRAGO = {"light": (112, 216, 240), "main": (16, 152, 224), "dark": (32, 96, 200)}
ELEKI = {"cream": (248, 248, 192), "pink": (248, 152, 192), "gold": (208, 168, 8)}
GIGAS = {"gold": (248, 216, 88), "tan": (200, 152, 80), "brown": (120, 96, 32), "slate": (56, 72, 88),
         "red": (232, 64, 40), "teal": (88, 200, 248), "grey": (104, 120, 136), "lilac": (168, 168, 200),
         "white": (216, 200, 216)}


SHIFT, DESIGNS = {}, {}


def designs():
    D = {}
    # ---- Regidrago: seven blue dots on its red core, two sagging rows of three and one below
    v1 = q8(DRAGO["dark"]), q8(DRAGO["main"]), q8(DRAGO["light"])
    D["regidrago_v1"] = [(x, y, 4, v1) for x, y in fit(DRAGO_SPRITE, 4, sx=2.6, sy=1.75)]
    v2 = ramp(DRAGO["main"])
    D["regidrago_v2"] = [(x, y, 4, v2) for x, y in
                         [(6, 2), (13, 3), (20, 2), (6, 8), (13, 9), (20, 8), (13, 15)]]
    # ---- Regieleki: six pink dots on its yellow core, an hourglass: outer pairs, inner pair between
    v1 = q8(ELEKI["gold"]), q8(ELEKI["pink"]), q8(ELEKI["cream"])
    D["regieleki_v1"] = [(x, y, 4, v1) for x, y in fit(ELEKI_SPRITE, 4, sx=1.75, sy=2.0)]
    v2 = ramp(ELEKI["pink"], 0.8, 0.58)
    D["regieleki_v2"] = [(x, y, 4, v2) for x, y in
                         [(3, 2), (23, 2), (9, 8), (17, 8), (3, 14), (23, 14)]]
    # ---- Regigigas A: the dark dots down its yellow face, top pair then a column
    v1 = q8(GIGAS["brown"]), q8(GIGAS["tan"]), q8(GIGAS["gold"])
    D["regigigas_a_v1"] = [(x, y, 3, v1) for x, y in fit(GIGAS_FACE, 3, sx=2.2, sy=0.9)]
    v2 = ramp(GIGAS["gold"], 0.8, 0.5)
    D["regigigas_a_v2"] = [(x, y, 3, v2) for x, y in
                           [(10, 1), (17, 2), (12, 5), (13, 9), (14, 13), (15, 17)]]
    # ---- Regigigas B: its six gems, red over teal over grey, two columns
    def gem(name, v):
        if v == 1:
            return q8(GIGAS["lilac"]), q8(GIGAS[name]), q8(GIGAS[name])
        return ramp({"red": GIGAS["red"], "teal": GIGAS["teal"], "grey": (160, 168, 192)}[name])
    order = ["red", "red", "teal", "teal", "grey", "grey"]
    D["regigigas_b_v1"] = [(x, y, 4, gem(order[i], 1)) for i, (x, y) in
                           enumerate(fit(GIGAS_GEMS, 4, sx=1.0, sy=1.2))]
    D["regigigas_b_v2"] = [(x, y, 4, gem(order[i], 2)) for i, (x, y) in
                           enumerate([(7, 2), (19, 2), (7, 8), (19, 8), (7, 14), (19, 14)])]
    # ---- Regigigas, the owner's pattern (25 Dec picture of its face plate): a diamond of four black
    # dots, then three grey dots down the middle. Image spacing (px): top->sides 8, top->bottom 16,
    # bottom->grey 12, grey pitch 12, sides +-12; at 1/4 tile per px that is 2, 4, 3, 3 and 3 tiles.
    black1 = q8((56, 72, 88)), q8((40, 40, 48)), q8((24, 24, 32))
    grey1 = q8((56, 72, 88)), q8((88, 104, 120)), q8((104, 120, 136))
    black2 = q8(GIGAS["brown"]), q8((40, 40, 48)), q8((24, 24, 32))
    grey2 = q8(GIGAS["brown"]), q8((104, 120, 136)), q8((136, 144, 160))
    def gigas(cx, size, b, g):
        pts = [(cx, 2), (cx - 3, 4), (cx + 3, 4), (cx, 6), (cx, 9), (cx, 12), (cx, 15)]
        return [(x, y, size, b if i < 4 else g) for i, (x, y) in enumerate(pts)]
    D["regigigas_v1"] = gigas(13, 3, black1, grey1)   # 24px dots, 4px left of centre (3-tile dot)
    # V2: 24px dots, gold rim from the face plate, and the whole pattern 4px right so it is centred on
    # the screen (installing that needs its own tiles cut from the picture, not regis.png's grid)
    D["regigigas_v2"] = gigas(13, 3, black2, grey2)
    SHIFT["regigigas_v2"] = 4
    # 26 Dec, owner: "make regi dots green". Greens from its moss (normal.pal 7 and 6), same pattern,
    # centred. G1: all seven one moss green on vanilla's ramp. G2: the diamond deep green and the
    # three below a lighter green, keeping the owner's two tones.
    moss = q8((32, 80, 48)), q8((48, 120, 72)), q8((72, 160, 96))
    light = q8((32, 80, 48)), q8((72, 160, 96)), q8((128, 208, 120))
    D["regigigas_green_v1"] = gigas(13, 3, moss, moss)
    D["regigigas_green_v2"] = gigas(13, 3, moss, light)
    SHIFT["regigigas_green_v1"] = SHIFT["regigigas_green_v2"] = 4
    # ---- vanilla, for comparison
    for n in ("regirock", "regice", "registeel"):
        p = q8(vanilla_pal(n)[0]), q8(vanilla_pal(n)[1]), q8(vanilla_pal(n)[2])
        D[n] = [(x, y, 4, p) for x, y in vanilla_map(n)]
    return D


def overlaps(dots):
    for i, a in enumerate(dots):
        for b in dots[i + 1:]:
            if a[0] < b[0] + b[2] and b[0] < a[0] + a[2] and a[1] < b[1] + b[2] and b[1] < a[1] + a[2]:
                return (a[:2], b[:2])
    return None


def bg0(dots, shift=0):
    """the BG0 layer: 240x160 RGBA"""
    im = Image.new("RGBA", (256, 160), (0, 0, 0, 0))
    px = im.load()
    for tx, ty, size, cols in dots:
        g = DOTS[size]
        for y, row in enumerate(g):
            for x, v in enumerate(row):
                X, Y = tx * 8 + x + shift, ty * 8 + y
                if v and 0 <= X < 256 and 0 <= Y < 160:
                    px[X, Y] = cols[v - 10] + (255,)
    return im


# ------------------------------------------------------------------ the field behind it
SPOTS = {
    "regidrago": ("LAYOUT_MT_DRAKE_SUMMIT", 8, 8, "regidrago"),
    "regieleki": ("LAYOUT_GAVANI_PATH", 8, 8, "regieleki"),
    "regigigas": ("LAYOUT_TIKSI_TEMPLE_HALL", 12, 4, "regigigas"),
}


def field(key):
    lid, rx, ry, sp = SPOTS[key]
    lay = ts.layout(lid)
    px_, py_ = rx, ry + (2 if sp == "regigigas" else 1)
    img = ts.render_map(lay, px_ - 7, py_ - 4, 15, 10).convert("RGBA")
    ow = Image.open(os.path.join(ROOT, "graphics/pokemon", sp, "overworld.png"))
    pal = ts.load_pal(os.path.join("graphics/pokemon", sp, "overworld_normal.pal"))
    fw = ow.height
    spr = Image.new("RGBA", (fw, fw), (0, 0, 0, 0))
    o, p = spr.load(), ow.load()
    for y in range(fw):
        for x in range(fw):
            i = p[x, y] & 15
            if i:
                o[x, y] = pal[i] + (255,)
    sx = (rx - (px_ - 7)) * 16 + 8 - fw // 2
    sy = (ry - (py_ - 4)) * 16 + 16 - fw
    img.alpha_composite(spr, (sx, sy))
    pl = ts.sprite(frame=1)
    img.alpha_composite(pl, (7 * 16, 4 * 16 + 16 - pl.height))
    return img.convert("RGB")


# ------------------------------------------------------------------ the transition, frame by frame
def sin(i, amp):
    return int(round(256 * math.sin(2 * math.pi * (i & 0xFF) / 256))) * amp >> 8


def frames(dots, back, want=None):
    """yield (frame no, 240x160 RGB) for the whole PatternWeave run"""
    layer = bg0(dots, next((SHIFT[k] for k, v in DESIGNS.items() if v is dots and k in SHIFT), 0))
    L = layer.load()
    B = back.load()
    eva, evb, delay, sinidx, amp = 0, 16, 0, 0, 0x4000
    state, radius, rdelta, n = 0, 160, 256, 0
    while True:
        n += 1
        if state in (0, 1, 2):
            if state == 0:
                if delay == 0 or (delay := delay - 1) == 0:
                    eva += 1
                    delay = 2
                if eva > 15:
                    state = 1
            elif state == 1:
                if delay == 0 or (delay := delay - 1) == 0:
                    evb -= 1
                    delay = 2
                if evb == 0:
                    state = 2
            sinidx += 8
            amp -= 256
            if state == 2 and amp <= 0:
                state = 3
        elif state == 3:
            if rdelta < (4 << 8):
                rdelta += 128
            radius = max(0, radius - (rdelta >> 8))
        if want is not None and n not in want:
            if state == 3 and radius == 0:
                return
            continue
        out = Image.new("RGB", (240, 160))
        O = out.load()
        for y in range(160):
            hofs = sin(sinidx + y * 132, max(amp, 0) >> 8) if state < 3 else 0
            if state == 3:
                dy = abs(y - 80)
                half = int(math.sqrt(max(0, radius * radius - dy * dy))) if dy <= radius else -1
            for x in range(240):
                if state == 3 and not (half >= 0 and abs(x - 120) <= half):
                    continue  # outside WIN0: black
                c = L[(x + hofs) % 256, y]
                b = B[x, y]
                if c[3]:
                    a, bb = min(eva, 16), min(evb, 16)
                    O[x, y] = tuple(min(255, (c[i] * a + b[i] * bb) >> 4) for i in range(3))
                else:
                    O[x, y] = b
        yield n, out
        if state == 3 and radius == 0:
            return


# ------------------------------------------------------------------ sheets
FONT = None


def font(sz=12):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, sz)
    return ImageFont.load_default()


def label(img, text, sz=14, pad=6, fill=(30, 30, 30), bgc=(240, 238, 232)):
    f = font(sz)
    w = img.width
    h = sz + pad * 2
    out = Image.new("RGB", (w, img.height + h), bgc)
    ImageDraw.Draw(out).text((pad, pad - 1), text, fill=fill, font=f)
    out.paste(img, (0, h))
    return out


def grid(cells, cols, gap=10, bgc=(240, 238, 232)):
    rows = [cells[i:i + cols] for i in range(0, len(cells), cols)]
    W = max(sum(c.width for c in r) + gap * (len(r) + 1) for r in rows)
    H = sum(max(c.height for c in r) for r in rows) + gap * (len(rows) + 1)
    out = Image.new("RGB", (W, H), bgc)
    y = gap
    for r in rows:
        x = gap
        for c in r:
            out.paste(c, (x, y))
            x += c.width + gap
        y += max(c.height for c in r) + gap
    return out


def swatch(cols, size=18):
    im = Image.new("RGB", (size * len(cols) + 2 * (len(cols) - 1), size), (240, 238, 232))
    d = ImageDraw.Draw(im)
    for i, c in enumerate(cols):
        d.rectangle([i * (size + 2), 0, i * (size + 2) + size - 1, size - 1], fill=c)
    return im


def sprite_card(sp, scale=2):
    f = "anim_front.png" if os.path.exists(os.path.join(ROOT, "graphics/pokemon", sp, "anim_front.png")) else "front.png"
    im = Image.open(os.path.join(ROOT, "graphics/pokemon", sp, f)).convert("RGBA")
    im = im.crop((0, 0, 64, 64))
    bg = Image.new("RGBA", im.size, (152, 208, 160, 255))
    bg.alpha_composite(im)
    return bg.convert("RGB").resize((64 * scale, 64 * scale), Image.NEAREST)


def final_and_strip(dots, back, picks=(10, 26, 44, 64, 80, 90)):
    got, final = {}, None
    for n, f in frames(dots, back, set(picks) | {64}):
        if n in picks:
            got[n] = f
        if n == 64:
            final = f
    return final, [got[p] for p in picks if p in got]


def main():
    os.makedirs(OUT, exist_ok=True)
    D = designs()
    DESIGNS.update(D)
    for k, v in D.items():
        bad = overlaps(v)
        if bad:
            print("OVERLAP", k, bad)
        print(k, [(x, y) for x, y, *_ in v])
    vanilla = ["regirock", "regice", "registeel"]
    groups = {
        "regidrago": ["regidrago_v1", "regidrago_v2"],
        "regieleki": ["regieleki_v1", "regieleki_v2"],
        "regigigas": ["regigigas_green_v1", "regigigas_green_v2", "regigigas_v2"],
    }
    names = {
        "regidrago_v1": "V1  dots where the sprite has them, the sprite's three blues",
        "regidrago_v2": "V2  even rows, middle dots drop a tile, vanilla's ramp on its blue",
        "regieleki_v1": "V1  dots where the sprite has them, cream fill, pink ring, gold rim",
        "regieleki_v2": "V2  even hourglass on vanilla's grid, pink with vanilla's ramp",
        "regigigas_green_v1": "Green V1  all seven its moss green, vanilla's ramp, centred",
        "regigigas_green_v2": "Green V2  diamond deep green, three below lighter green, centred",
        "regigigas_v1": "V1  your pattern: 4 black, 3 grey, 24px dots, slate",
        "regigigas_v2": "Earlier V2 (black and grey), for comparison",
        "regigigas_a_v1": "A V1  face dots as drawn (24px dots), its gold",
        "regigigas_a_v2": "A V2  same, evened out down the screen",
        "regigigas_b_v1": "B V1  its six gems where the sprite has them, lilac casing",
        "regigigas_b_v2": "B V2  gems on vanilla's grid, red / teal / grey ramps",
        "regirock": "vanilla Regirock", "regice": "vanilla Regice", "registeel": "vanilla Registeel",
    }
    overview = []
    for sp, keys in groups.items():
        back = field(sp)
        back.save(os.path.join(OUT, f"{sp}_field.png"))
        cards = []
        for k in keys:
            final, strip = final_and_strip(D[k], back)
            final.save(os.path.join(OUT, f"{k}_frame.png"))
            s = grid([label(f, f"f{p}", 11) for f, p in zip(strip, (10, 26, 44, 64, 80, 90))], 6, 4)
            s.save(os.path.join(OUT, f"{k}_strip.png"))
            pal = sorted({c for d in D[k] for c in d[3]}, key=lambda c: sum(c))
            card = label(final.resize((480, 320), Image.NEAREST), names[k])
            sw = swatch(pal)
            card2 = Image.new("RGB", (card.width, card.height + sw.height + 6), (240, 238, 232))
            card2.paste(card, (0, 0))
            card2.paste(sw, (6, card.height + 3))
            cards.append(card2)
            cards.append(label(s, f"{k}: frames 10, 26, 44 (weaving in), 64 (settled), 80, 90 (circle closing)", 12))
            overview.append(label(final, names[k].split("  ")[0] + " " + sp, 11))
        vcards = [label(next(f for n, f in frames(D[v], back, {64})), names[v], 11) for v in vanilla]
        head = grid([label(sprite_card(sp), sp + " sprite", 12)] + vcards, 4, 8)
        sheet = grid([head] + cards, 1, 10)
        sheet.save(os.path.join(OUT, f"{sp}_sheet.png"))
        print("wrote", f"{sp}_sheet.png", sheet.size)
    back = field("regidrago")
    for v in vanilla:
        overview.append(label(next(f for n, f in frames(D[v], back, {64})), names[v], 11))
    grid(overview, 4, 8).save(os.path.join(OUT, "overview.png"))
    print("wrote overview.png")


if __name__ == "__main__":
    main()
