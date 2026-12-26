"""Whirl Sea and the Bronze Shrine, Ember Vents and the Tin Shrine, and Magma Pass.

Only the whirlpool is new art. The volcano is Fiery Path's rock and steam (Lavaridge) with Mt. Chimney's lava. The shrines are recolours.
usage: .venv/bin/python -B dev_scripts/sevii/shrine_areas.py
"""
import math, random
from sea import *
import sea_routes as SR
BRONZE = {3: (104, 64, 40), 4: (168, 104, 56), 9: (208, 152, 88), 12: (240, 208, 152), 5: (168, 104, 56), 13: (240, 208, 152), 10: (136, 136, 128), 11: (168, 168, 152)}
TIN = {14: (120, 128, 152), 13: (160, 168, 192), 12: (208, 216, 232), 4: (224, 184, 104), 5: (176, 128, 80), 6: (120, 88, 72), 11: (248, 224, 144)}
SEA, HI, MID, DARK, DEEP, FOAM, WHITE = (82, 106, 213), (106, 131, 213), (65, 90, 189), (57, 82, 156), (41, 65, 139), (139, 164, 222), (189, 205, 230)


def house(im, T, rows, x, y, over=True):
    for j, r in enumerate(rows):
        for i, v in enumerate(r): a = T.img(v, (1,)); im.paste(a, ((x + i) * 16, (y + j) * 16), a)


def whirl(n, phase=0.0):
    """a whirlpool n pixels across, in the sea's own colours. Two arms, so it looks the same turned half way round"""
    im = Image.new('RGBA', (n, n), (0, 0, 0, 0)); q = im.load(); R = n / 2
    for y in range(n):
        for x in range(n):
            dx, dy = x - n / 2 + .5, (y - n / 2 + .5) * 1.03; r = math.hypot(dx, dy); u = r / R
            if u > 1: continue
            s = (math.atan2(dy, dx) / math.pi + 1.9 * math.log(u + .12) + phase) % 1; w = .9 if n > 40 else 1.5
            if u < .16: c = DEEP
            elif s < w * 1.6 / (r * 1.3 + 1): c = WHITE if u > .45 else FOAM
            elif s < w * 3.6 / (r * 1.3 + 1): c = FOAM if u > .55 else HI
            elif u > .9: c = MID
            elif u > .55: c = DARK if s > .45 else MID
            else: c = DEEP if s > .4 else DARK
            if c: q[x, y] = c + (255,)
    return im


WHIRL0, EXIT = 0x200, 0x20C                                                      # gTileset_SeviiWhirl's whirlpool: six squares, three across (whirlpool.py)


class Whirls(Sea):
    """a sea with whirlpools in it, after Heart Gold's: three squares across and two down, solid until Whirlpool calms one"""
    def __init__(self, w, h): super().__init__(w, h); self.whirls = []; self.shut = set()

    def whirl(self, x, y):
        c = [(x + i, y + j) for j in range(2) for i in range(3)]
        assert all(0 <= a < self.w and 0 <= b < self.h and self.g[b][a] == WATER for a, b in c), ('whirlpool on something', x, y)
        for k, (a, b) in enumerate(c): self.g[b][a] = WHIRL0 + k
        self.whirls.append((x, y)); self.shut |= set(c)

    def calm(self, k):
        """what Whirlpool does to the k-th one"""
        x, y = self.whirls[k]
        for j in range(2):
            for i in range(3): self.g[y + j][x + i] = WATER; self.shut.discard((x + i, y + j))
        return self

    def open(self, x, y): return (x, y) not in self.shut and super().open(x, y)

    def picture(self, tiles=None): return draw(self.g, tiles or Tiles('sevii_whirl')).convert('RGB')


PEAK = (0x73, ROCK, 0x75, 0x73, ROCK, 0x75, 0x7B, 0x7C, 0x7D, 0x74, 0x89, ROCK, ROCK)          # rock on rock: open at the back
PEAK_ON_GRASS = (0x70, ROCK, 0x72, 0x70, ROCK, 0x72, 0x78, 0x79, 0x7A, 0x74, 0x89, ROCK, ROCK)
TREE = [[0x1D4, 0x1D5], [0x1DC, 0x1DD]]


def whirl_sea():
    """north of route D. The island sits in a ring of reefs two squares thick, square with its corners cut, like the rocks round
    Mossdeep's lagoons. Four channels cross the ring, north, south, east and west, and a whirlpool fills each, so the island can
    be seen from the route but reached only with Whirlpool (Marina gives it once the arc is over). Left and right match"""
    W, H = 40, 46; s = Whirls(W, H); cx, cy = 20, 18
    rows = lambda y, *half: {(cx + i, y + j) for j, n in enumerate(half) for i in range(-n, n + 1)}
    isle = rows(11, 4, 6, 7, 8, 8, 8, 8, 8, 8, 7, 6, 5, 4); s.islet(isle)
    for x, y in isle:
        if s.g[y][x] == ROCK and y > 13: s.g[y][x] = 1
    s.lay(rows(12, 5, 5, 5, 5, 5, 4), PEAK_ON_GRASS); s.lay(rows(13, 3, 3, 3), PEAK)
    for y in (12, 13): s.g[y][cx - 5], s.g[y][cx + 5] = 0x73, 0x75                                                   # rock behind it there, not grass
    s.g[17][cx] = 0xA7; s.g[16][cx] = 0x9F
    beach = rows(24, 4, 4, 3); s.shallows({c for c in ring(beach) if c[1] > 23}); s.lay(beach, SAND_IN_SHALLOW)
    for i in range(-4, 5): s.g[24][cx + i] = 0x19D if i == -4 else 0x19F if i == 4 else SAND
    s.g[23][cx - 1:cx + 2] = [0xAF, 0xCF, 0xCF]
    for x in (cx - 7, cx + 6): stamp(s.g, x, 16, TREE); stamp(s.g, x, 18, TREE)
    for x, y in ((-3, 19), (3, 19), (-3, 21), (3, 21)): s.g[y][cx + x] = 4
    # the ring: x 7..33, y 5..32, two thick. Channels three wide at x 19..21 (top, bottom) and two tall at y 19..20 (sides)
    top, bot, lft, rgt = 5, 31, 7, 32
    for x in (*range(9, 19, 2), *range(22, 32, 2)): s.reef((x, top)); s.reef((x, bot))
    for y in (*range(9, 19, 2), *range(21, 29, 2)): s.reef((lft, y)); s.reef((rgt, y))
    s.spire((lft + 1, top + 2), (rgt - 1, top + 2), (lft + 1, bot - 2), (rgt - 1, bot - 2))                      # the cut corners
    for x, y in ((19, top), (19, bot), (lft, 19), (rgt - 1, 19)): s.whirl(x, y)
    s.spire((2, 3), (36, 3), (3, 38), (35, 38)); s.reef((13, 37), (25, 37))
    return s


def walls(W, H, room, floor):
    """rooms sunk in the rock, as Mt. Ember's are: floor(x, y) is the square for each cell of the room"""
    g = [[ROCK] * W for _ in range(H)]; f = lambda x, y: (x, y) in room
    for y in range(H):
        for x in range(W):
            if f(x, y): g[y][x] = floor(x, y); continue
            S, N, E, WW = f(x, y + 1), f(x, y - 1), f(x + 1, y), f(x - 1, y); SE, SW, NE, NW = f(x + 1, y + 1), f(x - 1, y + 1), f(x + 1, y - 1), f(x - 1, y - 1)
            if S and E: g[y][x] = 0x7D
            elif S and WW: g[y][x] = 0x7B
            elif S: g[y][x] = 0xA9
            elif N and (E or WW): g[y][x] = 0x75
            elif N: g[y][x] = 0x7C
            elif E or WW: g[y][x] = 0x75
            elif SE: g[y][x] = 0x74
            elif SW: g[y][x] = 0x75
            elif NE: g[y][x] = 0x7B
            elif NW: g[y][x] = 0x7D
    return g


def bronze_hollow():
    """inside the island: a green hollow open to the sky, with a spring and the shrine"""
    room = blob((8, 4, 10), (6, 5, 15), (5, 6, 17), (4, 7, 18), (4, 8, 18), (4, 9, 18), (4, 10, 18), (5, 11, 17), (5, 12, 16), (7, 13, 13), (9, 14, 8), (11, 15, 4), (12, 16, 2), (12, 17, 2)); g = walls(26, 20, room, lambda x, y: 1)
    stamp(g, 17, 7, [[0xC3, 0xB1, 0xB1, 0xB2], [0xB8, 0xA1, 0xA1, 0xBA], [0xB8, 0xA1, 0xA1, 0xBA], [2, 2, 2, 2]])
    for x, y in ((4, 8), (4, 10), (6, 11), (18, 11), (16, 12), (6, 6)): stamp(g, x, y, TREE)
    for x, y in ((8, 9), (16, 10), (9, 13), (15, 9), (10, 12)): g[y][x] = 4
    g[18][12], g[18][13] = 0x7C, 0x7C; g[17][12], g[17][13] = EXIT, EXIT                                         # the way out, back to the cave mouth
    stamp(g, 12, 5, [[0x206, 0x207], [0x208, 0x209]]); stamp(g, 10, 5, [[0x20A], [0x20B]]); stamp(g, 15, 5, [[0x20A], [0x20B]])   # Tosa Reserve's shrine in bronze
    im = draw(g, Tiles('sevii_whirl')).convert('RGB')
    return g, im, (('sage', 10, 9, 0), ('brendan/walking', 13, 12, 1)), ('lugia', 13, 9)


ROOMS = {}                                                            # each cavern's floor, for the maps' collision (phase11.py)
RED, DARKROCK = 0x271, 0x308                                          # open ground on the mountain, and Fiery Path's floor
# walls round a floor, by which sides the floor is on: s n e w, s+e s+w n+e n+w, then only touching a corner: se sw ne nw
FIERY = (0x274, 0x30C, 0x307, 0x306, 0x30F, 0x30E, 0x30B, 0x30A, 0x3C1, 0x3C2, 0x3C5, 0x3C4)
RISE = (0x274, 0x269, 0x272, 0x270, 0x27A, 0x278, 0x26A, 0x268, 0x3C1, 0x3C2, 0x3C5, 0x3C4)
LAVA = (0x347, 0x3A3, 0x346, 0x3CD, 0x21D, 0x21B, 0x3A3, 0x3A3, 0x3C1, 0x3C2, 0x3A4, 0x3A4)


def side(cells, x, y, t):
    f = lambda a, b: (x + a, y + b) in cells; S, N, E, O = f(0, 1), f(0, -1), f(1, 0), f(-1, 0)
    if (E and O) or (S and N): print('too thin', x, y)
    if S: return t[4] if E else t[5] if O else t[0]
    if N: return t[6] if E else t[7] if O else t[1]
    if E: return t[2]
    if O: return t[3]
    for k, (a, b) in enumerate(((1, 1), (-1, 1), (1, -1), (-1, -1))):
        if f(a, b): return t[8 + k]


def volcano(W, H, room, lake=frozenset(), dark=True, rises=1, seed=3, steam=.1):
    """a cavern in Fiery Path's rock. Lava lies lower than the floor, so it can be in the middle of a room or against a wall"""
    r = random.Random(seed); floor, puff = (DARKROCK, (0x310, 0x311)) if dark else (RED, (0x312, 0x313)); g = [[RED] * W for _ in range(H)]; seen = set()
    for y in range(H):
        for x in range(W):
            if (x, y) in lake:
                l, e, b = (x - 1, y) in lake, (x + 1, y) in lake, (x, y + 1) in lake; g[y][x] = 0x215 if not l and not b else 0x213 if not e and not b else 0x333 if r.random() < .2 else 0x2BD; seen.add((x, y)); continue
            v = side(lake, x, y, LAVA) if lake else None
            if v is None and (x, y) in room: v = r.choice(puff) if r.random() < steam else floor
            if v is None: v = side(room, x, y, FIERY if dark else RISE)
            if v is not None: g[y][x] = v; seen.add((x, y))
    for _ in range(rises):
        new = {}
        for y in range(H):
            for x in range(W):
                if (x, y) not in seen:
                    v = side(seen, x, y, RISE)
                    if v is not None: new[x, y] = v
        for (x, y), v in new.items(): g[y][x] = v
        seen |= set(new)
    return g


def door(g, x, y): g[y][x] = 0x25E; g[y - 1][x] = 0x256


def way_out(g, x, y): stamp(g, x - 1, y, [[0x20D, 0x20E, 0x20F]])


def vents():
    """inside the mountain: a winding climb through the steam"""
    W, H = 34, 46
    room = blob((11, 5, 11), (9, 6, 17), (8, 7, 19), (8, 8, 19), (9, 9, 18), (19, 10, 8), (20, 11, 7), (21, 12, 6), (21, 13, 6), (20, 14, 7), (14, 15, 13), (8, 16, 18), (6, 17, 20), (6, 18, 20), (6, 19, 19), (6, 20, 17), *((6, y, 6) for y in range(21, 26)),
                (6, 26, 7), (7, 27, 18), (7, 28, 20), (8, 29, 20), (9, 30, 19), (9, 31, 19), (10, 32, 18), (22, 33, 6), (22, 34, 6), (22, 35, 6), (22, 36, 6), (22, 37, 5), (13, 38, 13), (12, 39, 13), (12, 40, 12), (13, 41, 9), (14, 42, 6))
    room -= blob((12, 17, 2), (12, 18, 2), (12, 19, 2)) | blob((15, 29, 2), (15, 30, 2), (15, 31, 2)) | blob((14, 6, 2), (14, 7, 2), (14, 8, 2))
    g = volcano(W, H, room, steam=.2, seed=4); door(g, 12, 4); way_out(g, 16, 43); ROOMS['vents'] = room
    for x, y in ((24, 8), (23, 13), (7, 19), (19, 18), (8, 24), (23, 28), (11, 31), (22, 39), (25, 35)): g[y][x] = 0x30D
    return g, draw(g, Tiles('lavaridge')).convert('RGB'), (('brendan/walking', 16, 41, 1), ('hiker', 23, 30, 0), ('ninja_boy', 9, 23, 0), ('black_belt', 23, 16, 0)), None


def tin_crater():
    """open sky again: a crater near the top, with steam coming up through it"""
    W, H = 28, 22
    room = blob((11, 5, 8), (7, 6, 15), (6, 7, 17), (5, 8, 18), (5, 9, 18), (5, 10, 18), (5, 11, 18), (6, 12, 17), (7, 13, 15), (8, 14, 13), (10, 15, 9))
    g = volcano(W, H, room, dark=False, rises=3, seed=8, steam=.16); door(g, 8, 5); ROOMS['tin'] = room
    for x, y in ((6, 9), (21, 9), (20, 12), (7, 12), (18, 13)): stamp(g, x, y - 1, [[0x2C5], [0x2CC]])
    for x, y in ((17, 8), (9, 11), (12, 14)): g[y][x] = 0x0E1
    stamp(g, 14, 6, [[0x3F6, 0x3F7], [0x3FE, 0x3FF]]); stamp(g, 12, 6, [[0x3B7], [0x3BF]]); stamp(g, 17, 6, [[0x3B7], [0x3BF]])     # Lavaridge's shrine, in tin in the Ember set
    im = draw(g, Tiles('sevii_ember' if os.path.isdir(os.path.join(ROOT, 'data/tilesets/secondary/sevii_ember')) else 'lavaridge')).convert('RGB')
    return g, im, (('sage', 12, 10, 0), ('brendan/walking', 15, 13, 1)), ('ho_oh', 15, 10)


def magma_pass():
    """Magma Pass: Fiery Path's steam, and a lake of Mt. Chimney's lava all down one side"""
    W, H = 41, 38
    lake = blob((15, 7, 5), (13, 8, 9), (12, 9, 11), (11, 10, 13), (11, 11, 14), (11, 12, 14), (11, 13, 13), (12, 14, 11), (13, 15, 9), (15, 16, 6))
    room = blob((31, 6, 3), (30, 7, 5), (29, 8, 6), (29, 9, 6), (29, 10, 6), (29, 11, 6), (28, 12, 7), (25, 13, 10), (24, 14, 11), (23, 15, 12), (22, 16, 12), (6, 17, 28), (6, 18, 27), (6, 19, 26), (6, 20, 25), (7, 21, 22), (8, 22, 10), (9, 23, 9), (9, 24, 8), (9, 25, 8), (9, 26, 8), (9, 27, 9), (9, 28, 16), (10, 29, 18), (11, 30, 17), (13, 31, 14), (17, 32, 6))
    room |= blob((6, 15, 5), (6, 16, 7)); room -= set(lake)
    g = volcano(W, H, room, frozenset(lake), dark=False, rises=2, seed=6, steam=.2); door(g, 32, 5); way_out(g, 19, 33); ROOMS['magma'] = room
    for x, y in ((32, 13), (8, 20), (25, 20), (10, 26), (24, 30), (14, 30)): g[y][x] = 0x0E1
    return g, draw(g, Tiles('lavaridge')).convert('RGB'), (('team_magma/maxie', 18, 18, 1), ('brendan/walking', 18, 21, 1)), None


def ember_mouth():
    """the end of the grassy path on Mt. Ember's east side, today and with the new way in"""
    a = grid('MtEmber_Exterior'); b = [r[:] for r in a]; b[19][48] = 0x25E; b[18][48] = 0x256
    return [draw(cut(g, 38, 15, 52, 33), Tiles('lavaridge')).convert('RGB') for g in (a, b)]


def check():
    import sea_maps; s = whirl_sea(); d = sea_maps.route_d()[0]; start = (25, 45); beach = (20, max(y for y in range(46) if s.g[y][20] == SAND))
    print('beach shut', beach not in s.reach(start), '| open past any one whirlpool', [beach in whirl_sea().calm(k).reach(start) for k in range(len(s.whirls))])
    print('edge with route D', [x for x in range(40) if s.open(x, 45) != d.open(x, 0)])
    return s


def steam(im, dx=0):
    """the game's own horizontal fog, blended as WEATHER_FOG_HORIZONTAL blends it"""
    f = Image.open(os.path.join(ROOT, 'graphics/weather/fog_horizontal.png')).convert('L'); lo, hi = f.getextrema(); o = im.copy(); q, p = o.load(), f.load()
    for y in range(im.height):
        for x in range(im.width):
            v = (p[(x + dx) % f.width, y % min(f.height, 64)] - lo) / max(1, hi - lo) * .42; q[x, y] = tuple(int(a * (1 - v) + b * v) for a, b in zip(q[x, y], (240, 232, 232)))
    return o


def scene(f, fog=False):
    g, im, who, m = f()
    if m: mon(im, *m)
    for p in who: person(im, *p)
    return steam(im) if fog else im


if __name__ == '__main__':
    big = lambda i, k: i.resize((i.width * k, i.height * k), 0); T = Tiles('sevii_islands'); s = check()
    # Lugia's side: the new sea on top of route D's north end
    top = s.picture(); d0, _, _ = SR.route_d(); low = draw(d0.g, T).convert('RGB').crop((0, 0, 640, 13 * 16)); person(top, 'brendan/walking', 20, 34, 1); a = Image.new('RGB', (top.width, top.height + low.height), BG); a.paste(top, (0, 0)); a.paste(low, (0, top.height))
    b = scene(bronze_hollow); K = 2; o = Image.new('RGB', (a.width * K + b.width * K + 90, a.height * K + 190), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), "Lugia: Whirl Sea and the Bronze Shrine", font=font(46, True), fill=INK); d.text((30, 84), 'New water north of the sea route between Six and Seven Island, right over the head of Soval Trench.', font=font(24), fill=SOFT)
    y = 140; o.paste(big(a, K), (30, y)); X = a.width * K + 60; o.paste(big(b, K), (X, y)); yy = y + b.height * K + 24
    for n, x, v in ((1, 20.5, 44.5), (2, 4.5, 14), (3, 22.6, 32), (4, 22, 17.6)): pin(d, int(30 + x * 32 + 34), int(y + v * 32), n)
    pin(d, X + int(13 * 32), y + int(4.4 * 32), 5)
    notes(d, X, yy, b.width * K, ((1, 'The way there', 'Straight up from the sea route, which is the strip along the bottom.'), (2, 'The ring', "Reefs all the way round, with four channels through them, north, south, east and west. A whirlpool turns in each."),
        (3, 'Whirlpool', "Marina gives you the HM once the story is over. Facing a whirlpool, it calms that one until you leave the map."), (4, 'The cave mouth', "The shrine can't be seen from the water."),
        (5, 'The Bronze Shrine', 'A green hollow in the middle of the island, open to the sky, with a spring. The sage speaks, then Lugia.')), 22)
    o.save(os.path.join(OUT, 'whirl_sea.png')); print(o.size)
    # Ho-Oh's side
    e0, e1 = (i.crop((0, 0, 14 * 16, 18 * 16)) for i in ember_mouth()); v, c = scene(vents, True), scene(tin_crater); o = Image.new('RGB', (v.width * K + c.width * K + 90, v.height * K + 900), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'Ho-Oh: Ember Vents and the Tin Shrine', font=font(46, True), fill=INK); d.text((30, 84), "A new way through the east side of Mt. Ember, in Fiery Path's rock and steam. It comes out near the top.", font=font(24), fill=SOFT)
    o.paste(big(v, K), (30, y)); X = v.width * K + 60; o.paste(big(c, K), (X, y)); yy = y + c.height * K + 24; o.paste(big(e0, 2), (X, yy + 34)); o.paste(big(e1, 2), (X + e0.width * 2 + 0, yy + 34)); w = e0.width * 2
    d.text((X, yy), 'Mt. Ember today', font=font(22, True), fill=SOFT); d.text((X + w + 6, yy), 'Once the story is over', font=font(22, True), fill=SOFT); d.line((X + w, yy + 34, X + w, yy + 34 + e0.height * 2), fill=BG, width=6)
    pin(d, X + w + int(10.5 * 32) + 34, yy + 34 + int(4.4 * 32), 1); pin(d, 30 + int(18.4 * 32), y + int(41.5 * 32), 2); pin(d, 30 + int(13.8 * 32), y + int(4 * 32), 3); pin(d, X + int(15 * 32), y + int(5.2 * 32), 4); yy += 34 + e0.height * 2 + 20
    end = notes(d, X, yy, c.width * K, ((1, 'The way in', 'The grassy path on the east side has always been a dead end with an item on it. A cave opens there once Faba is beaten.'), (2, 'Ember Vents', "A climb from side to side through thick steam, with Trainers and wild Pokémon."), (3, 'The way up', 'This door leads out into the crater.'),
        (4, 'The Tin Shrine', "A crater near the top, open to the sky, with steam coming up through the floor. The sage speaks, then Ho-Oh.")), 22)
    o = o.crop((0, 0, o.width, max(end, y + v.height * K) + 24)); o.save(os.path.join(OUT, 'ember_vents.png')); print(o.size)
