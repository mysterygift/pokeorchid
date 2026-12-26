"""W7, phase C: the deck of Matt's ship (docs/orchid/water_plant_w7.md, part 2, rows 1 and 2). The squares, the two cranes and the proof.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_deck.py          the deck's squares, printed, and the proof

The deck map is 50 x 21: the ship (sheet 24b, ship_v2.py) 46 squares long from x 2, its deck rows 5 to 12, the bow tapering west of x 13
and the stern east of x 42. Arriving by the ship's ladder amidships (the rail's gap at x 30), the player is on the near walkway (rows 11
and 12), which runs forward to a gate short of the bow (x 13, shut until the engine room's switchboard powers it). North of it stand the
container stacks: the cold storage's containers (the owner, 25 December 2026: "the cargo containers on the ship can be the same ones found
in the cold storage map"), two high, their tops walked on at elevation 5 (under the cranes' top layer), climbed by a ladder up a bay's
front. The bays, west to east: A (x 10 to 13, its ladder down to the bow's side of the gate), B (x 16 to 20, no ladder, the only one
reaching the far rail), C (x 23 to 27, its ladder up from the walkway); then a stack three high and a row of single boxes (scenery: no
ladder), then the tower aft. A and C stand a square short of the far rail, so a far walkway (row 5) runs behind them, cut by B.

Two gantry cranes stand over the aisles between the bays (aisle 1, x 14 and 15; aisle 2, x 21 and 22). Each carries one box, two high,
for good, and steps it round three yellow-marked places across the ship, one step a press of A at a control on its near legs (Inka Gym's
rule: if the next place has someone in it, it stays put and buzzes). Low: in the aisle's mouth, its top level with the bays' front row of
tops. High: further in, its top level with their back rows; the aisle's mouth is open below it. Either bridges the bays on either side.
Crane 2's third place is out on the near walkway, which it blocks; crane 1's is far back, across the far walkway, its top level with B's
alone. Crane 2's box starts out, so the player comes aboard to find the way forward shut by it; crane 1's control is beyond it. Crane 1's
box bridges A and B, crane 2's B and C, and only C has a ladder up from the walkway, and only A one down past the gate: so it takes both
cranes, the walk between their controls, and the walk back to C. Crane 2 has a control on each leg, so whoever comes up the forward
hatch to find the cranes put back can, with the gate powered, walk aft and move its box from the west.

The forward hatch (bow, x 8) goes down to the hold; the hold's short cut comes up by a hatch at the stern (x 46, row 10); the tower's door (x 39,
row 11) opens with the switchboard's power. Never locked in: the ship's ladder is always reachable from the aft deck; the cranes go back
to their starting places when the player leaves, and anyone left on the bow then has the hatch and the hold's short cut back aft."""
import os
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]

W, H = 50, 21
SHIP_X = 2                                    # the ship's first column on the map
LEN = 46
GROUND, ROOF = 3, 5                           # elevations: the deck, the tops of the stacks
ARRIVE = (30, 12)                             # the top of the ship's ladder: a south arrow warp down to Route 312's landing
LADDER_GAP = (30, 13)                         # the rail's gap, the ladder's top drawn in it
LANDING_ROW = 19                              # the ship's ladder's landing at the waterline, under the gap (Route 312's warp)
HATCH = (8, 8)                                # forward, down to the hold (MB_LADDER)
SHORTCUT = (46, 10)                           # aft, by the stern, up from the hold's short cut (MB_LADDER)
TOWER_DOOR = (39, 11)                         # into the passage; shut without power
GATE = ((13, 11), (13, 12))                   # across the near walkway, short of the bow; shut without power

# bays: (x0, x1, top rows y0..y1, tiers, colour, ladder column or None). Two high: tops, then Mid and Bot rows below them
BAYS = [
    ("A", 10, 13, 6, 8, 2, "Navy", 11),
    ("B", 16, 20, 5, 8, 2, "Rust", None),
    ("C", 23, 27, 6, 8, 2, "Green", 25),
    ("D", 29, 32, 5, 7, 3, "Amber", None),       # three high: scenery
    ("E", 33, 35, 5, 9, 1, "Rust", None),        # one high: scenery
]
# the cranes: the aisle's two columns, its controls (the feet of its near legs, on the walkway's front row: worked from the row behind,
# facing down), the box's
# colour, and its places in the order it steps round them: (name, the box's top row; its Mid and Bot rows are the two below)
CRANES = {1: ((14, 15), ((16, 12),), "Amber", (("far", 5), ("lo", 8), ("hi", 6))),
          2: ((21, 22), ((23, 12), (20, 12)), "Navy", (("out", 10), ("lo", 8), ("hi", 6)))}
START = {1: 0, 2: 0}                          # crane 1's box far back, crane 2's out on the walkway
NUDGE = (26, 11)                              # the grunt by the cranes, on the walkway
WATCH = (35, 11)                              # the grunt on watch by the ship's ladder, facing west
ROOF_GRUNT = (18, 5)                          # a grunt up on B, facing south: every way across B passes before her


def _ref():
    import ship_v2 as V
    d = open(V.REF, "rb").read()
    raw = struct.unpack("<%dH" % (len(d) // 2), d)
    return raw, V


def deck_cells():
    """the squares with deck under them (bow, straight side, stern), from the S.S. Anne reference's own collision"""
    raw, V = _ref()

    def ref_open(x, y):
        v = raw[y * V.AW + x]
        return not v >> 10 & 3 and v & 1023 != V.SEA_FRLG or v & 1023 in V.FURNITURE
    out = set()
    for i in range(LEN):
        if i < 11:
            src = i
        elif i >= LEN - 6:
            src = 10 - (i - (LEN - 6))
        else:
            src = None
        for y in range(4, 13):
            ok = (5 <= y <= 12) if src is None else ref_open(src, y)
            if ok:
                out.add((SHIP_X + i, y))
    return out


def box_cells(crane, place):
    """the box's squares at a place: {(x, y): 'top' | 'side'}"""
    xs, _, _, places = CRANES[crane]
    t = places[place][1]
    return {**{(x, t): "top" for x in xs}, **{(x, y): "side" for x in xs for y in (t + 1, t + 2)}}


def base_grid():
    """{(x, y): kind} with kinds 'deck', 'top', 'side', 'ladder', 'solid' (anything else is the sea, the rail or the hull)"""
    g = {q: "deck" for q in deck_cells()}
    for name, x0, x1, y0, y1, tiers, colour, ladder in BAYS:
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                g[x, y] = "top" if tiers == 2 else "side"
            for y in range(y1 + 1, y1 + 1 + tiers):
                g[x, y] = "ladder" if x == ladder else "side"
    for q in GATE:
        g[q] = "solid"
    for xs, ctrls, _, _ in CRANES.values():
        for q in ctrls:
            g[q] = "solid"
        g[xs[0] - 1, 12] = g[xs[1] + 1, 12] = "solid"                  # the near legs' feet, with a control or not
    for q in (TOWER_DOOR, SHORTCUT, HATCH, NUDGE, WATCH):
        if q in (TOWER_DOOR,):
            g[q] = "solid"
    for y in range(5, 12):                                             # the tower, aft (x 37 to 42), down to its front's foot (row 11)
        for x in range(37, 43):
            g[x, y] = "solid"
    for y in range(5, 10):                                             # the funnel beside it, and the deck it hides
        for x in range(43, 46):
            if (x, y) in g:
                g[x, y] = "solid"
    g[TOWER_DOOR] = "solid"
    g[HATCH] = "hatch"
    g[SHORTCUT] = "hatch"
    for x, y in (NUDGE, WATCH, ROOF_GRUNT):                           # people stand where they stand
        g[x, y] = "solid"
    return g


def grid_for(places, gate=False, door=False):
    g = dict(base_grid())
    for c, p in places.items():
        for q, k in box_cells(c, p).items():
            g[q] = k
    if gate:
        for q in GATE:
            g[q] = "deck"
    if door:
        g[TOWER_DOOR] = "door"
    return g


def at_control(c, q):
    return any(q == (x, y - 1) for x, y in CRANES[c][1])


def level(k):
    return {"deck": GROUND, "hatch": GROUND, "door": GROUND, "top": ROOF, "ladder": 0}.get(k)


def moves(g, q, el):
    """the squares a step from q reaches, with the elevation the player has after it (the game's rule: a square of elevation 0 lets
    anyone on and anyone off; otherwise the heights must match)"""
    x, y = q
    for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
        k = g.get(n)
        lv = level(k) if k else None
        if lv is None:
            continue
        if el and lv and lv != el:
            continue
        yield n, lv or 0


def reach(g, start, el=GROUND):
    seen, todo = {(start, el)}, deque([(start, el)])
    while todo:
        q, e = todo.popleft()
        for n, ne in moves(g, q, e):
            if (n, ne) not in seen:
                seen.add((n, ne))
                todo.append((n, ne))
    return seen


def solve(use=(1, 2), gate=False, start_places=None, start=None, goal=None, trail=None):
    """breadth first over (player square, elevation, crane places): a press at a crane's control (from the square above it, facing
    down) steps its box to the next place unless the player is in it. Won: the bow's side of the gate (the hatch). Returns
    (won, presses, steps, path, states, trapped)"""
    p0 = dict(START if start_places is None else start_places)
    s0 = (start or ARRIVE, GROUND, p0[1], p0[2])
    goal = goal or HATCH
    prev, todo, won = {s0: None}, deque([s0]), None
    while todo:
        s = todo.popleft()
        q, el, a, b = s
        g = grid_for({1: a, 2: b}, gate)
        if q == goal:
            won = s
            break
        nxt = [((n, ne, a, b), "walk") for n, ne in moves(g, q, el)]
        for c in use:
            if at_control(c, q):
                pl = {1: a, 2: b}
                np = (pl[c] + 1) % len(CRANES[c][3])
                if q not in box_cells(c, np):
                    pl[c] = np
                    nxt.append(((q, el, pl[1], pl[2]), "press %d" % c))
        for t, how in nxt:
            if t not in prev:
                prev[t] = (s, how)
                todo.append(t)
    path, states = [], [won]
    s = won
    while s and prev[s]:
        s, how = prev[s]
        path.append(how)
        states.append(s)
    path.reverse()
    if trail is not None:                                               # the states along the way, start to end (the emulator's play)
        trail += [t for t in reversed(states) if t]
    trapped = []
    for st in prev:                                                     # from every state reached, the ship's ladder is reachable again
        if not back_to_ladder(st, use):
            trapped.append(st)
    presses = sum(1 for p in path if p.startswith("press"))
    return bool(won), presses, len(path) - presses, path, len(prev), trapped


def back_to_ladder(s, use):
    q, el, a, b = s
    seen, todo = {s}, deque([s])
    while todo:
        q, el, a, b = todo.popleft()
        if q == ARRIVE:
            return True
        g = grid_for({1: a, 2: b})
        nxt = [(n, ne, a, b) for n, ne in moves(g, q, el)]
        for c in use:
            if at_control(c, q):
                pl = {1: a, 2: b}
                np = (pl[c] + 1) % len(CRANES[c][3])
                if q not in box_cells(c, np):
                    pl[c] = np
                    nxt.append((q, el, pl[1], pl[2]))
        for t in nxt:
            if t not in seen:
                seen.add(t)
                todo.append(t)
    return False


# ------------------------------------------------------------------ the picture (sheet 24b's ship, the cold storage's containers)
COLD = None


def cold(name):
    """one of the cold storage's container blocks, by its label, drawn as the cold storage has it"""
    global COLD
    import re
    import kit
    if COLD is None:
        lab = {m.group(1): int(m.group(2), 16) for m in re.finditer(r"METATILE_ColdStorage_(\w+)\s+(0x[0-9A-F]+)",
                                                                    open(kit.ROOT + "/include/constants/metatile_labels.h").read())}
        COLD = (kit.tsio.Pair("primary/building", "secondary/cold_storage"), lab)
    from PIL import Image
    pr, lab = COLD
    im = Image.new("RGBA", (16, 16))
    pr.render_meta(im, lab[name], 0, 0)
    return im


ROW_COLOURS = {"A": ("Navy", "Green", "Navy"), "B": ("Rust", "Amber", "Rust", "Navy"), "C": ("Green", "Rust", "Green"),
               "D": ("Amber", "Navy", "Amber"), "E": ("Rust", "Green", "Navy", "Amber", "Rust")}


def containers(im, x0, x1, y0, y1, tiers, colours):
    """a bay in the cold storage's grammar: a row of tops for each container behind the front one, then its long side, a row a tier"""
    def row(y, part, colour):
        for x in range(x0, x1 + 1):
            pos = "L" if x == x0 else "R" if x == x1 else "M"
            im.alpha_composite(cold("%s_H_%s_%s" % (colour, part, pos)), (x * 16, y * 16))
    for k, y in enumerate(range(y0, y1 + 1)):
        row(y, "Top", colours[k % len(colours)])
    front = colours[(y1 - y0) % len(colours)]
    for t in range(tiers):
        row(y1 + 1 + t, "Mid" if t < tiers - 1 else "Bot", front)


def ladder(im, x, y_top, y_bot):
    """a steel ladder up a bay's front, from the deck to its top: two rails and a rung every 3 px, in the ship's greys"""
    from ship_out import GREY, PALE
    px = im.load()
    for y in range(y_top * 16 - 3, (y_bot + 1) * 16):
        for rx, c in ((x * 16 + 3, GREY[1]), (x * 16 + 4, GREY[3]), (x * 16 + 11, GREY[1]), (x * 16 + 12, GREY[3])):
            px[rx, y] = c + (255,)
        if y % 3 == 0:
            for i in range(5, 11):
                px[x * 16 + i, y] = (PALE if i < 8 else GREY[0]) + (255,)
            for i in range(5, 11):
                if y + 1 < im.height:
                    px[x * 16 + i, y + 1] = GREY[3] + (255,)


def ship_ladder(im, x, y_rail, y_landing):
    """the ship's own ladder, straight up the hull from a landing at the waterline to the gap in the rail (the owner, 25 December 2026:
    "the ladder on the ship should run straight upwards not at an angle"): two rails, rungs every 3 px, the landing a steel grating"""
    from ship_out import GREY, PALE, WHITE
    px = im.load()
    X = x * 16
    for y in range(y_rail * 16 + 2, y_landing * 16 + 6):
        for rx, c in ((X + 2, WHITE), (X + 3, GREY[2]), (X + 12, PALE), (X + 13, GREY[3])):
            px[rx, y] = c + (255,)
        if y % 3 == 0:
            for i in range(4, 12):
                px[X + i, y] = (WHITE if i < 7 else PALE) + (255,)
                px[X + i, y + 1] = GREY[3] + (255,)
    Y = y_landing * 16
    for j in range(5, 12):                                              # the landing: lit edge, grating, its dark front
        for i in range(0, 16):
            c = PALE if j == 5 else GREY[3] if j >= 10 else GREY[1] if (i + j) % 3 else GREY[2]
            px[X + i, Y + j] = c + (255,)
    for i in (1, 14):                                                   # its posts down into the water
        for j in range(12, 16):
            px[X + i, Y + j] = GREY[3] + (255,)


def ladder_top(im):
    """on the deck map: the ladder's top hooked over the gap in the near rail, where the player goes down"""
    from ship_out import GREY, PALE, WHITE
    px = im.load()
    x, y = LADDER_GAP
    X, Y = x * 16, y * 16
    for j in range(0, 16):
        for rx, c in ((X + 2, WHITE), (X + 3, GREY[2]), (X + 12, PALE), (X + 13, GREY[3])):
            px[rx, Y + j] = c + (255,)
        if j % 3 == 1:
            for i in range(4, 12):
                px[X + i, Y + j] = (WHITE if i < 7 else PALE) + (255,)
    for i in range(2, 14):                                              # the hooks over the rail's top
        px[X + i, Y - 1] = GREY[3] + (255,)


def marks(im):
    """the yellow paint where each crane sets its box down: the outline of its foot on the deck"""
    from ship_out import SAND
    px = im.load()
    for c, (xs, _, _, places) in CRANES.items():
        for name, t in places:
            X0, X1, Y0, Y1 = xs[0] * 16 + 1, xs[1] * 16 + 14, (t + 1) * 16 + 1, (t + 2) * 16 + 14
            for x in range(X0, X1 + 1):
                for y in (Y0, Y1):
                    px[x, y] = SAND[0] + (255,)
            for y in range(Y0, Y1 + 1):
                for x in (X0, X1):
                    px[x, y] = SAND[0] + (255,)


def hatch(im, x, y, lid=True):
    """a small hatch down a ladder: a raised steel coaming in the square, the dark of the hold and the ladder's top rungs in it; its
    lid stood up behind, in the square above"""
    from ship_out import GREY, PALE, NAVY
    px = im.load()
    X, Y = x * 16, y * 16
    for j in range(2, 15):
        for i in range(1, 15):
            edge = j in (2, 3) or i in (1, 2) or j in (13, 14) or i in (13, 14)
            c = (PALE if j in (2, 3) or i in (1, 2) else GREY[1] if j < 13 else GREY[3]) if edge else NAVY[3]
            px[X + i, Y + j] = c + (255,)
    for j in range(6, 13, 3):
        for i in range(5, 11):
            px[X + i, Y + j] = GREY[2] + (255,)
    if lid:
        for j in range(4, 17):
            for i in range(1, 15):
                c = GREY[3] if j == 16 else PALE if i in (1, 2) or j == 4 else GREY[0] if i < 13 else GREY[2]
                px[X + i, Y - 16 + j] = c + (255,)


def gate(im, shut=True):
    """the gate across the near walkway: the cold storage's own barred gate in each of its squares, or the deck as it is"""
    if shut:
        for q in GATE:
            im.alpha_composite(cold("Gate"), (q[0] * 16, q[1] * 16))


def door(im, open_=False):
    """the tower's door, at the foot of its front: steel, a dark seam, a dead lamp over it; open, the dark of the passage behind"""
    from ship_out import GREY, PALE, NAVY, RED
    px = im.load()
    X, Y = TOWER_DOOR[0] * 16, TOWER_DOOR[1] * 16
    for j in range(1, 16):
        for i in range(2, 14):
            frame = i in (2, 13) or j == 1
            if frame:
                c = GREY[3]
            elif open_:
                c = NAVY[3]
            else:
                c = GREY[0] if i < 8 else GREY[1]
                if i == 8:
                    c = GREY[3]
            px[X + i, Y + j] = c + (255,)
    if not open_:
        for i in (6, 9):
            px[X + i, Y + 9] = GREY[3] + (255,)
    lamp = RED if open_ else GREY[2]
    for i in range(6, 10):
        px[X + i, Y - 2] = lamp + (255,)


def tower(im):
    """sheet 24b's bridge tower and funnel aft, from ship_v2's own drawing, at its place on the deck map"""
    import ship_v2 as V
    from ship_out import Art
    from depth import Stage
    a = Art(im.width, im.height)
    st = Stage(a, V.DECK_Y0 + 12)
    V.tower(st, (35 + SHIP_X) * 16, (41 + SHIP_X) * 16 - 1, 8, 100, 4)
    im.alpha_composite(a.image())


def crane_top(c, place):
    """a gantry crane over its aisle, on its own layer (drawn over the player): a leg each side at each rail, the beam across the ship
    high over the stacks, the trolley over its box and the hoist's cable down to it. Yellow, lit left"""
    from PIL import Image
    from ship_out import Art, SAND, RUST, NAVY, PALE, GREY
    from depth import Stage, chamfer
    import ship_v2 as V
    xs, _, _, places = CRANES[c]
    im = Image.new("RGBA", (W * 16, H * 16))
    a = Art(im.width, im.height)
    st = Stage(a, V.DECK_Y0 + 12)
    yel, yel2, yel3 = SAND[0], SAND[1], RUST[3]
    h = 64
    L, R = xs[0] * 16 - 3, xs[1] * 16 + 16                             # the legs' posts, just outside the aisle
    for y in (1, 108):                                                  # far rail, near rail: plan y (0 the far rail's inner edge)
        for x in (L, R):
            st.block(chamfer(x, x + 2, y, y + 2, 0), 0, h, lambda X, Y: yel, lambda X, z, f: yel if f == "l" else yel2 if f == "f" else yel3)
        for k in range(R - L + 3):                                      # the cross brace at each end, under the beam
            st.dot(L + k, y + 2, h - 6, yel2)
    for y in range(1, 111):                                             # the beam: two girders along it, and a lattice between
        for x in range(L, R + 3):
            girder = x - L in (0, 1) or R + 2 - x in (0, 1)
            lattice = (y + (x - L)) % 10 in (0,) or (y - (x - L)) % 10 in (0,)
            if girder or lattice:
                st.dot(x, y, h + 3, yel if x < (L + R) // 2 else yel2)
                st.dot(x, y, h + 2, yel3)
    t = dict(places)[places[place][0]]                                  # the trolley, over its box: the box's foot is the row t + 2
    py = (t + 3) * 16 - (V.DECK_Y0 + 12) - 8
    cx = (L + R + 2) // 2
    st.block(chamfer(cx - 7, cx + 7, py - 5, py + 5, 1), h - 2, h + 8, lambda X, Y: PALE,
             lambda X, z, f: NAVY[2] if f == "f" and h + 1 < z < h + 5 else PALE if f != "r" else GREY[2])
    for x, y in CRANES[c][1]:                                           # each control: a grey box on the leg, a green lamp
        cx0 = x * 16 + 3 if x * 16 + 8 > L + 8 else x * 16 + 6
        st.block(chamfer(cx0, cx0 + 7, 104, 107, 1), 3, 13, lambda X, Y: GREY[0],
                 lambda X, z, f, cx0=cx0: (78, 185, 98) if z in (9, 10) and cx0 + 2 <= X <= cx0 + 4 and f == "f" else GREY[1] if f != "r" else GREY[3])
    for z in range(40, h - 2):                                          # the hoist's cables, to just over the box's top
        st.dot(cx - 3, py + 5, z, NAVY[3])
        st.dot(cx + 3, py + 5, z, NAVY[3])
    st.block(chamfer(cx - 8, cx + 8, py + 3, py + 7, 0), 36, 40, lambda X, Y: yel, lambda X, z, f: yel2 if f != "r" else yel3)
    im.alpha_composite(a.image())
    return im


def wet_cells():
    """the squares where the sea shows: outside the ship, or in its outline"""
    import ship_v2 as V
    from ship_rooms import ship_tone
    ship = V.waterline(ship_tone(V.render_ship()))
    a = ship.getchannel("A").load()
    out = set()
    for y in range(H):
        for x in range(W):
            sx = (x - SHIP_X) * 16
            if not 0 <= sx < ship.width or y * 16 >= ship.height or any(a[sx + i, y * 16 + j] < 255 for j in range(16) for i in range(16)):
                out.add((x, y))
    return out


def picture(places=None, gate_open=False, door_open=False):
    """(the deck under the player, the cranes over the player) for one state: the boxes at `places`, the gate and door as given"""
    from PIL import Image
    import ship_v2 as V
    from ship_rooms import ship_tone
    places = dict(START if places is None else places)
    ship = V.waterline(ship_tone(V.render_ship()))
    im = V.sea(W, H)
    im.alpha_composite(ship, (SHIP_X * 16, 0))
    marks(im)
    for name, x0, x1, y0, y1, tiers, colour, lad in BAYS:
        containers(im, x0, x1, y0, y1, tiers, ROW_COLOURS[name])
        if lad is not None:
            ladder(im, lad, y1 + 1, y1 + tiers)
    for c, p in places.items():
        xs, _, colour, pl = CRANES[c]
        t = pl[p][1]
        containers(im, xs[0], xs[1], t, t, 2, (colour,))
    ladder_top(im)
    ship_ladder(im, LADDER_GAP[0], LADDER_GAP[1], LANDING_ROW)
    hatch(im, *HATCH)
    hatch(im, *SHORTCUT)
    gate(im, not gate_open)
    tower(im)
    door(im, door_open)
    top = Image.new("RGBA", im.size)
    for c, p in places.items():
        top.alpha_composite(crane_top(c, p))
    return im, top


def show(places=None, gate=False):
    g = grid_for(places or START, gate)
    ch = {"deck": ".", "top": "=", "side": "#", "ladder": "H", "solid": "X", "hatch": "O", "door": "D"}
    rows = []
    for y in range(H):
        rows.append("%2d " % y + "".join(ch.get(g.get((x, y)), " ") if (x, y) != ARRIVE else "@" for x in range(W)))
    return "\n".join(rows)


def proof():
    print(show())
    won, presses, steps, path, states, trapped = solve()
    print("the deck: %s, %d presses, %d steps, %d states, %d shut in" % ("won" if won else "NOT WON", presses, steps, states, len(trapped)))
    print("  presses in order:", [p for p in path if p.startswith("press")])
    ok = won and not trapped
    for use in ((1,), (2,)):
        w = solve(use)[0]
        print("  with crane %s alone: %s" % (use[0], "won" if w else "gets nowhere"))
        ok = ok and not w
    w = solve((1, 2), gate=True, start=HATCH, goal=ARRIVE)
    print("  up the forward hatch, the cranes put back, the gate powered: %s, %d presses" % ("aft to the ship's ladder" if w[0] else "STUCK", w[1]))
    ok = ok and w[0]
    w = solve((1, 2), gate=False, start=HATCH, goal=ARRIVE)[0]
    print("  ... the gate unpowered: %s" % ("aft to the ship's ladder" if w else "stays on the bow (back down the hatch, and the hold's short cut)"))
    reach_start = {q for q, e in reach(grid_for(START), ARRIVE)}
    first = [c for c in (1, 2) if any(at_control(c, q) for q in reach_start)]
    print("  controls reachable on arrival: crane %s only" % first)
    ok = ok and first == [2]
    return ok


if __name__ == "__main__":
    sys.exit(0 if proof() else 1)
