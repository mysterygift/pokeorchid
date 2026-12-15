"""Faber Town Gym (Meru, Fighting): a muay thai gym. Round 1 mockups -> mockups/*.png

Shell from Norman's Gym (gTileset_PetalburgGym over gTileset_Building): wood walls with lattice windows, plank floor, the
Gym plaque, the coloured-border mats. New art, drawn here in 3/4 view with dev_scripts/tile_depth/depth.py and only in
colours from Norman's palettes: a raised ring (red, white and blue ropes as on a Thai ring; red and blue corners) and
hanging heavy bags.

  A  "Fight night": one hall, one ring. Step through the ropes and the three fighters come in one after another, then Meru.
  B  "Training camp": three training rooms in a row (kicks, punches, spins), doors lock behind you, then Meru's ring.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import depth  # noqa: E402
import tsio  # noqa: E402

OUT = os.path.join(HERE, "mockups")
PICS = os.path.join(ROOT, "graphics", "object_events", "pics", "people")
PET = tsio.Pair("primary/building", "secondary/petalburg_gym")
BG, FG, DIM = (34, 38, 48), (240, 240, 240), (176, 184, 200)

# Norman's colours (gTileset_PetalburgGym palettes 6-8)
P6, P7, P8 = PET.s.pals[6], PET.s.pals[7], PET.s.pals[8]
INK, SLATE, MIST, WHITE = P6[1], P6[2], P6[3], P6[4]
GREY = P6[13]
CREAM, CANVAS = P7[6], P7[5]
RED = [P7[12], P7[11], P6[5]]                    # lit, mid, dark
BLUE = [P8[8], P8[7], INK]
WHITES = [WHITE, MIST, GREY]
WOOD_DARK = P6[5]

# ------------------------------------------------------------------ the shell, from Norman's metatiles
WALL = {"l": (0x202, 0x20A), "m": (0x203, 0x20B), "r": (0x204, 0x20C), "win": ((0x228, 0x230), (0x229, 0x231)),
        "plaque": ((0x21D, 0x20B), (0x21E, 0x20B), (0x21F, 0x20B)), "door": (0x218, 0x220)}
FLOOR, FLOOR_EDGE, UNDER, UNDER_L, UNDER_R, BLACK = 0x201, 0x209, 0x213, 0x212, 0x214, 0x208
MAT = {"orange": 0x241, "green": 0x2A1, "blue": 0x2C1}           # 7x4 mats, rows 8 apart


def shell(w, h, windows=(), plaque=None, doors=()):
    g = [[FLOOR] * w for _ in range(h)]
    for x in range(w):
        k = "l" if x == 0 else "r" if x == w - 1 else "m"
        g[0][x], g[1][x] = WALL[k]
        g[2][x] = UNDER_L if x == 0 else UNDER_R if x == w - 1 else UNDER
    for x in windows:
        for i in (0, 1):
            g[0][x + i], g[1][x + i] = WALL["win"][i]
    if plaque is not None:
        for i in range(3):
            g[0][plaque + i], g[1][plaque + i] = WALL["plaque"][i]
    for x in doors:
        g[0][x], g[1][x] = WALL["door"]
    for y in range(3, h):
        g[y][0] = FLOOR_EDGE
    return g


def mat(g, kind, x0, y0):
    for j in range(4):
        for i in range(7):
            g[y0 + j][x0 + i] = MAT[kind] + j * 8 + i


def render(g):
    im = Image.new("RGB", (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, m in enumerate(r):
            PET.render_meta(im, m, x * 16, y * 16)
    return im


def door_mat(im, x):
    """Building's red mat (metatiles 6, 7) moved half a cell so it is centred on cell x, on the room's last row"""
    y = im.height - 16
    PET.render_meta(im, 0x006, x * 16 - 8, y)
    PET.render_meta(im, 0x007, x * 16 + 8, y)


# ------------------------------------------------------------------ new art
class Layer:
    """RGBA drawing over the room; depth.Stage draws into it"""

    def __init__(self, w, h):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.px = self.im.load()

    def put(self, x, y, c):
        if 0 <= x < self.im.width and 0 <= y < self.im.height:
            self.px[x, y] = tuple(c) + (255,)


def ring(w, h, x0, y0, x1, y1, corners=("red", "white", "white", "blue"), gaps=()):
    """the ring on cells x0..x1, y0..y1 (inclusive). Returns (whole ring, the parts in front of anyone standing in it)"""
    full, front = Layer(w, h), Layer(w, h)
    H = 6                                           # canvas height above the floor
    px0, px1, py0, py1 = x0 * 16 + 2, x1 * 16 + 13, y0 * 16 + 10, y1 * 16 + 15
    plan = {(x, y) for x in range(px0, px1 + 1) for y in range(py0, py1 + 1)}

    def canvas(x, y):
        edge = min(x - px0, px1 - x, y - py0, py1 - y)
        return BLUE[1] if edge < 4 else BLUE[0] if edge < 5 else CANVAS if (x // 8 + y // 8) % 2 and edge > 12 else CREAM

    def apron(x, z, face):
        return INK if z < 2 else BLUE[1] if z < H - 1 else BLUE[0]

    posts = [(px0 + 3, py0 + 2), (px1 - 3, py0 + 2), (px0 + 3, py1 - 3), (px1 - 3, py1 - 3)]
    cols = {"red": RED, "blue": BLUE, "white": WHITES}
    ropes = [(H + 19, RED), (H + 13, WHITES), (H + 7, BLUE)]

    def draw(layer, only_front):
        st = depth.Stage(layer, 0)
        if not only_front:
            st.block(plan, 0, H, canvas, apron)
            for x, y in plan:                        # the canvas shades the floor in front and to the right
                pass
        for i, (cx, cy) in enumerate(posts):
            if only_front and i < 2:
                continue
            depth.turned(st, cx, cy, [3.0] * 22 + [2.6], H, cols[corners[i]])
        for z, c in ropes:
            for x in range(px0 + 3, px1 - 2):
                for yy in ((py1 - 3,) if only_front else (py0 + 2, py1 - 3)):
                    side = "s" if yy == py1 - 3 else "n"
                    if (side, x // 16) in gaps and 2 < x % 16 < 14:
                        continue
                    st.dot(x, yy, z, c[0])
                    st.dot(x, yy, z - 1, c[1])
            if not only_front:
                for y in range(py0 + 2, py1 - 2):
                    for xx in (px0 + 3, px1 - 3):
                        st.dot(xx, y, z, c[0])
                        st.dot(xx, y, z - 1, c[1])
    draw(full, False)
    draw(front, True)
    return full, front


def heavy_bag(layer, cx, cy):
    """a bag hanging from a chain, 2 cells tall, standing on cell (cx, cy): leather, a dark band, a strap at the top"""
    st = depth.Stage(layer, 0)
    x, y = cx * 16 + 8, cy * 16 + 11
    for dx in range(-4, 6):                          # its shadow on the floor, down and right
        for dy in (0, 1, 2):
            if abs(dx - 1) + dy < 6:
                layer.put(x + dx + 1, y + dy, WOOD_DARK)
    for z in range(23, 34):                          # chain up out of view
        st.dot(x, y, z, GREY if z % 3 else SLATE)

    def band(px, py, z, i):
        return [WHITES[1], WHITES[2], SLATE][min(2, i)] if z in (7, 8, 19) else None
    depth.turned(st, x, y, [4.4] * 18 + [3.8, 3.0], 3, RED + [WOOD_DARK], paint=band)


# ------------------------------------------------------------------ people
def person(img, sprite, x, y, face, frame=None):
    im = Image.open(os.path.join(PICS, sprite + ".png"))
    k = {"down": 0, "up": 1, "left": 2, "right": 2}[face] if frame is None else frame
    f = im.crop((k * 16, 0, k * 16 + 16, 32))
    mask = Image.frombytes("L", f.size, bytes(255 if v else 0 for v in f.tobytes()))
    f = f.convert("RGB")
    if face == "right":
        f, mask = f.transpose(0), mask.transpose(0)
    img.paste(f, (x * 16, y * 16 - 16), mask)


MERU, FIGHTERS, GUIDE, PLAYER = "black_belt", ("expert_m", "expert_f", "black_belt"), "man_2", "brendan/walking"


def stage(im, layers, folk, fronts=()):
    out = im.convert("RGBA")
    for l in layers:
        out.alpha_composite(l.im)
    out = out.convert("RGB")
    for f in sorted(folk, key=lambda f: f[2]):
        person(out, *f)
    out = out.convert("RGBA")
    for l in fronts:
        out.alpha_composite(l.im)
    return out.convert("RGB")


# ------------------------------------------------------------------ A: fight night
AW, AH = 15, 18
A_RING = (4, 5, 10, 10)


def option_a(step=0):
    """step 0: arriving. 1-3: round n under way. 4: the Title Fight"""
    g = shell(AW, AH, windows=(2, 11), plaque=6)
    mat(g, "orange", 4, 12)                          # warm-up mat in front of the ring
    im = render(g)
    door_mat(im, 7)
    full, front = ring(im.width, im.height, *A_RING)
    bags = Layer(im.width, im.height)
    for y in (4, 7, 10):
        heavy_bag(bags, 13, y)
    folk = [("man_2", 9, 16, "down")]
    corner = [(1, 5), (1, 7), (1, 9)]                # the card: fighters wait their turn along the left wall
    for i, (fx, fy) in enumerate(corner):
        if step <= i:
            folk.append((FIGHTERS[i], fx, fy, "right"))
    if step == 0:
        folk += [(MERU, 7, 3, "down"), (PLAYER, 7, 17, "up")]
    elif step <= 3:
        folk += [(MERU, 7, 3, "down"), (PLAYER, 6, 9, "up"), (FIGHTERS[step - 1], 8, 7, "down")]
    else:
        folk += [(MERU, 7, 6, "down"), (PLAYER, 7, 9, "up")]
    return stage(im, [full, bags], folk, [front])


# ------------------------------------------------------------------ B: training camp
BW = 11


def camp_room(n):
    """rooms 1-3, 11x9: a door in the top wall, the fighter in front of it"""
    g = shell(BW, 9, windows=(1, 8), doors=(5,))
    if n == 3:
        mat(g, "green", 2, 4)
    im = render(g)
    bags = Layer(im.width, im.height)
    if n == 1:                                       # kicks: a row of bags at kicking height
        for x in (2, 4, 6, 8):
            heavy_bag(bags, x, 5)
    if n == 2:                                       # punches: bags down both walls
        for y in (4, 6):
            heavy_bag(bags, 2, y)
            heavy_bag(bags, 8, y)
    folk = [(FIGHTERS[n - 1], 5, 3, "down"), (PLAYER, 5, 7, "up")]
    return stage(im, [bags], folk)


def camp_ring():
    g = shell(BW, 12, windows=(1, 8), plaque=4)
    im = render(g)
    door_mat(im, 5)
    full, front = ring(im.width, im.height, 1, 4, 9, 9, ("red", "white", "white", "blue"))
    return stage(im, [full], [(MERU, 5, 5, "down"), (PLAYER, 5, 8, "up")], [front])


# ------------------------------------------------------------------ C: three rings (Veilstone's plan, Gen 3 art)
CW, CH = 17, 23
C_RINGS = [(2, 15, 6, 19), (10, 9, 14, 13), (2, 4, 6, 8)]          # rounds 1-3: left, right, left
C_RAILS = [(17, [0, 1] + list(range(7, 17))), (11, list(range(0, 10)) + [15, 16]), (6, [0, 1] + list(range(7, 17)))]
C_STAGE = (9, 2, 15, 4)                                            # Meru's dais: cells x0, y0, x1, y1
C_FIGHTERS = [(4, 17), (12, 11), (4, 6)]
C_MERU = (12, 3)


def barbell_rail(layer, row, cells):
    """a waist-high steel bar on posts, loaded with plates: a row you can't cross (Veilstone has rows of them)"""
    st = depth.Stage(layer, 0)
    cells = sorted(cells)
    runs, run = [], [cells[0]]
    for c in cells[1:]:
        if c == run[-1] + 1:
            run.append(c)
        else:
            runs.append(run)
            run = [c]
    runs.append(run)
    y = row * 16 + 9
    for run in runs:
        xa, xb = run[0] * 16 + 2, run[-1] * 16 + 13
        for x in range(xa - 2, xb + 4):                         # shadow under the bar
            layer.put(x, y + 2, WOOD_DARK)
        for px in range(xa, xb + 1, 16 * 2) if len(run) > 1 else (xa + 6,):
            depth.turned(st, px + 6, y, [1.6] * 11, 0, WHITES)  # posts
        if run[-1] * 16 + 6 > xa + 6 + 32 * ((len(run) - 1) // 2):
            depth.turned(st, xb - 5, y, [1.6] * 11, 0, WHITES)
        for x in range(xa, xb + 1):                             # the bar
            st.dot(x, y, 11, WHITES[0])
            st.dot(x, y, 10, WHITES[2])
        for c in run:                                           # a pair of plates per cell, edge on: you see their rims
            for px in (c * 16 + 3, c * 16 + 10):
                for z in range(4, 18):
                    cut = 1 if z in (4, 17) else 0              # round off the top and bottom
                    for i, col in enumerate((GREY, SLATE, SLATE, INK)):
                        if cut and i in (0, 3):
                            continue
                        st.dot(px + i, y, z, col)


def dais(layer, x0, y0, x1, y1):
    """Meru's stage: a raised platform like a ring with no ropes, purple carpet, steps down the front middle"""
    st = depth.Stage(layer, 0)
    H = 10
    px0, px1, py0, py1 = x0 * 16, x1 * 16 + 15, y0 * 16 + 8, y1 * 16 + 14
    PURPLE = [P7[10], P7[9]]
    plan = {(x, y) for x in range(px0, px1 + 1) for y in range(py0, py1 + 1)}

    def top(x, y):
        edge = min(x - px0, px1 - x, y - py0, py1 - y)
        return BLUE[1] if edge < 3 else BLUE[0] if edge < 4 else PURPLE[0] if edge > 6 else PURPLE[1]
    st.block(plan, 0, H, top, lambda x, z, f: INK if z < 2 else BLUE[1] if z < H - 2 else BLUE[0])
    mid = (x0 + x1) // 2 * 16
    for k in range(2):                                          # two steps
        st.block({(x, y) for x in range(mid + 1, mid + 15) for y in range(py1 + 1, py1 + 5 + k * 4)},
                 0, H - 4 - k * 4, CREAM, lambda x, z, f: WOOD_DARK if z < 1 else CANVAS)


def option_c(step=0, route=False):
    g = shell(CW, CH, windows=(1, 7), plaque=3)
    for y in (CH - 2,):                                         # Norman's entrance statues
        pass
    im = render(g)
    door_mat(im, 8)
    for x in (6, 10):                                           # statues by the door (Norman's lobby, Building's pieces)
        PET.render_meta(im, 0x240, x * 16, (CH - 3) * 16)
        PET.render_meta(im, 0x248, x * 16, (CH - 2) * 16)
    deco = Layer(im.width, im.height)
    dais(deco, *C_STAGE)
    for row, cells in C_RAILS:
        barbell_rail(deco, row, cells)
    for x, y in ((16, 13), (16, 15), (1, 13), (14, 20), (16, 20), (16, 8)):
        heavy_bag(deco, x, y)
    rings, fronts = [], []
    for x0, y0, x1, y1 in C_RINGS:
        cx = (x0 + x1) // 2
        f, fr = ring(im.width, im.height, x0, y0, x1, y1, gaps={("s", cx), ("n", cx)})
        rings.append(f)
        fronts.append(fr)
    folk = [(MERU, *C_MERU, "down"), ("man_2", 11, 21, "down")]
    for i, (fx, fy) in enumerate(C_FIGHTERS):
        if step <= i:
            folk.append((FIGHTERS[i], fx, fy, "down"))
    you = {0: (8, 22, "up"), 1: (4, 18, "up"), 2: (12, 12, "up"), 3: (4, 7, "up"), 4: (12, 5, "up")}[step]
    folk.append((PLAYER, *you))
    out = stage(im, rings + [deco], folk, fronts)
    if route:
        d = ImageDraw.Draw(out)
        pts = [(8, 21), (8, 20), (4, 20), (4, 14), (8, 14), (12, 14), (12, 8), (8, 8), (8, 9), (4, 9), (4, 3), (8, 3), (8, 5), (12, 5)]
        d.line([(x * 16 + 8, y * 16 + 8) for x, y in pts], fill=(255, 238, 90), width=3)
    return out


# ------------------------------------------------------------------ sheets
def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def sheet(name, title, sub, panels, z, notes=()):
    pad, top = 16, 74
    w = sum(p.width * z for _, p in panels) + pad * (len(panels) + 1)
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


def report():
    """the new art's budget: unique 8x8 tiles (flips merged) and colours"""
    tiles, colours = set(), set()
    for lay in [ring(16 * 7, 16 * 6, 0, 0, 6, 5)[0]] + [None]:
        if lay is None:
            lay = Layer(16, 48)
            heavy_bag(lay, 0, 2)
        im = lay.im
        for ty in range(0, im.height, 8):
            for tx in range(0, im.width, 8):
                t = im.crop((tx, ty, tx + 8, ty + 8))
                b = t.tobytes()
                if not any(b[3::4]):
                    continue
                vs = [t, t.transpose(0), t.transpose(1), t.transpose(0).transpose(1)]
                tiles.add(min(v.tobytes() for v in vs))
                colours |= {c[:3] for c in t.getdata() if c[3]}
    print("new art: %d tiles (the ring as one 7x6 piece, one bag), %d colours, all from Norman's palettes" % (len(tiles), len(colours)))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    report()
    sheet("01_option_a.png", "A: Fight night. One hall, one ring, three rounds, then the Title Fight",
          "Step through the ropes and they close behind you. The fighters on the card along the left wall climb in one at a time; "
          "no healing between rounds. Then Meru.",
          [("Arriving", option_a(0)), ("Round 1", option_a(1)), ("Round 3", option_a(3)), ("Title Fight", option_a(4))], 2,
          ["Norman's walls, lattice windows, plaque, plank floor and orange mat. New: the ring (red-white-blue ropes, red and blue "
           "corners) and heavy bags.",
           "The front ropes and posts draw over anyone standing in the ring, like a canopy."])
    sheet("02_option_b.png", "B: Training camp. Three rooms in a row, then Meru's ring",
          "Each fighter guards the door to the next room and it locks behind you, so the three come back to back. "
          "Kicks, then punches, then spins on the mat.",
          [("Round 1: kicks", camp_room(1)), ("Round 2: punches", camp_room(2)), ("Round 3: spins", camp_room(3)),
           ("Title Fight", camp_ring())], 2,
          ["Built the way Norman's Gym is: rooms joined by doors in one map."])
    sheet("03_option_c.png", "C: Three rings. Veilstone's plan, drawn in Gen 3 style",
          "Barbell rails split the hall into lanes, and each lane's only way on is through a ring: in the south ropes, fight, "
          "out the north ropes. Left, right, left, then Meru's stage.",
          [("Arriving", option_c(0)), ("The way through", option_c(0, True)), ("Round 2", option_c(2)), ("Title Fight", option_c(4))], 2,
          ["Norman's walls, windows, plaque, floor and statues. New: rings with a gap in the ropes front and back, barbell rails "
           "(plates edge on), heavy bags, Meru's dais with steps.",
           "Meru waits on the dais the whole time; the rails keep you from reaching him until all three rings are done."])
