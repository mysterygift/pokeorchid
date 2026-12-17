"""The valve hall: the solver's layout as a real room, drawn with the water where it would be. Also checks, square by square, that the walkways a
person can reach are the ones the solver says.
usage: valves.py            (the sheets)      valves.py --check     (every state, on the map itself)"""
import re
import subprocess
import sys
import tempfile

import art
import art_depth
import kit
from PIL import Image, ImageDraw

R, C, FC = 2, 3, 4
NH = R * (C + 1)
TXT = open(kit.HERE + "/valves_layout.txt").read()
BITS, FROM, DOOR, HAS, STEP = map(int, re.search(r"start (\d+) from (\d+) door (\d+) has (\d+) step (\d+)", TXT).groups())
TERM = list(map(int, re.search(r"term (.*)", TXT).group(1).split()))
_w = list(map(int, re.search(r"wheels \d+\s+(.*)", TXT).group(1).split()))
WHEELS = list(zip(_w[::2], _w[1::2]))
SEA, OUTFALL, FIN, FOUT, BOILER = 1, 2, 3, 4, 5
hid = lambda r, c: r * (C + 1) + c
vid = lambda r, c: NH + r * C + c
has = lambda e: HAS >> e & 1
step = lambda e: STEP >> e & 1


def flow(bits):
    """-> {channel: 'sea' / 'fresh'}, {(valve, side): the same}, where it ends"""
    arms = lambda v: {"N": vid(v // C, v % C), "S": vid(v // C + 1, v % C), "W": hid(v // C, v % C), "E": hid(v // C, v % C + 1)}
    other = {"N": (-1, 0, "S"), "S": (1, 0, "N"), "W": (0, -1, "E"), "E": (0, 1, "W")}
    join = ({"N": "E", "E": "N", "S": "W", "W": "S"}, {"N": "W", "W": "N", "S": "E", "E": "S"})
    wet, sides, st = {}, {}, "sea"

    def enter(term):
        e = TERM.index(term)
        return e, next((v, d) for v in range(R * C) for d, x in arms(v).items() if x == e)
    e, (v, d) = enter(SEA)
    wet[e] = st
    while True:
        out = join[bits >> v & 1][d]
        sides[v, d] = sides[v, out] = st
        e = arms(v)[out]
        if not has(e):
            return wet, sides, "a blank end"
        wet[e] = st
        i, j, d2 = other[out]
        r, c = v // C + i, v % C + j
        if 0 <= r < R and 0 <= c < C:
            v, d = r * C + c, d2
        elif TERM[e] == FIN and st == "sea":
            st = "fresh"
            e, (v, d) = enter(FOUT)
            wet[e] = st
        else:
            return wet, sides, {OUTFALL: "the outfall", BOILER: "Boiler 1" if st == "fresh" else "Boiler 1's salt trap", FOUT: "the filters, wrong way", FIN: "the filters"}.get(TERM[e])


# ------------------------------------------------------------------ the room. Walkways are 7 wide and 5 deep; channels 1; valves 3 x 3 on the crossings
W, H = 37, 22
CX, CY = [8, 16, 24], [7, 13]
F, SH = 0x228, 0x229
PEOPLE = [("team_aqua/aqua_member_m", 20, 3, "down"), ("team_aqua/aqua_member_f", 4, 10, "right"), ("worker_m", 5, 15, "right"), ("scientist_1", 22, 11, "left"),
          ("team_aqua/aqua_member_m", 28, 10, "down")]


def room(bits, a=art_depth, people=True, arrows=False, player=(28, 17), facing="up"):
    m = kit.Room(W, H, "facility", F)
    for x in range(W):                                             # walls: the Aqua Hideout's
        m.block(x, 0, 0x2E0, True), m.block(x, 1, 0x221, True), m.block(x, 2, SH)
        m.block(x, H - 3, 0x259), m.block(x, H - 2, 0x2E0, True), m.block(x, H - 1, 0x221, True)
    for y in range(H):
        for x, n in ((0, 0x20A), (W - 1, 0x20A)):
            m.block(x, y, n, True)
    for x in (0, W - 1):
        m.block(x, 0, 0x211, True), m.block(x, H - 3, 0x209, True), m.block(x, H - 2, 0x210, True), m.block(x, H - 1, 0x220, True)
    for y in range(3, H - 3):
        m.block(1, y, SH)
    wet, sides, end = flow(bits)
    for y in range(2, 19):                                         # the filter bay: shut off by the rail, the tanks from the hidden base
        m.block(32, y, 0x2A4, True)
    for x in range(32, W - 1):
        m.solid[H - 3][x] = True
    m.block(1, H - 3, 0x20B)
    # channels
    for r in range(R):
        for c in range(C + 1):
            e = hid(r, c)
            if has(e):
                x0, x1 = (CX[c - 1] + 2 if c else 1), (CX[c] - 2 if c < C else 31)
                for x in range(x0, x1 + 1):
                    s = step(e) and x == (12, 12, 20, 28)[c]
                    m.art((a.steps_h if s else a.channel_h)(wet.get(e)), x * 16, CY[r] * 16, ("steps_h" if s else "ch_h", wet.get(e)), solid=["." if s and not wet.get(e) else "#"])
    for r in range(R + 1):
        for c in range(C):
            e = vid(r, c)
            if has(e):
                y0, y1 = (CY[r - 1] + 2 if r else 2), (CY[r] - 2 if r < R else H - 3)
                for y in range(y0, y1 + 1):
                    s = step(e) and y == (4, 10, 17)[r]
                    m.art((a.steps_v if s else a.channel_v)(wet.get(e)), CX[c] * 16, y * 16, ("steps_v" if s else "ch_v", wet.get(e)), solid=["." if s and not wet.get(e) else "#"])
    for v in range(R * C):
        b, x, y = bits >> v & 1, CX[v % C], CY[v // C]
        r, c = v // C, v % C
        to = "".join(d for d, e in (("N", vid(r, c)), ("E", hid(r, c + 1)), ("S", vid(r + 1, c)), ("W", hid(r, c))) if has(e))
        k = b, sides.get((v, "N")), sides.get((v, "S")), to
        m.art(a.basin(*k), (x - 1) * 16, (y - 1) * 16, ("basin", *k), solid=["###"] * 3)
    for v, q in WHEELS:
        x, y = CX[v % C] + (2 if q & 1 else -2), CY[v // C] + (1 if q & 2 else -1)
        m.art(a.wheel(bits >> v & 1), x * 16, y * 16, ("wheel", bits >> v & 1), solid=["#"])
    # the wall: Boiler 1's feed over the channel, the way through beside it, gauges and the board
    top = CX[TERM.index(BOILER) - NH]
    m.art(a.grille(wet.get(TERM.index(BOILER))), top * 16, 0, ("grille", wet.get(TERM.index(BOILER))))
    m.rows(11, 0, "2C3 2C4 2C5\n2CB 2CC 2CD\n2C6 229 2C7")
    for x, y, n in ((11, 0, 1), (12, 0, 1), (13, 0, 1), (11, 1, 1), (13, 1, 1), (11, 2, 0), (12, 2, 0), (13, 2, 0)):
        m.solid[y][x] = bool(n)
    m.solid[1][12] = end != "Boiler 1"
    if end != "Boiler 1":                                            # the shutter: two of the Facility's own steel panels
        for x in (184, 200):                                          # two leaves, half a square over: still on the 8-pixel grid
            m.im.paste(kit.meta("facility", 0x2FA), (x, 16))
        m.count("facility", 0x2FA)
    m.rows(2, 1, "230 231 232", True), m.rows(2, 2, "238 239 23A", False)
    m.rows(26, 1, "230 231 230 232", True), m.rows(26, 2, "238 239 238 23A", False)
    for x in (top + 1, top + 2):                                   # the pipe out of the grille has windows: what Boiler 1 is getting
        m.art(a.glass(wet.get(TERM.index(BOILER))), x * 16, 14, ("glass", wet.get(TERM.index(BOILER))))
    m.rows(16, 1, "224 223 224", True)
    m.rows(29, H - 3, "206 207", False)
    # filter tanks, out of the hidden base
    floor = [kit.meta("changu_base", 0x200)]
    for x in range(33, 36):
        for y in range(2, 19):
            m.block(x, y, SH if y == 2 else F, True)
    for y in (8, 11):
        m.art(a.pipe_v(), 33 * 16, y * 16, ("pipe_v",))
    for y in (6, 9, 12):
        for i in range(2):
            for j, n in enumerate((0x228, 0x238)):
                m.over(33 + i, y + j, n + i, "changu_base", floor)
    m.rows(33, 1, "230 231 232", True), m.rows(33, 2, "238 239 23A", True)
    m.rows(33, 16, "282 283\n288 289\n290 291", True)              # the hideout's machine, standing free
    for r in range(R):
        e = hid(r, C)
        m.art(a.channel_h(wet.get(e)), 32 * 16, CY[r] * 16, ("ch_h", wet.get(e)), solid=["#"])
    if people:
        for n, x, y, f in PEOPLE:
            m.who(kit.person(n, f), x, y)
        if player:
            m.who(kit.person("brendan/walking", facing), *player, solid=False)
    m.state = wet, sides, end
    return m


def arrows(m, scale=1):
    """the path of the water drawn over a picture, for the sheets only"""
    im = m.render()
    wet, _, _ = m.state
    d = ImageDraw.Draw(im)
    for e, st in wet.items():
        c = (255, 255, 255) if st == "sea" else (248, 248, 120)
        if e < NH:
            r, k = divmod(e, C + 1)
            y = CY[r] * 16 + 8
            d.line([((CX[k - 1] if k else 1) * 16 + 8, y), ((CX[k] if k < C else 32) * 16 + 8, y)], fill=c, width=3)
        else:
            r, k = divmod(e - NH, C)
            x = CX[k] * 16 + 8
            d.line([(x, (CY[r - 1] if r else 1) * 16 + 8), (x, (CY[r] if r < R else H - 2) * 16 + 8)], fill=c, width=3)
    return im


def tally():
    """how many new tiles the hall takes over all 64 settings, with the water itself left out: it runs in the layer underneath, on General's moving tiles"""
    out = {}
    for a in (art, art_depth):
        wet, tot = a.water, kit.Room(1, 1, "facility", F)
        a.water = lambda s: Image.new("RGBA", (16, 16))
        for b in range(64):
            tot.new.update(room(b, a, people=False).new)
        a.water = wet
        out[a.__name__] = tot.budget()[1]
    return out


def face_at(x, y):
    """the solver's walkway a square belongs to, or None"""
    c = sum(x > k for k in CX)
    r = sum(y > k for k in CY)
    return None if x in CX or y in CY else r * FC + c


def solver():
    with tempfile.TemporaryDirectory() as t:
        subprocess.run(["clang++", "-O2", "-std=c++17", "-o", t + "/valves", kit.HERE + "/valves.cpp"], check=True)
        return subprocess.run([t + "/valves", "solve", kit.HERE + "/valves_layout.txt"], capture_output=True, text=True).stdout


def check():
    """walk the map itself, square by square, from every state: the solver's answer has to come out again"""
    grids = {b: room(b) for b in range(64)}
    at = {v: (CX[v % C] + (2 if q & 1 else -2), CY[v // C] + (1 if q & 2 else -1)) for v, q in WHEELS}
    zones = {}
    for b, m in grids.items():
        left, z = {(x, y) for y in range(H) for x in range(W) if not m.solid[y][x]}, {}
        while left:
            s = m.reach(next(iter(left)))
            for q in s:
                z[q] = min(s)
            left -= s
        zones[b] = z
    start, door = (29, 18), (12, 2)
    touch = {b: {v: {z[q] for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if q in z} for v, (x, y) in at.items()} for b, z in zones.items()}
    s0 = (BITS, zones[BITS][start])
    d, st, ed = {s0: 0}, [s0], {}
    for s in st:
        b, z = s
        ed[s] = []
        for v in at:
            if z in touch[b][v]:
                # stand beside the wheel, turn it, and see where that square now belongs
                q = next(q for q in ((at[v][0] + 1, at[v][1]), (at[v][0] - 1, at[v][1]), (at[v][0], at[v][1] + 1), (at[v][0], at[v][1] - 1)) if zones[b].get(q) == z)
                n = (b ^ 1 << v, zones[b ^ 1 << v][q])
                ed[s].append(n)
                if n not in d:
                    d[n] = d[s] + 1
                    st.append(n)
    won = {s for s in d if flow(s[0])[2] == "Boiler 1" and zones[s[0]][door] == s[1]}
    stuck = 0
    for goal in (won, {s for s in d if zones[s[0]][start] == s[1]}):
        ok, more = set(goal), True
        while more:
            n = {s for s in d if s not in ok and any(t in ok for t in ed[s])}
            ok |= n
            more = bool(n)
        stuck += len(set(d) - ok)
    print("on the map: %d states (valves x the area you can walk), fewest turns %d, states with no way to finish or to leave: %d" % (len(d), min(d[s] for s in won), stuck))
    return stuck == 0


if __name__ == "__main__":
    if "--check" in sys.argv:
        print(solver().split("\n")[0])
        sys.exit(0 if check() else 1)
    turns = [int(t) - 1 for t in re.findall(r"TURN (\d)", solver())]
    states = [BITS]
    for v in turns:
        states.append(states[-1] ^ 1 << v)
    assert flow(states[-1])[2] == "Boiler 1", [flow(x)[2] for x in states]
    first, last = room(BITS), room(states[-1], player=(12, 4), facing="up")
    old, new, pals, blocks = first.budget()
    t = tally()
    print(first.budget(), [flow(x)[2] for x in states], t)
    kit.sheet("08_valve_hall_start.png", "Valve hall, as you find it: the sea is going straight out of the outfall", [("", first.render())], 2, notes=(
        "Dark water is sea water, pale water has been through the filters (right). Boiler 1's feed is the grille on the top wall, with two glass pipes beside it.",
        "%d tiles reused, %d new over all 64 settings, %d palettes reused." % (old, t["art_depth"], pals)))
    kit.sheet("09_valve_hall_solved.png", "Valve hall, solved: sea to the filters, fresh water to Boiler 1, and the door is open", [("", last.render())], 2, notes=(
        "%d wheel turns at the fewest. The channels the water left are dry now, outfall included." % len(turns),))
    kit.sheet("10_valve_hall_flow.png", "The way the water goes (drawn over for this sheet only). White: sea. Yellow: filtered", [("Start: %s" % flow(BITS)[2], arrows(first)), ("Solved: %s" % flow(states[-1])[2], arrows(last))], 1, 2)
    kit.sheet("11_valve_hall_steps.png", "Turn by turn: one way through", [("%d. wheel %d: water ends at %s" % (i, turns[i - 1] + 1, flow(x)[2]) if i else "start", arrows(room(x, people=False)))
                                                                              for i, x in enumerate(states)], 1, 3)
    kit.sheet("12_valve_hall_first_pass.png", "Indoor tiles: V1, then V2", [("V1", room(BITS, art).render().crop((0, 0, 592, 352))), ("V2", first.render())], 1, 2, notes=(
        "V2: the far wall of every channel shows and the near one is hidden, round basins with a turning block that throws a shadow, handwheels seen from above.",))
    floor = Image.new("RGBA", (16 * 16, 5 * 16))
    for x in range(16):
        for y in range(5):
            floor.paste(kit.meta("facility", F), (x * 16, y * 16))
    cells = []
    for n, a in (("V1", art), ("V2", art_depth)):
        im = floor.copy()
        im.alpha_composite(a.basin(0, "sea", None), (8, 8)), im.alpha_composite(a.basin(1, "sea", "fresh"), (64, 8)), im.alpha_composite(a.wheel(0), (120, 8)), im.alpha_composite(a.wheel(1), (120, 32))
        for j, st in enumerate(("sea", "fresh", None)):
            im.alpha_composite(a.channel_h(st), (144, 8 + 22 * j)), im.alpha_composite(a.channel_h(st), (160, 8 + 22 * j)), im.alpha_composite(a.steps_h(st), (176, 8 + 22 * j))
            im.alpha_composite(a.channel_v(st), (200 + 18 * j, 8)), im.alpha_composite(a.steps_v(st), (200 + 18 * j, 24)), im.alpha_composite(a.channel_v(st), (200 + 18 * j, 40))
        cells.append((n, im))
    kit.sheet("13_valve_tiles_close.png", "The new pieces, close up", cells, 4)
