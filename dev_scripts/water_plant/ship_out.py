"""Matt's ship on Route 312, off Wavebreak Town (W7, docs/orchid/water_plant.md "The ship"). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_out.py

Sheet 20: a rusty water freighter, side on and low in the water because it's full, 24 squares long, in three looks:
A, a tanker, bridge aft, pipes along the deck; B, an old cargo ship, bridge in the middle, hatches and derricks;
C, a container ship, bridge aft, stacked with Marlin Co.'s blue water containers.
Each is drawn as solids (dev_scripts/tile_depth/depth.Stage): the hull's plan pulled up out of the water, then the deck's pieces on it,
so the deck is seen from above and the hull's side from in front, as Gen 3 draws ships. Every colour is one of General's.
Then the ladder up and down (stages 1 to 6 before Unit 2, and after), on look A."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from PIL import Image  # noqa: E402

# ------------------------------------------------------------------ colours, all in General's palettes 1, 3 and 5
WHITE, PALE, PALE2, SKY = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222)
NAVY = [(156, 180, 222), (98, 98, 123), (65, 74, 106), (41, 49, 90)]          # lit .. dark
RUST = [(222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82)]
GREY = [(213, 213, 213), (189, 189, 189), (164, 164, 164), (131, 131, 139)]
RED, RED2 = (205, 65, 82), (222, 106, 98)
BLUE = [(115, 189, 246), (98, 172, 238)]                                       # Marlin Co.'s blue
SAND = [(238, 230, 164), (213, 180, 106)]

L, B = 384, 46                       # the hull: 24 squares long, its beam 46 px in plan
FREE = 12                            # px of side above the water (low, as it's full: empty she'd show twice that)
G = 84                               # the picture's row for plan y 0 at the water
W, H = 400, 144                      # 25 x 9 squares


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def image(self):
        im = Image.new("RGBA", (self.w, self.h), (0, 0, 0, 0))
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x]:
                    im.putpixel((x, y), self.px[y][x] + (255,))
        return im


def half(x):
    """the hull's half-beam at x: a fine bow on the left, a square stern"""
    if x < 70:
        hw = B / 2 * (x / 70) ** 0.5
    else:
        hw = B / 2
    if x > L - 6:
        hw -= (x - (L - 6)) * 1.2
    return hw


def front(x):
    """the plan row of the hull's near side at x"""
    return max(y for y in range(B) if abs(y + .5 - B / 2) <= half(x))


def plan(x0=0, x1=L, inset=0):
    return {(x, y) for x in range(x0, x1) for y in range(B) if abs(y + .5 - B / 2) <= half(x) - inset}


def streak(x):
    """rust running down from the deck: a few columns, each its own length"""
    h = (x * 2654435761) % 97
    return 3 + h % 6 if h < 9 else 0


def hull_side(top):
    def side(x, z, face):
        if z == 0:
            return RED                                        # the boot-top, all but under: she's full
        if z == top - 1:
            return PALE2 if face != "r" else NAVY[1]          # the lit lip along the deck
        s = streak(x) or streak(x + 1) // 2
        if s and z >= top - 1 - s:
            return RUST[3] if streak(x) else RUST[2]
        if z <= 2 and (x * 7 + z * 3) % 11 < 3:
            return RUST[4]                                    # rust at the waterline
        base = {"l": NAVY[1], "f": NAVY[2], "r": NAVY[3]}[face]
        if x % 48 == 0 and face == "f":
            return NAVY[3]                                    # the plates' seams
        return base
    return side


def deck_top(x, y):
    if abs(y + .5 - B / 2) > half(x) - 2:
        return RUST[1]                                        # worn paint along the edges
    h = ((x // 5) * 73856093 ^ (y // 3) * 19349663) % 23
    return RUST[3] if h == 0 else RUST[2]                     # patches of bare rust


def rail(st, mask, z):
    """a rail round the deck's edge: posts every 4 px, a top bar and a middle one"""
    ring = depth.ring(mask)
    for x, y in ring:
        for k in range(1, 5):
            if k in (2, 4) or x % 4 == 0:
                st.dot(x, y, z + k, GREY[1] if k == 4 else GREY[3])


def name(st, x, y, z, text="marlin"):
    """the ship's name on the bow, in the invented letters (never English)"""
    font, cur = {}, None
    for ln in open(os.path.join(HERE, "..", "gateways", "sign_font.txt")):
        ln = ln.rstrip("\n")
        if ln.startswith("//") or not ln:
            continue
        if ln.startswith(":"):
            cur = font.setdefault(ln[1:], [])
        else:
            cur.append(ln)
    for ch in text:
        g = font.get(ch) or font["a"]
        for j, row in enumerate(g):
            for i, c in enumerate(row):
                if c == "#" and j % 2 == 0 or c == "#" and j in (1, 5):
                    pass
        for j, row in enumerate(g[::2]):                    # four rows of the seven: the hull has no room for more
            for i, c in enumerate(row):
                if c == "#":
                    st.dot(x + i, front(x + i), z - j, PALE)
        x += len(g[0]) + 1


def block(st, x0, x1, y0, y1, z0, z1, walls, roof, cut=2, windows=None):
    """a deckhouse: walls = (left bevel, front, right bevel); windows(x, z) -> colour or None"""
    def side(x, z, face):
        if windows:
            c = windows(x, z)
            if c:
                return c
        if z == z1 - 1:
            return PALE if face != "r" else PALE2
        return walls[{"l": 0, "f": 1, "r": 2}[face]]
    st.block(chamfer(x0, x1, y0, y1, cut), z0, z1, roof, side)


def white_house(st, x0, x1, y0, y1, z0, z1, rows):
    """white deckhouse with rows of windows (the z of each row's bottom)"""
    def win(x, z):
        for r in rows:
            if r <= z < r + 3 and (x - x0) % 7 in (2, 3, 4):
                return NAVY[2] if z < r + 2 else NAVY[3]
        if z > z0 and (x * 31) % 53 == 0 and z < rows[0]:
            return RUST[1]
        return None
    block(st, x0, x1, y0, y1, z0, z1, (WHITE, PALE, PALE2),
          lambda x, y: GREY[0] if y > y0 + 2 and x > x0 + 1 else PALE, windows=win)


def bridge(st, x0, x1, z0):
    """three decks of cabins, the wheelhouse on top with its wings out to the sides, a funnel behind"""
    white_house(st, x0, x1, 12, B - 10, z0, z0 + 10, (z0 + 4,))
    white_house(st, x0 + 2, x1 - 1, 13, B - 11, z0 + 10, z0 + 19, (z0 + 13,))
    white_house(st, x0 + 4, x1 - 2, 14, B - 12, z0 + 19, z0 + 28, (z0 + 22,))

    def band(x, z):
        if z0 + 30 <= z < z0 + 34:
            return NAVY[2] if (x - x0) % 6 else NAVY[3]       # the wheelhouse's windows, all the way round
        return None
    block(st, x0 + 3, x1 - 1, 15, B - 13, z0 + 28, z0 + 36, (WHITE, PALE, PALE2), lambda x, y: GREY[1], windows=band)
    for side_y in (9, B - 9):                                  # the bridge wings, out over the sides
        st.block(chamfer(x0 + 3, x0 + 9, min(side_y, 15), max(side_y, B - 13) if side_y > 20 else 15, 0), z0 + 33, z0 + 35,
                 lambda x, y: PALE, lambda x, z, f: PALE2)
    z0 += 9
    for k in range(4):                                         # mast on the wheelhouse roof
        pass
    mx = (x0 + x1) // 2
    for z in range(z0 + 27, z0 + 40):
        st.dot(mx, B // 2, z, GREY[1])
        st.dot(mx + 1, B // 2, z, GREY[3])
    for i in range(-5, 7):
        st.dot(mx + i, B // 2, z0 + 36, GREY[2])
    st.dot(mx - 5, B // 2, z0 + 37, RED)                       # its lamp
    # the funnel, behind the bridge: Marlin Co.'s blue with a white band, soot at the top
    fx = x1 + 4

    def funnel(x, z, face):
        if z >= z0 + 33:
            return NAVY[3]
        if z0 + 25 <= z < z0 + 28:
            return WHITE if face != "r" else PALE2
        return BLUE[0] if face == "l" else BLUE[1] if face == "f" else NAVY[1]
    st.block(chamfer(fx, fx + 11, 17, B - 19, 3), z0 - 9, z0 + 36, lambda x, y: NAVY[2] if 2 < y - 17 < 7 and 2 < x - fx < 9 else NAVY[3], funnel)


def kingpost(st, x, y, z0, h, boom=None):
    for z in range(z0, z0 + h):
        st.dot(x, y, z, SAND[0] if z % 7 else RUST[2])
        st.dot(x + 1, y, z, SAND[1])
    if boom:
        dx, dz = boom
        n = max(abs(dx), abs(dz))
        for k in range(n):
            st.dot(x + int(dx * k / n), y, z0 + 3 + int(dz * k / n), SAND[1])


# ------------------------------------------------------------------ the three looks
def hull(st, fore=True):
    st.block(plan(), 0, FREE, deck_top, hull_side(FREE))
    if fore:                                                   # a raised forecastle at the bow
        st.block(plan(4, 64), FREE, FREE + 5, deck_top, hull_side(5 + FREE))
        for x, y in depth.ring(plan(4, 64)):                  # its bulwark, solid, white along the top
            if x < 63:
                st.dot(x, y, FREE + 6, PALE)
                st.dot(x, y, FREE + 5, PALE2)
        for x in (26, 27, 28):                                 # the anchor in its hawse, chain down to the water
            st.dot(x, front(x), FREE + 1, NAVY[3])
        for k in range(FREE):
            st.dot(27 + (k % 2), front(27) + 1, FREE - k, GREY[3] if k % 2 else GREY[1])
        st.block(chamfer(36, 46, 18, 28, 2), FREE + 5, FREE + 8, lambda x, y: GREY[1], lambda x, z, f: GREY[3])   # the windlass
    rail(st, plan(64 if fore else 0, L - 1), FREE)


def look_a():
    a = Art(W, H)
    st = Stage(a, G)
    hull(st)
    bridge(st, 300, 344, FREE)
    for y, r in ((15, 1.6), (21, 1.6), (27, 2.2)):             # pipes along the deck, forecastle to bridge
        depth.tube(st, 60, y, FREE + 3, 0, 236, r, [GREY[0], GREY[2], GREY[3]])
    for x in range(70, 296, 4):                                # the catwalk over them, on posts
        st.dot(x, 33, FREE + 7, GREY[1])
        st.dot(x + 1, 33, FREE + 7, GREY[1])
        st.dot(x + 2, 33, FREE + 7, GREY[2])
        st.dot(x + 3, 33, FREE + 7, GREY[2])
        if x % 16 == 0:
            for z in range(FREE, FREE + 7):
                st.dot(x, 33, z, GREY[3])
    for x in (110, 170, 230):                                  # the tanks' hatches, round
        depth.turned(st, x, 38, [3.4, 3.4, 3.2], FREE, [GREY[0], GREY[1], GREY[2], GREY[3]])
    st.block(chamfer(186, 200, 10, 36, 1), FREE, FREE + 3, lambda x, y: RED2, lambda x, z, f: RED)   # the manifold
    kingpost(st, 196, 22, FREE, 22, (-26, 14))
    name(st, 40, 0, FREE + 3)
    return a


def look_b():
    a = Art(W, H)
    st = Stage(a, G)
    hull(st)
    bridge(st, 172, 214, FREE)
    for x0 in (74, 120, 236, 284, 330):                        # the hatches, under grey covers
        st.block(chamfer(x0, x0 + 30, 9, B - 10, 1), FREE, FREE + 4,
                 lambda x, y: GREY[1] if (x // 6) % 2 else GREY[2], lambda x, z, f: RUST[2] if f != "r" else RUST[3])
    for x in (110, 272):                                       # derrick posts between them, booms over the hatches
        kingpost(st, x, 23, FREE, 30, (-30, 16))
        kingpost(st, x + 2, 23, FREE, 0, (28, 14))
    st.block(chamfer(L - 22, L - 8, 8, B - 8, 2), FREE, FREE + 6, lambda x, y: PALE,
             lambda x, z, f: (WHITE, PALE, PALE2)[{"l": 0, "f": 1, "r": 2}[f]])    # the steering house aft
    name(st, 40, 0, FREE + 3)
    return a


def look_c():
    a = Art(W, H)
    st = Stage(a, G)
    hull(st)
    bridge(st, 314, 352, FREE)
    rusty = {(0, 3), (2, 1), (4, 2), (6, 0), (7, 3), (9, 2)}

    def box(x0, y0, z0, i, j):
        rust = (i, j) in rusty
        top = RUST[1] if rust else BLUE[0]
        cols = (RUST[1], RUST[2], RUST[3]) if rust else (BLUE[0], BLUE[1], NAVY[1])
        st.block(chamfer(x0, x0 + 21, y0, y0 + 8, 0), z0, z0 + 8, lambda x, y: top,
                 lambda x, z, f: NAVY[2] if (x - x0) % 3 == 0 and f == "f" and not rust else cols[{"l": 0, "f": 1, "r": 2}[f]])
    for i in range(11):                                        # bays of containers, four across, two high
        x0 = 70 + i * 22
        if i in (5,):
            continue                                           # a gap where a crane would stand
        for j in range(4):
            y0 = 3 + j * 10
            if abs(y0 + 4 - B / 2) > half(x0) - 4:
                continue
            box(x0, y0, FREE, i, j)
            if (i + j) % 3:
                box(x0, y0, FREE + 8, i + 1, j + 5)
    kingpost(st, 182, 23, FREE, 30, (26, 12))
    name(st, 40, 0, FREE + 3)
    return a


def ladder(st, x, down):
    """the ship's ladder on the near side: down, a flight from the deck to a landing at the water; up, folded along the rail"""
    y = B
    if down:
        n = 2 * FREE
        for k in range(n):                                     # the flight, its hand rail and its steps
            z = FREE - k // 2
            st.dot(x + k, y + 1, z + 4, WHITE)
            st.dot(x + k, y + 1, z, PALE)
            st.dot(x + k, y + 1, z - 1, GREY[3])
            if k % 4 == 0:
                for j in range(1, 4):
                    st.dot(x + k, y + 1, z + j, GREY[1])
        for k in range(n, n + 12):                             # the landing, at the water
            for j in range(3):
                st.dot(x + k, y + 1 + j, 1, PALE if j < 2 else GREY[2])
            st.dot(x + k, y + 3, 0, GREY[3])
    else:
        for k in range(30):                                    # folded up along the hull, under the rail
            st.dot(x + k, y + 1, FREE - 2, WHITE)
            st.dot(x + k, y + 1, FREE - 3, PALE)
            st.dot(x + k, y + 1, FREE - 4, GREY[3])


# ------------------------------------------------------------------ the sea round it
def sea(w_sq=26, h_sq=11, top=9):
    import json
    import struct
    layouts = {l["id"]: l for l in json.load(open(kit.ROOT + "/data/layouts/layouts.json"))["layouts"] if "id" in l}
    l = layouts[json.load(open(kit.ROOT + "/data/maps/Route312/map.json"))["layout"]]
    d = open(kit.ROOT + "/" + l["blockdata_filepath"], "rb").read()
    v = struct.unpack("<%dH" % (len(d) // 2), d)
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    im = Image.new("RGBA", (w_sq * 16, h_sq * 16))
    for y in range(h_sq):
        for x in range(w_sq):
            pr.render_meta(im, v[(top + y) * l["width"] + x] & 1023, x * 16, y * 16)
    return im


def wake(im, ox, oy):
    """foam where the hull meets the water, and the hull's shadow on the sea below it"""
    px = im.load()
    for x in range(L):
        hw = half(x)
        y = oy + G + int(B / 2 + hw)
        if hw < 1:
            continue
        for k in range(1, 3):
            r, g, b, _ = px[ox + x, y + k]
            px[ox + x, y + k] = (max(0, r - 24), max(0, g - 24), max(0, b - 24), 255)
        if (x // 3) % 5 == 0:
            px[ox + x, y + 1] = PALE2 + (255,)


def scene(art, people=(), ladder_at=None):
    im = sea()
    ox, oy = 8, 16
    wake(im, ox, oy)
    im.alpha_composite(art.image(), (ox, oy))
    for name_, x, y, f in people:
        p = kit.person(name_, f)
        im.alpha_composite(p, (x, y - p.height))
    return im


def main():
    looks = []
    for key, f, ax in (("A  tanker, bridge aft", look_a, 238), ("B  old cargo ship, bridge in the middle", look_b, 238),
                       ("C  container ship, Marlin Co.'s blue boxes", look_c, 238)):
        a = f()
        ladder(Stage(a, G), ax, True)
        # the player at the foot of the ladder, a grunt at its top, on the deck
        land = (8 + ax + 2 * FREE + 3, 16 + G + B + 3)
        guard = (8 + ax - 10, 16 + G + B - 4 - FREE)
        looks.append((key, scene(a, [("team_aqua/aqua_member_m", guard[0], guard[1], "down"),
                                     ("brendan/walking", land[0], land[1], "up")])))
    up = look_a()
    ladder(Stage(up, G), 238, False)
    looks.append(("A, stages 1 to 6: the ladder up", scene(up, [("team_aqua/aqua_member_m", 8 + 228, 16 + G + B - 4 - FREE, "down")])))
    kit.sheet("20_ship_outside.png", "W7: Matt's ship on Route 312, off Wavebreak Town, in three looks", looks, scale=2, cols=1,
              notes=("A rusty water freighter, side on and low in the water because it's full: 24 squares long, at the top of Route 312 (y 9 to 18),",
                     "out of Wavebreak Town's sight. Drawn as solids, so the deck shows from above and the hull from in front. Every colour is General's.",
                     "The ladder comes down once the player has Unit 2's papers. The name on the bow is in the invented letters."))


if __name__ == "__main__":
    main()
