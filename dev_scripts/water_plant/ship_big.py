"""Matt's ship, look C as the owner picked it (25 December 2026): "much bigger (we only need to see part of the big ship on screen), and
when the player walks up to the ship to enter it, transition to the deck map for the ship, which can lead to the interior maps".
Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_big.py

Sheet 23: the container ship on Route 312, 36 squares long and 15 high, with a frame the size of the GBA's screen to show how much of
it the player sees at once. Everything is laid on the 16 px grid and repeats every 16, 32 or 64 px, so the tiles repeat too.
Sheet 24: the deck map, at the player's own scale: the deck seen from above, the sea all round it, containers in stacks, the bridge
tower aft. The ladder from Route 312 arrives on it, and its doors lead to the rooms inside (sheet 22)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, BLUE, sea  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402


def tiles_and_colours(im):
    """unique 8 x 8 tiles (flips merged) and colours of a finished picture"""
    im = im.convert("RGB")
    seen = set()
    for ty in range(0, im.height - 7, 8):
        for tx in range(0, im.width - 7, 8):
            q = im.crop((tx, ty, tx + 8, ty + 8))
            vs = [tuple(q.get_flattened_data()) if hasattr(q, "get_flattened_data") else tuple(q.getdata())]
            for t in (Image.FLIP_LEFT_RIGHT, Image.FLIP_TOP_BOTTOM):
                r = q.transpose(t)
                vs.append(tuple(r.get_flattened_data()) if hasattr(r, "get_flattened_data") else tuple(r.getdata()))
            seen.add(min(vs))
    cols = set(im.get_flattened_data()) if hasattr(im, "get_flattened_data") else set(im.getdata())
    return len(seen), len(cols)


# ------------------------------------------------------------------ pieces shared by both views
def streak(x, every=64):
    """rust down the hull from the deck, at fixed places in every 64 px, so the hull's tiles repeat"""
    return {5: 10, 6: 6, 27: 14, 28: 8, 44: 7, 51: 12, 52: 5}.get(x % every, 0)


def hull_side(top):
    def side(x, z, face):
        if z <= 1:
            return RED                                                  # the boot-top, all but under: she's full
        if z == top - 1:
            return PALE2 if face != "r" else NAVY[1]                    # the lit lip along the deck
        s = streak(x)
        if s and z >= top - 1 - s:
            return RUST[3] if z < top - 3 else RUST[2]
        if z <= 4 and (x % 16 in (3, 4, 11) and z in (2, 3) or x % 32 == 20 and z == 4):
            return RUST[4]                                              # rust at the waterline
        if x % 32 == 0 and face == "f":
            return NAVY[3]                                              # the plates' seams
        if z == top // 2 and face == "f":
            return NAVY[3]
        return {"l": NAVY[1], "f": NAVY[2], "r": NAVY[3]}[face]
    return side


def box(st, x0, y0, z0, lx, ly, h, rusty=False):
    """one container: corrugated front, ribs every 4 px, a lit top"""
    top = RUST[1] if rusty else BLUE[0]
    cols = (RUST[1], RUST[2], RUST[3]) if rusty else (BLUE[0], BLUE[1], NAVY[1])
    edge = RUST[4] if rusty else NAVY[2]

    def side(x, z, f):
        if z == z0:
            return edge                                                 # its foot
        if f == "f" and (x - x0) % 4 == 0:
            return NAVY[1] if not rusty else RUST[3]
        if f == "f" and x in (x0 + lx - 3,) and z0 + 3 < z < z0 + h - 3:
            return GREY[2]                                              # the door's bar
        return cols[{"l": 0, "f": 1, "r": 2}[f]]

    def tp(x, y):
        return edge if (x - x0) % 8 == 7 else top
    st.block(chamfer(x0, x0 + lx - 1, y0, y0 + ly - 1, 0), z0, z0 + h, tp, side)


def tower(st, x0, x1, y0, y1, z0, floors, fh, door_at=None):
    """the bridge tower: white, a row of windows to each floor, the wheelhouse's band on top, its wings out over the sides"""
    def side(x, z, f):
        k = (z - z0) % fh
        if door_at is not None and f == "f" and door_at <= x < door_at + 12 and z - z0 < 22:
            return NAVY[3] if z - z0 < 20 and door_at + 1 < x < door_at + 10 else GREY[3]
        if z - z0 >= floors * fh - fh:                                 # the wheelhouse, glass all round
            return NAVY[2] if 4 <= k < 10 and (x - x0) % 8 else NAVY[3] if 4 <= k < 10 else PALE
        if 6 <= k < 11 and (x - x0) % 16 in range(4, 12):
            return NAVY[2] if k < 10 else NAVY[3]
        if k == 0:
            return PALE2                                                # the deck line under each floor
        return {"l": WHITE, "f": PALE, "r": PALE2}[f]
    st.block(chamfer(x0, x1, y0, y1, 2), z0, z0 + floors * fh, lambda x, y: GREY[1] if (x + y) % 16 else GREY[2], side)
    zw = z0 + floors * fh - 6
    st.block(chamfer(x0 + 2, x0 + 14, y0 - 10, y1 + 10, 0), zw, zw + 3, lambda x, y: PALE, lambda x, z, f: PALE2)  # wings


def funnel(st, x0, y0, z0, h):
    def side(x, z, f):
        if z >= z0 + h - 6:
            return NAVY[3]
        if z0 + h - 20 <= z < z0 + h - 14:
            return WHITE if f != "r" else PALE2
        return BLUE[0] if f == "l" else BLUE[1] if f == "f" else NAVY[1]
    st.block(chamfer(x0, x0 + 23, y0, y0 + 15, 4), z0, z0 + h, lambda x, y: NAVY[2] if 6 < x - x0 < 17 and 4 < y - y0 < 11 else NAVY[3], side)


# ------------------------------------------------------------------ sheet 23: the ship on Route 312
L, B, FREE, G = 576, 96, 32, 112          # 36 squares long, beam 6 squares in plan, 2 squares of side above the water


def half(x):
    hw = B / 2 * min(1, (x / 128) ** 0.5)
    if x > L - 8:
        hw -= (x - (L - 8)) * 1.5
    return hw


def plan(x0=0, x1=L):
    return {(x, y) for x in range(x0, x1) for y in range(B) if abs(y + .5 - B / 2) <= half(x)}


def front(x):
    return max(y for y in range(B) if abs(y + .5 - B / 2) <= half(x))


def outside():
    a = Art(L + 32, 15 * 16)
    st = Stage(a, G)
    mask = plan()
    st.block(mask, 0, FREE, lambda x, y: RUST[1] if abs(y + .5 - B / 2) > half(x) - 3 else RUST[3] if (x % 64 == 9 and y % 16 == 5) else RUST[2],
             hull_side(FREE))
    fore = plan(0, 112)                                                 # the forecastle, a deck higher
    st.block(fore, FREE, FREE + 8, lambda x, y: RUST[2], hull_side(8 + FREE))
    for x, y in depth.ring(fore):
        if x < 111:
            st.dot(x, y, FREE + 9, PALE)
            st.dot(x, y, FREE + 8, PALE2)
    for x, y in depth.ring(plan(112, L - 1)):                          # the rail, posts every 8 px
        for k in range(1, 7):
            if k in (3, 6) or x % 8 == 0:
                st.dot(x, y, FREE + k, GREY[1] if k == 6 else GREY[3])
    rusty = {(1, 0, 1), (3, 2, 0), (5, 1, 2), (6, 3, 1), (8, 0, 0), (9, 2, 2), (2, 3, 2)}
    HIGH = [3, 3, 2, 3, 1, 3, 3, 2, 3, 2]                                # stacks of one to three, so the bays read apart
    for i in range(10):                                                 # ten bays of containers, six across
        x0 = 128 + i * 32
        for j in range(6):
            y0 = j * 16
            if abs(y0 + 8 - B / 2) > half(x0) - 6:
                continue
            for k in range(HIGH[i] - (1 if j == 5 and HIGH[i] > 1 else 0)):
                box(st, x0 + 1, y0 + 1, FREE + k * 16, 30, 14, 16, (i, j, k) in rusty)
        if i % 2 == 0:                                                  # the lashing bridge between bays: grey posts and a rail
            for y in range(2, B - 2, 16):
                for z in range(FREE, FREE + 52):
                    st.dot(x0, y, z, GREY[2] if z % 12 else GREY[3])
            for y in range(2, B - 2):
                st.dot(x0, y, FREE + 51, GREY[1])
    tower(st, 464, 528, 30, B - 19, FREE, 5, 16)
    funnel(st, 534, 44, FREE, 104)
    for z in range(FREE + 80, FREE + 112):                              # the radar mast on the wheelhouse
        st.dot(496, B // 2, z, GREY[1])
        st.dot(497, B // 2, z, GREY[3])
    for i in range(-10, 12):
        st.dot(496 + i, B // 2, FREE + 106, GREY[2])
    st.dot(486, B // 2, FREE + 107, RED)
    for x in range(40, 52):                                             # the anchor in its hawse
        st.dot(x, front(x), FREE + 2, NAVY[3])
    # the name, in the invented letters, big on the bow
    font, cur = {}, None
    for ln in open(os.path.join(HERE, "..", "gateways", "sign_font.txt")):
        ln = ln.rstrip("\n")
        if ln.startswith("//") or not ln:
            continue
        if ln.startswith(":"):
            cur = font.setdefault(ln[1:], [])
        else:
            cur.append(ln)
    x = 64
    for ch in "marlin":
        g = font.get(ch) or font["a"]
        for j, row in enumerate(g):
            for i, c in enumerate(row):
                if c == "#":
                    st.dot(x + i, front(x + i), FREE + 4 - j, PALE)
        x += len(g[0]) + 2
    # the ladder, down the side to a landing at the water
    lx = 400
    for k in range(2 * FREE):
        z = FREE - k // 2
        st.dot(lx + k, B, z + 6, WHITE)
        st.dot(lx + k, B, z + 1, PALE)
        st.dot(lx + k, B, z, GREY[3])
        if k % 4 == 0:
            for j in range(2, 6):
                st.dot(lx + k, B, z + j, GREY[1])
    for k in range(2 * FREE, 2 * FREE + 24):
        for j in range(4):
            st.dot(lx + k, B + 1 + j, 2, PALE if j < 3 else GREY[2])
        st.dot(lx + k, B + 4, 1, GREY[3])
    return a


def route_sheet():
    s = sea(42, 28, 8)
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    for x, y in ((17, 27), (18, 27), (17, 28), (18, 28)):               # the rock at (17, 27) moves: the ship covers it
        pr.render_meta(s, 0x170, x * 16, (y - 8) * 16)
    art = outside()
    ox, oy = 2 * 16, (19 - 8) * 16 - 16                                  # under the sand island, rows 19 to 33
    px = s.load()
    for x in range(L):                                                  # the hull's shadow and foam on the water
        hw = half(x)
        if hw < 1:
            continue
        y = oy + G + int(B / 2 + hw) + 1
        for k in range(0, 4):
            r, g, b, _ = px[ox + x, y + k]
            px[ox + x, y + k] = (max(0, r - 28), max(0, g - 28), max(0, b - 28), 255)
        if x % 16 in (2, 3, 4, 9):
            px[ox + x, y] = PALE2 + (255,)
    s.alpha_composite(art.image(), (ox, oy))
    land = (ox + 400 + 2 * FREE + 4, oy + G + B + 6)
    p = kit.person("brendan/surfing", "up") if os.path.exists(os.path.join(kit.PICS, "people", "brendan", "surfing.png")) else None
    you = kit.person("brendan/walking", "up")
    s.alpha_composite(you, (land[0], land[1] - you.height + 4))
    g = kit.person("team_aqua/aqua_member_m", "down")
    s.alpha_composite(g, (ox + 380, oy + G + B - FREE - g.height + 2))
    whole = s.copy()
    view = s.crop((land[0] - 112, land[1] - 96, land[0] + 128, land[1] + 64))          # 15 x 10 squares round the player
    d = ImageDraw.Draw(whole)
    d.rectangle((land[0] - 112, land[1] - 96, land[0] + 127, land[1] + 63), outline=(248, 216, 120), width=2)
    n, c = tiles_and_colours(art.image().convert("RGBA"))
    kit.sheet("23_ship_outside_big.png", "W7: Matt's ship on Route 312, look C made much bigger", [
        ("Route 312, x 0 to 41 and y 8 to 35: the yellow frame is one screen", whole),
        ("What the player sees at the ladder: one screen, 15 x 10 squares", view)], scale=2, cols=1,
        notes=("The owner's pick, 25 December: C, much bigger, with only part of it on screen. 36 squares long, 15 high; Route 312 is 40 wide.",
               "It sits south of the sand island, on rows 19 to 33: one rock, at (17, 27), has to move. Wavebreak Town can't see that far.",
               "Surf to the landing at the ladder's foot and step on: that warps to the deck map (sheet 24). Containers, hull and rail repeat every 16 to 64 px.",
               "About %d tiles of 8 x 8 and %d colours, sea included, for a tileset that has about 470 and three palettes free (first pass)." % (n, c)))
    return n, c


# ------------------------------------------------------------------ sheet 24: the deck map, at the player's scale
DW, DH = 44, 18                          # squares: the ship 40 long, sea round it
DG = 12 * 16                             # picture row of plan y 0 on the deck (z 0 is the deck)


def deck_map():
    """the deck seen from above, the way any outdoor map is: z 0 is the deck. The hull drops 2 squares to the sea on the near side.
    Containers in stacks of two, aisles between them, the bridge tower aft with its door, a hatch down to the hold forward"""
    W_, H_ = DW * 16, DH * 16
    s = Image.new("RGBA", (W_, H_))
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    for y in range(DH):
        for x in range(DW):
            pr.render_meta(s, 0x170, x * 16, y * 16)                    # open sea all round, as the map's border
    a = Art(W_, H_)
    top = 4 * 16                                                        # deck's far edge on the picture
    bw = 9 * 16                                                         # the deck's width in plan, 9 squares
    x0, x1 = 2 * 16, 42 * 16                                            # bow to stern

    def hw(x):
        return bw / 2 * min(1, max(0, (x - x0) / (8 * 16)) ** 0.5)

    def on(x, y):
        return abs(y + .5 - bw / 2) <= hw(x)
    st = Stage(a, top)
    deck = {(x, y) for x in range(x0, x1) for y in range(bw) if on(x, y)}

    def plate(x, y):
        if not on(x, y - 3) or not on(x, y + 3) or not on(x - 3, y) and x < x0 + 120:
            return RUST[1]                                              # worn paint at the edges
        if (x % 32 == 0 or y % 32 == 0):
            return RUST[3]                                              # the plates' welds
        if x % 64 == 17 and y % 32 == 9:
            return RUST[4]
        return RUST[2]
    side = hull_side(32)
    st.block(deck, -32, 0, plate, lambda x, z, f: side(x, z + 32, f))   # the hull, down 2 squares to the sea
    for x, y in depth.ring(deck):                                       # the rail
        for k in range(1, 9):
            if k in (4, 8) or x % 8 == 0:
                st.dot(x, y, k, GREY[1] if k == 8 else GREY[3])
    # containers: one row of stacks against the far rail (a walkway behind them would be hidden), the walkway along the near rail
    for i in range(6):
        bx = x0 + 10 * 16 + i * 64 + (16 if i >= 3 else 0)              # a gap after the third bay: a way in among them
        for row in (0, 3):
            for k in range(2 if (i + row) % 3 else 1):
                box(st, bx + 2, row * 16 + 2, k * 24, 60, 3 * 16 - 4, 24, (i + row + k) % 4 == 1)
    # the hatch down to the hold, forward of the containers
    hx = x0 + 6 * 16
    st.block(chamfer(hx, hx + 31, 3 * 16, 5 * 16 - 1, 1), 0, 6, lambda x, y: NAVY[3] if 6 < x - hx < 25 and y > 3 * 16 + 4 else GREY[1],
             lambda x, z, f: GREY[2] if f != "r" else GREY[3])
    # the bridge tower aft, its door to the passage and cabins facing the bow end of the walkway
    tower(st, x0 + 33 * 16, x0 + 39 * 16, 2 * 16, 6 * 16 - 1, 0, 3, 20, door_at=x0 + 35 * 16 + 2)
    for k in range(5):                                                  # the gate across the walkway, shut until the bridge
        st.block(chamfer(x0 + 9 * 16 + 4, x0 + 9 * 16 + 7, 6 * 16 + k * 6, 6 * 16 + k * 6 + 3, 0), 0, 14,
                 lambda x, y: GREY[1], lambda x, z, f: GREY[3] if f == "r" else GREY[2])
    for y in range(6 * 16, bw - 2):                                    # its bar, red and white like any barrier
        for dx in range(3):
            for z in (9, 10, 11):
                st.dot(x0 + 9 * 16 + 4 + dx, y, z, RED if (y // 4) % 2 else WHITE)
    im = a.image()
    s.alpha_composite(im)
    # the way through, and the people
    marks = []
    ppl = [("brendan/walking", x0 + 30 * 16, top + bw - 24, "up", "the ladder from Route 312 arrives here"),
           ("team_aqua/aqua_member_m", x0 + 35 * 16, top + 6 * 16, "down", None),
           ("team_aqua/aqua_member_f", x0 + 20 * 16, top + 7 * 16, "left", None),
           ("team_aqua/aqua_member_m", x0 + 7 * 16, top + 3 * 16, "right", None)]
    matt = os.path.join(kit.PICS, "people", "team_aqua", "archie.png")
    for n, x, y, f, note in sorted(ppl, key=lambda p: p[2]):
        p = kit.person(n, f)
        s.alpha_composite(p, (x, y - p.height + 16))
        if note:
            marks.append((x, y, note))
    mattp = kit.person("team_aqua/aqua_member_m", "right")          # a stand-in for Matt's sprite, in the bow
    s.alpha_composite(mattp, (x0 + 2 * 16 + 8, top + 3 * 16 + 8 - mattp.height + 16))
    dry = s.copy()
    wet = rain(s.copy())
    n, c = tiles_and_colours(dry)
    kit.sheet("24_ship_deck.png", "W7: the deck map of Matt's ship, at the player's scale", [
        ("The deck: the ladder arrives aft, the tower's door leads inside, a gate shuts the bow off, Matt waits there", dry),
        ("The same in the rain (the game's own rain, and the map darkened)", wet)], scale=2, cols=1,
        notes=("44 x 18 squares, the open sea as its border. The containers stand against the far rail, the walkway runs along the near one.",
               "The way through: up the ladder, in at the tower door (passage and cabins, sheet 22), down to the hold, up to the bridge (the first",
               "mate, a chance to heal), and out again: the gate across the walkway is open now, and Matt waits in the bow by the forward hatch.",
               "Matt has no sprite of his own in the game yet (his other scenes use a grunt's), so this is a stand-in.",
               "About %d tiles of 8 x 8 and %d colours, sea included (first pass)." % (n, c)))
    return n, c


def rain(im):
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = px[x, y]
            px[x, y] = (int(r * .62), int(g * .66), int(b * .78), a)
    d = ImageDraw.Draw(im)
    for k in range(260):
        x, y = (k * 97) % im.width, (k * 53) % im.height
        d.line((x, y, x - 4, y + 8), fill=(170, 190, 220, 255))
    return im


if __name__ == "__main__":
    print("route", route_sheet())
    print("deck", deck_map())
