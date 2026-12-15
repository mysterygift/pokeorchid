"""Bura City Gym (Maria, cats): round 1 mockups -> mockups/*.png

Shell from the Slateport Pokémon Fan Club (gTileset_PokemonFanClub over gTileset_Building): panelled wall, Poké Ball lino,
coral carpet, plants. New art from cats.py: cat trees, scratching posts, bridges, the gachapon, Maria's giant cat bed.

  A  "Cat café"      one hall; cats cross a bridge over your head; gachapon in the middle
  B  "The high road" you walk the bridges yourself: six raised decks, one Pokéfan on each
  C  "Cats in the way" scratching-post fences with a big cat asleep in each gap
"""
import os

from PIL import Image, ImageDraw, ImageFont

import cats as K

OUT = os.path.join(K.HERE, "mockups")
PICS = os.path.join(K.ROOT, "graphics", "object_events", "pics", "people")
CLUB = K.tsio.Pair("primary/building", "secondary/pokemon_fan_club")
BG, FG, DIM = (34, 38, 48), (240, 240, 240), (176, 184, 200)
PLAYER, FAN, GUIDE = "brendan/walking", "pokefan_f", "gym_guy"
MARIA = os.path.join(K.HERE, "maria", "overworld")                          # her own colours: maria.py


# ------------------------------------------------------------------ shell
def shell(w, h, pillars=(), posters=(), plants=()):
    g = [[0x201 + (x + y) % 2 for x in range(w)] for y in range(h)]
    for x in range(w):
        g[0][x] = 0x211 + x % 2
        g[1][x] = 0x21D
        g[2][x] = 0x221 + x % 2
    for x in pillars:
        g[0][x], g[1][x] = 0x214, 0x21C
    for x in posters:
        g[1][x], g[1][x + 1] = 0x219, 0x21A
    for x in plants:
        g[1][x], g[2][x] = 0x244, 0x24D
    for y in range(3, h):
        g[y][0] = 0x204
    return g


def carpet(g, x0, y0, x1, y1):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            r = 0x228 if y == y0 else 0x238 if y == y1 else 0x230
            g[y][x] = r + (0 if x == x0 else 2 if x == x1 else 1)
    g[y1][x1] = -0x238                                                      # the club's own corner has a sofa's shadow on it


def render(g):
    im = Image.new("RGB", (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, m in enumerate(r):
            if m >= 0:
                CLUB.render_meta(im, m, x * 16, y * 16)
            else:                                                           # -id: the same cell flipped left to right
                t = Image.new("RGB", (16, 16))
                CLUB.render_meta(t, -m, 0, 0)
                im.paste(t.transpose(0), (x * 16, y * 16))
    return im


def door_mat(im, x):
    CLUB.render_meta(im, 6, x * 16 - 8, im.height - 16)
    CLUB.render_meta(im, 7, x * 16 + 8, im.height - 16)


def shades():
    """the club's own shaded floor: pair up the lit and shaded cells, pixel by pixel"""
    out = {}
    for lit, dark in ((0x201, 0x221), (0x202, 0x222), (0x231, 0x237)):
        a, b = Image.new("RGB", (16, 16)), Image.new("RGB", (16, 16))
        CLUB.render_meta(a, lit, 0, 0), CLUB.render_meta(b, dark, 0, 0)
        for y in range(16):
            for x in range(16):
                p, q = a.getpixel((x, y)), b.getpixel((x, y))
                if p != q and sum(q) < sum(p):
                    out.setdefault(p, {}).setdefault(q, 0)
                    out[p][q] += 1
    return {p: max(q, key=q.get) for p, q in out.items()}


SHADE = shades()
RUG = K.CORAL[1]
LAST = {}                                                                   # the layers of the last room drawn, for report()


# ------------------------------------------------------------------ people and cats
def person(img, who, x, y, face):
    im = Image.open(os.path.join(PICS, who + ".png"))
    k = {"down": 0, "up": 1, "left": 2, "right": 2}[face]
    f = im.crop((k * 16, 0, k * 16 + 16, 32))
    mask = Image.frombytes("L", f.size, bytes(255 if v else 0 for v in f.tobytes()))
    f = f.convert("RGB")
    if face == "right":
        f, mask = f.transpose(0), mask.transpose(0)
    img.paste(f, (x * 16, y * 16 - 16), mask)


def cat(img, who, x, y, face="down"):
    """a follower sprite on cell (x, y), as the game would place it"""
    d = os.path.join(K.ROOT, "graphics", "pokemon", who)
    im = Image.open(os.path.join(d, "overworld.png"))
    pal = K.tsio.load_pal(os.path.join(d, "overworld_normal.pal"))
    k = {"down": 0, "up": 2, "left": 4, "right": 4}[face]
    px, f = im.load(), Image.new("RGBA", (32, 32))
    for j in range(32):
        for i in range(32):
            v = px[k * 32 + i, j] & 15
            if v:
                f.putpixel((i, j), pal[v] + (255,))
    if face == "right":
        f = f.transpose(0)
    img.paste(f.convert("RGB"), (x * 16 - 8, y * 16 - 16), f.getchannel("A"))


def compose(im, back, front, folk, below=(), above=(), plain=False):
    """floor, shade, furniture, people and cats on the ground, whatever hangs over them, then cats up on things"""
    px = im.load()
    want = {p for p in back.shadow | front.shadow if 0 <= p[0] < im.width and 0 <= p[1] < im.height}
    tiles = {}
    for x, y in want:
        tiles.setdefault((x // 8, y // 8), []).append((x, y))
    for (tx, ty), cells in tiles.items():                                   # patterned lino is shaded a whole tile at a time, as the club
        if not plain and px[tx * 8 + 4, ty * 8 + 4] != RUG:                               # does it (part-shaded swirls cost a tile each); carpet to the pixel
            cells = [(tx * 8 + i, ty * 8 + j) for i in range(8) for j in range(8)] if len(cells) > 30 else []
        for x, y in cells:
            px[x, y] = SHADE.get(px[x, y], px[x, y])
    LAST.update(floor=im.copy(), back=back.im, front=front.im, things=[(f[1], f[2]) for f in list(folk) + list(below) + list(above)])
    out = im.convert("RGBA")
    out.alpha_composite(back.im)
    out = out.convert("RGB")
    for kind, f in sorted([("p", f) for f in folk] + [("c", c) for c in below], key=lambda f: f[1][2]):
        (person if kind == "p" else cat)(out, *f)
    out = out.convert("RGBA")
    out.alpha_composite(front.im)
    out = out.convert("RGB")
    for c in sorted(above, key=lambda c: c[2]):
        (cat if os.path.isdir(os.path.join(K.ROOT, "graphics", "pokemon", c[0])) else person)(out, *c)
    return out


# ------------------------------------------------------------------ A: cat café
def option_a(player=(7, 20, "up"), maria=(7, 4, "down")):
    w, h = 15, 21
    g = shell(w, h, pillars=(3, 11), posters=(6,))
    carpet(g, 4, 10, 10, 17)
    im = render(g)
    door_mat(im, 7)
    b, f = K.Layer(*im.size), K.Layer(*im.size)
    for c in (0, 12):
        K.shelf(b, c + (0 if c == 0 else 1), 26)
    K.cat_bed(b, f, 2, 3, 12, 8)
    K.tree_tall(b, 0, 13, flip=False)
    K.tree_tall(b, 12, 13, flip=True, a=K.GREEN, b=K.PINK)
    K.tree_tall(b, 0, 18, flip=False, a=K.GREEN, b=K.PINK)
    K.tree_tall(b, 12, 18, flip=True)
    K.bridge(f, 3 * 16 + 4, 12 * 16 - 5, 18 * 16 + 2, 42)
    K.gachapon(b, 7, 13)
    K.scratch_post(b, 1, 9, K.GREEN)
    K.scratch_post(b, 13, 9, K.GREEN)
    K.bowl(b, 5, 16)
    K.yarn(b, 9, 15)
    fans = [(FAN, 4, 10, "right"), (FAN, 10, 10, "left"), (FAN, 4, 14, "right"), (FAN, 10, 14, "left"),
            (FAN, 4, 18, "down"), (FAN, 10, 18, "down")]
    return compose(im, b, f, fans + [(MARIA, *maria), (PLAYER, *player), (GUIDE, 9, 19, "down")],
                   [],
                   [("meowth", 0, 1, "down"), ("glameow", 13, 1, "down"), ("persian", 2, 10, "right"), ("espurr", 12, 10, "down"),
                    ("delcatty", 2, 15, "right"), ("shinx", 7, 15, "right"), ("sprigatito", 12, 15, "down")])


# ------------------------------------------------------------------ B: the high road
def option_b(player=(9, 21, "up"), route=False):
    w, h = 19, 22
    g = shell(w, h, pillars=(4, 14), posters=(8,))
    carpet(g, 6, 12, 12, 18)
    im = render(g)
    door_mat(im, 9)
    b, f = K.Layer(*im.size), K.Layer(*im.size)
    K.cat_bed(b, f, 5, 3, 13, 8)
    K.gachapon(b, 9, 16)
    decks = [(0, 5, 3, 6), (0, 10, 4, 11), (0, 15, 4, 16), (15, 5, 18, 6), (14, 10, 18, 11), (14, 15, 18, 16)]
    for i, d in enumerate(decks):
        K.platform(b, *d, plush=K.GREEN if i in (0, 2, 4) else K.PINK)
    for c in (2, 16):
        K.deck_v(b, c, 7, 9)
        K.deck_v(b, c, 12, 14)
    K.deck_h(f, 5, 13, 10)
    K.ramp(b, 3, 17, 2, K.GREEN)
    K.ramp(b, 15, 17, 2, K.PINK)
    K.tree_small(b, 0, 20, K.PINK, K.GREEN)
    K.tree_small(b, 17, 20, K.GREEN, K.PINK, flip=True)
    K.scratch_post(b, 0, 10, K.PINK)
    K.scratch_post(b, 18, 10, K.GREEN)
    K.yarn(b, 7, 18)
    K.bowl(b, 11, 18)
    up = [(FAN, 1, 5, "down"), (FAN, 3, 10, "down"), (FAN, 1, 15, "right"), (FAN, 17, 5, "down"), (FAN, 15, 10, "down"), (FAN, 17, 15, "left"),
          ("skitty", 2, 5, "down"), ("meowth", 18, 6, "left"), ("espurr", 1, 11, "down"), ("persian", 17, 11, "left"), ("glameow", 2, 16, "right"),
          ("liepard", 9, 10, "right")]
    out = compose(im, b, f, [(MARIA, 9, 4, "down"), (GUIDE, 10, 21, "down")], [], up + [(PLAYER, *player)])
    if route:
        d = ImageDraw.Draw(out)
        for pts, col in (([(9, 20), (9, 19), (3, 19), (3, 16), (2, 16), (2, 6)], (255, 238, 90)), ([(2, 11), (16, 11)], (255, 238, 90)),
                         ([(16, 6), (16, 16), (15, 16), (15, 19), (9, 19)], (255, 238, 90)), ([(9, 18), (7, 17), (7, 9), (9, 9), (9, 6)], (120, 220, 255))):
            d.line([(x * 16 + 8, y * 16 + 4) for x, y in pts], fill=col, width=2)
    return out


# ------------------------------------------------------------------ C: cats in the way
def option_c(player=(7, 27, "up"), done=0):
    w, h = 15, 28
    g = shell(w, h, pillars=(3, 11), posters=(6,))
    carpet(g, 4, 10, 10, 14)
    im = render(g)
    door_mat(im, 7)
    b, f = K.Layer(*im.size), K.Layer(*im.size)
    K.cat_bed(b, f, 2, 3, 12, 8)
    K.gachapon(b, 7, 13)
    cats_ = []
    for i, (row, gap, who) in enumerate([(24, 3, "purugly"), (20, 11, "persian"), (16, 3, "liepard")]):
        for c in range(w):
            if c != gap:
                K.scratch_post(b, c, row, (K.PINK, K.GREEN)[(c + i) % 2])
        cats_.append((who, gap, row, "down") if done <= i else (who, gap + 1, row + 2, "left"))
    K.tree_tall(b, 0, 13, K.PINK, K.GREEN)
    K.tree_tall(b, 12, 13, K.GREEN, K.PINK, flip=True)
    K.yarn(b, 7, 22)
    K.bowl(b, 12, 18)
    fans = [(FAN, 5, 26, "left"), (FAN, 11, 26, "left"), (FAN, 9, 22, "right"), (FAN, 4, 22, "right"), (FAN, 5, 18, "left"), (FAN, 10, 18, "left")]
    return compose(im, b, f, fans + [(MARIA, 7, 4, "down"), (PLAYER, *player), (GUIDE, 9, 27, "down")], cats_ + [("skitty", 1, 22, "right")],
                   [("espurr", 2, 10, "down"), ("glameow", 12, 10, "down")])


# ------------------------------------------------------------------ sheets
def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def sheet(name, title, sub, panels, z, notes=()):
    pad, top = 16, 74
    w = max(sum(p.width * z for _, p in panels) + pad * (len(panels) + 1), 900)
    h = max(p.height * z for _, p in panels)
    im = Image.new("RGB", (w, top + 30 + h + pad + 22 * len(notes)), BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 10), title, font=font(26), fill=FG)
    d.text((pad, 44), sub, font=font(16), fill=DIM)
    x = pad
    for cap, p in panels:
        d.text((x, top + 4), cap, font=font(17), fill=FG)
        im.paste(p.resize((p.width * z, p.height * z), Image.NEAREST), (x, top + 30))
        x += p.width * z + pad
    for i, n in enumerate(notes):
        d.text((pad, top + 30 + h + pad + 22 * i), n, font=font(16), fill=DIM)
    im.save(os.path.join(OUT, name))


SWAP = {**dict(zip(K.PINK, K.GREEN)), **dict(zip(K.GREEN, K.PINK))}        # pink and green trade places in a second palette


def key(t):
    """one tile, whichever way round it is flipped and whichever of the two plush colours comes first"""
    vs = [t.transpose(0), t.transpose(1), t.transpose(0).transpose(1), t]
    raw = t.tobytes()
    sw = Image.frombytes("RGBA", (8, 8), b"".join(bytes(SWAP.get(tuple(raw[i:i + 3]), tuple(raw[i:i + 3])) + (raw[i + 3],)) for i in range(0, 256, 4)))
    vs += [sw, sw.transpose(0), sw.transpose(1), sw.transpose(0).transpose(1)]
    return min(v.tobytes() for v in vs)


def tiles_of(im, hidden=None):
    """unique 8x8 tiles and their colours; hidden: a layer whose fully opaque tiles cover this one"""
    out = {}
    im = im.convert("RGBA")
    for y in range(0, im.height, 8):
        for x in range(0, im.width, 8):
            t = im.crop((x, y, x + 8, y + 8))
            raw = t.tobytes()
            if not any(raw[3::4]) or hidden and min(hidden.crop((x, y, x + 8, y + 8)).tobytes()[3::4]) == 255:
                continue
            out[key(t)] = {tuple(raw[i:i + 3]) for i in range(0, 256, 4) if raw[i + 3]}
    return out


PAL_CATS = {K.INK, *K.SISAL, *K.PINK, *K.GREEN, *K.WHITE}
PAL_MACHINE = {K.INK, *K.GOLD, *K.WHITE, *K.GLASS, *K.CORAL, *K.BLUE}


def report(name, fn):
    """tile budget, palette clashes and how many people and cats the game would have to load at once (its limit is 16)"""
    fn()
    art = {**tiles_of(LAST["back"]), **tiles_of(LAST["front"])}
    clash = [c for c in art.values() if not (c <= PAL_CATS or c <= PAL_MACHINE)]
    floor = tiles_of(LAST["floor"], LAST["back"])
    h = LAST["floor"].height // 16
    most = max(sum(1 for x, y in LAST["things"] if top <= y <= top + 16) for top in range(-7, h)) + 2    # + the follower and a spare
    line = "Cost of %s: %d of 512 tiles, 6 of 13 palettes, %s. People and cats loaded at once: %d at most (the game's limit is 16)." \
           % (name, len(art) + len(floor), "no colour clashes" if not clash else "%d COLOUR CLASHES" % len(clash), most)
    print(line, [PAL_CATS | PAL_MACHINE >= c for c in clash][:5])
    return line


# ------------------------------------------------------------------ the new pieces on their own
def pieces():
    im = render([[0x201 + (x + y) % 2 for x in range(24)] for y in range(12)])
    b, f = K.Layer(*im.size), K.Layer(*im.size)
    K.scratch_post(b, 1, 4)
    K.tree_small(b, 3, 4)
    K.tree_tall(b, 6, 4)
    K.tree_tall(b, 12, 4, K.GREEN, K.PINK, flip=True)
    K.bridge(f, 8 * 16 + 12, 12 * 16 + 4, 4 * 16 + 2, 42)
    K.gachapon(b, 17, 4)
    K.bowl(b, 20, 4)
    K.yarn(b, 21, 4)
    K.cat_bed(b, f, 0, 6, 10, 11)
    K.platform(b, 12, 6, 15, 7)
    K.deck_h(b, 16, 18, 6)
    K.platform(b, 19, 6, 22, 7, plush=K.PINK)
    K.ramp(b, 13, 8)
    return compose(im, b, f, [(PLAYER, 19, 4, "left"), (MARIA, 5, 8, "down")], [], [("shinx", 10, 1, "right"), ("espurr", 8, 1, "down"), ("glameow", 17, 6, "right")])


# ------------------------------------------------------------------ how it plays, at game scale
def textbox(im, lines):
    d = ImageDraw.Draw(im)
    f, (w, h) = font(11), im.size
    d.rectangle((2, h - 42, w - 3, h - 3), fill=(65, 74, 106))
    d.rectangle((3, h - 41, w - 4, h - 4), fill=(189, 205, 230))
    d.rectangle((5, h - 39, w - 6, h - 6), fill=(255, 255, 255))
    for i, s in enumerate(lines):
        d.text((10, h - 37 + i * 15), s, font=f, fill=(98, 98, 123))
    return im


ICON_PALS = [K.tsio.load_pal(os.path.join(K.ROOT, "graphics", "pokemon", "icon_palettes", "pal%d.pal" % i)) for i in range(6)
             if os.path.exists(os.path.join(K.ROOT, "graphics", "pokemon", "icon_palettes", "pal%d.pal" % i))]


def icon(folder):
    im = Image.open(os.path.join(K.ROOT, "graphics", "pokemon", folder, "icon.png")).crop((0, 0, 32, 32))
    mask = Image.frombytes("L", im.size, bytes(255 if v & 15 else 0 for v in im.tobytes())) if im.mode == "P" else None
    return im.convert("RGB"), mask


def playthrough():
    def view(im, x, y):
        return im.crop((x, y, x + 240, y + 160))
    one = view(option_a((5, 14, "left")), 0, 136)
    two = view(option_a((7, 14, "up")), 0, 152)
    three = two.copy()
    d = ImageDraw.Draw(three)
    d.rectangle((96, 34, 143, 81), fill=(65, 74, 106)), d.rectangle((98, 36, 141, 79), fill=(255, 255, 255))
    ic, m = icon("liepard")
    three.paste(ic, (104, 42), m)
    four = view(option_a((7, 7, "up")), 0, 16)
    return [("1. Beat a Pokéfan, get a coin", textbox(one, ["{PLAYER} got a Purrchi-coin!", "(1 coin, 0 capsules)"])),
            ("2. Put it in the machine", textbox(two, ["The Gachapon. Put in a Purrchi-coin?"])),
            ("3. Out comes a cat", textbox(three, ["Clunk! The capsule held Liepard!", "(5 more to fill your team.)"])),
            ("4. Six cats: Maria lets you in", textbox(four, ["Maria: I'll look after your Pokémon.", "Now, my darlings against yours!"]))]


def pool_sheet():
    import pool
    assert not pool.check(), pool.check()
    name = lambda s: s.replace("_", " ").title().replace("U Turn", "U-turn").replace("Will O Wisp", "Will-O-Wisp")
    cw, ch, pad = 470, 104, 16
    im = Image.new("RGB", (pad + 4 * (cw + 8) + 8, 74 + 4 * (ch + 8) + pad), BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 10), "The gachapon pool: 16 cats, all Lv 25 (proposal)", font=font(26), fill=FG)
    d.text((pad, 44), "Six draws from 16, no repeats. 31 IVs all round; EVs as listed (HP/Atk/Def/Spe/SpA/SpD). Maria's six would also be Lv 24-26 with real sets.",
           font=font(16), fill=DIM)
    for i, (folder, sp, ab, item, nature, ev, moves, role) in enumerate(pool.POOL):
        x, y = pad + i % 4 * (cw + 8), 74 + i // 4 * (ch + 8)
        d.rectangle((x, y, x + cw, y + ch), fill=(48, 54, 68))
        ic, m = icon(folder)
        im.paste(ic.resize((64, 64), 0), (x + 8, y + 16), m.resize((64, 64), 0))
        title = {"MEOWTH_ALOLA": "Alolan Meowth", "MEOWTH_GALAR": "Galarian Meowth", "PERSIAN_ALOLA": "Alolan Persian", "MEOWSTIC": "Meowstic (M)",
                 "MEOWSTIC_F": "Meowstic (F)"}.get(sp, name(sp))
        d.text((x + 84, y + 8), title, font=font(18), fill=FG)
        d.text((x + 84 + d.textlength(title, font=font(18)) + 10, y + 11), role, font=font(14), fill=(248, 216, 120))
        d.text((x + 84, y + 32), "%s  @ %s" % (name(ab), name(item)), font=font(14), fill=DIM)
        d.text((x + 84, y + 51), "%s  %s" % (name(nature), "/".join(map(str, ev))), font=font(14), fill=DIM)
        d.text((x + 84, y + 74), ", ".join(map(name, moves)), font=font(14), fill=FG)
    im.save(os.path.join(OUT, "09_pool_v2.png"))


def round_one():
    os.makedirs(OUT, exist_ok=True)
    ra, rb, rc = report("A", option_a), report("B", option_b), report("C", option_c)
    sheet("01_pieces.png", "Bura Gym: the new furniture",
          "Cat trees, scratching posts, cat bridge, gachapon, Maria's cat-bed arena, walk-on decks. Floor, wall and carpet are the Slateport Fan Club's.",
          [("", pieces())], 4, ["Colours all come from vanilla interior palettes. The cats are the follower sprites, so they are live objects and can move and meow."])
    sheet("02_option_a.png", "A: Cat café. One hall, the machine in the middle",
          "Cats cross a bridge over your head. Six Pokéfans round the room, in any order. Maria is at the front in a giant cat bed.",
          [("The whole room", option_a()), ("Drawing a capsule", option_a((7, 14, "up"))), ("In Maria's arena", option_a((7, 7, "up")))], 2, [ra])
    sheet("03_option_b.png", "B: The high road. You walk the bridges",
          "Steps up at both sides, six raised decks joined by bridges, a Pokéfan on each. The long bridge passes over the ground route to the machine and Maria.",
          [("The whole room", option_b()), ("Upper route (yellow) and ground route (blue)", option_b(route=True)), ("On the high bridge", option_b((7, 10, "right")))], 2, [rb])
    sheet("04_option_c.png", "C: Cats in the way. Scratching-post fences",
          "A big cat lies in the only gap of each fence. Beat that row's two Pokéfans and they call it over, so you can pass.",
          [("Arriving", option_c()), ("First cat called away", option_c((3, 25, "up"), 1)), ("All three moved", option_c((7, 14, "up"), 3))], 2, [rc])
    sheet("05_how_it_plays.png", "How it plays (shown in option A; the same in B and C)",
          "Your own party is only swapped out while you are in Maria's arena.", playthrough(), 2)


if __name__ == "__main__":
    pool_sheet()                                                             # round 1's sheets (01-06) stay as they were sent; round_one() redraws them
