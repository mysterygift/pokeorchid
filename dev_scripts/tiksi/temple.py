"""The Tiksi Temple on Mt. Drake's summit (phase 9): gTileset_TiksiTemple, the broken stair above the clouds and the hall at the top of it.

Both maps are painted as whole pictures and then cut into squares, so the pieces always meet. Four planes: cloud or water at the back, stone on it, then whatever stands taller than a person.

  STAIR, HALL   ' ' cloud, '.' floor, '#' the face of a terrace, 'h' handholds on it, 'S' steps, 'C' 'B' 'D' a column, a broken one and a stump (left foot of two squares), 'F' a fallen drum, 'r' rubble,
                '~' the pool, 'v' the way down, '^' the way up

usage: .venv/bin/python -B dev_scripts/tiksi/temple.py [--first] <folder>         draws both maps (--first: the first pass, before the depth pass)
       .venv/bin/python -B dev_scripts/tiksi/temple.py --install
"""
import math, os, random, struct, sys
from cavern import Derived, MB, ROOT, picture, snap, write_map
from holds import HOLDS
import tsio
from PIL import Image
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tile_depth'))
from depth import Stage, turned

SECOND = '--first' not in sys.argv
STONE, CLOUD, POOL = 7, 8, 9
PALS = {STONE: [(0, 0, 0), (240, 240, 248), (216, 216, 232), (192, 192, 212), (164, 164, 190), (130, 126, 158), (98, 90, 126), (66, 58, 94), (44, 36, 68), (176, 184, 168), (136, 148, 136), (228, 220, 200), (200, 188, 172)],
        CLOUD: [(0, 0, 0), (248, 248, 255), (232, 236, 250), (216, 220, 246), (196, 204, 238), (172, 182, 226), (148, 158, 210), (120, 130, 188)],
        POOL: [(0, 0, 0), (200, 224, 248), (96, 120, 184), (72, 96, 168), (64, 80, 152), (44, 56, 116), (30, 36, 82), (20, 22, 56), (232, 224, 200), (184, 168, 136), (128, 108, 88), (192, 192, 212), (164, 164, 190), (130, 126, 158), (98, 90, 126), (66, 58, 94)]}

STAIR = """
                        
                        
                        
                        
        C..^^..C        
       .........        
     .............      
    C.............C     
   ................     
   .................    
   .................    
   SSS##############    
   SSS##############    
   SSS##############    
   .................    
  ..................    
  ...D..........C...    
  ...............r..    
  ...........F......    
  ...r..............    
   .................    
   ##h##############    
   ##h#####SS#######    
    #h####SSSS#####     
    ...............     
   C................C   
   ..................   
    ................    
     ..............     
      ####SSSS####      
      ####SSSS####      
          SSSS          
          SSSS          
       ..........       
      C..........B      
       ...........      
       ..........       
        ...vv...        
                        
"""

HALL = """
                          
                          
                          
        ..........        
     C..............C     
    ..................    
   ....................   
   ......~~~~~~~~......   
   ......~~~~~~~~......   
   C.....~~~~~~~~....B.   
   ......~~~~~~~~......   
   ......~~~~~~~~......   
   ....................   
   ....................   
   ########SSSS########   
   C.................C.   
   ....................   
   ....................   
   ....................   
   ....................   
   ..........*.........   
   B.................C.   
   ....................   
   ....................   
   ....................   
   C.................D.   
   ............F.......   
    ..................    
    ..................    
     ................     
       ............       
         ...vv...         
                          
                          
                          
"""


class Plane:
    def __init__(s, w, h): s.w, s.h, s.px = w, h, [[None] * w for _ in range(h)]
    def set(s, x, y, v):
        if 0 <= x < s.w and 0 <= y < s.h: s.px[y][x] = v
    put = set


# ---- the materials ------------------------------------------------------------------------------------------------------------------------
CW, CH = 64, 64


def clouds():
    """64 x 64, repeating both ways: banks of cloud from above, lit from the top left, the farther ones behind"""
    o = [[5] * CW for _ in range(CH)]; R = random.Random(11); puffs = []
    if not SECOND:
        for y in range(CH):
            for x in range(CW): o[y][x] = 3 if math.sin(x / 10.2) + math.sin(y / 5.1 + math.sin(x / 10.2)) > 0 else 5
        return o
    for row in range(8):                                                                     # big banks and small ones, never in straight rows
        x = R.randint(0, 9); end = x + CW - 5
        while x < end:
            r = R.choice((9, 10, 12, 14, 16)); puffs.append((int(row * 8 + 4 * math.sin(x * 2 * math.pi / CW + row)), x, r)); x += r + R.randint(2, 7)
    for y, x, r in sorted(puffs + [(y - CH, x, r) for y, x, r in puffs]):
        for j in range(-r, r + 1):
            for i in range(-r, r + 1):
                d = math.hypot(i, j * 1.25)
                if d > r: continue
                lit = (i * .55 + j * 1.0) / r + (.18 if d > r - 1.2 else 0)
                v = 1 if lit < -.55 else 2 if lit < -.1 else 3 if lit < .42 else 4 if lit < .85 else 5
                if -CH * .5 <= y + j or True: o[(y + j) % CH][(x + i) % CW] = v
    return o


def floor(x, y):
    """slabs 32 x 16, every other row shifted half a slab"""
    r = y // 16; u, v = (x + 16 * (r % 2)) % 32, y % 16
    if not SECOND: return 5 if v == 15 or u == 31 else 3
    if v == 15 or u == 31: return 5 if (x * 7 + y * 3) % 11 else 4
    if v == 0 or u == 0: return 2
    if v == 14 or u == 30: return 4
    return 3


def brick(x, y, depth):
    """a terrace's face. depth: rows down from its lip"""
    if depth == 0: return 1
    if depth == 1: return 2
    if depth == 2: return 6
    r = depth // 8; u, v = (x + 8 * (r % 2)) % 16, depth % 8
    if not SECOND: return 6 if v == 7 or u == 15 else 5
    if v == 7 or u == 15: return 7
    base = 4 if depth < 16 else 5
    return base - 1 if v == 0 or u == 0 else base + 1 if v == 6 or u == 14 else base


JAG = (0, 0, 0, 1, 3, 4, 4, 4, 3, 3, 1, 1, 1, 2, 2, 0)


def steps(x, y):
    """four steps to a square: a lit tread, its worn edge, the riser in shade"""
    v = y % 4
    if not SECOND: return 2 if v < 2 else 5
    return (2, 3, 5, 6)[v] if (x * 5 + y // 4 * 3) % 16 else (3, 4, 5, 6)[v]


def column(h, broken=False, seed=1):
    """-> Plane 40 wide; the foot's middle is at (20, bottom - 8). h px tall"""
    H = h + 26; a = Plane(40, H)
    if not SECOND:
        for y in range(4, H - 4):
            for x in range(9, 31): a.px[y][x] = 2 if x < 12 else 5 if x > 27 else 3
        return a
    st = Stage(a, H - 9); cols = (1, 2, 3, 4, 5, 6); R = random.Random(seed)
    def flute(x, y, z, i):
        u = int((math.degrees(math.asin(max(-1, min(1, (x - 19.5) / 10.5)))) + 90) // 18)
        return cols[min(5, i + 1)] if u % 2 else None
    foot = [13.5] * 4 + [12.5] * 2; cap = [] if broken else [10.5] * 2 + [12.5] * 2 + [14] * 5
    shaft = [10.4 - .8 * k / h for k in range(h - len(foot) - len(cap))]
    turned(st, 20, 0, foot, 0, cols); turned(st, 20, 0, shaft, len(foot), cols, flute)
    if cap: turned(st, 20, 0, cap, h - len(cap), cols)
    else:                                                                                    # snapped off: the top is a torn slope
        for k in range(10):
            for x in range(-10, 11):
                for y in range(-7, 8):
                    if (x / 10) ** 2 + (y / 6.4) ** 2 <= 1 and (9 - k) > (x + 10) * .5 + (0, 0, 1, 2, 2, 0, -1, 0)[(x + 10) // 3 % 8] * .8 + y * .25: st.dot(20 + x, y, h + k, 2 if x < -5 else 3 if x < 3 else 4)
    return a


def drum():
    """a fallen length of column, lying east to west"""
    a = Plane(40, 30)
    if not SECOND:
        for y in range(8, 24):
            for x in range(4, 36): a.px[y][x] = 3
        return a
    from depth import tube
    st = Stage(a, 20); tube(st, 5, 0, 9, 0, 28, 9, (1, 2, 3, 4, 5, 6), None)
    for y in range(a.h):                                                                     # flutes along it, and its open end
        for x in range(a.w):
            if a.px[y][x] is not None and y % 4 == 1 and x < 31: a.px[y][x] = min(6, a.px[y][x] + 1)
    for y in range(a.h):
        for x in range(28, 40):
            if ((x - 32.5) / 3.4) ** 2 + ((y - 11.5) / 8.6) ** 2 <= 1: a.px[y][x] = 4 if ((x - 32.5) / 2.2) ** 2 + ((y - 11.5) / 6.6) ** 2 <= 1 else 2
    return a


def rubble(seed=1):
    """three blocks that have fallen off something, tops lit"""
    a = Plane(16, 16)
    for x0, y0, w, d, h in (((6, 2, 7, 4, 3), (1, 6, 6, 4, 4), (8, 8, 6, 4, 3)) if seed % 2 else ((2, 2, 6, 4, 3), (8, 5, 7, 4, 4), (2, 9, 5, 3, 3))):
        for y in range(d + h):
            for x in range(w):
                if (x in (0, w - 1)) and y == 0: continue
                a.px[y0 + y][x0 + x] = (1 if y == 0 or x == 0 else 2) if y < d else (4 if x < w - 2 else 5) if y < d + h - 1 else 7
        for x in range(1, w + 1):
            if x0 + x < 16 and y0 + d + h < 16: a.px[y0 + d + h][x0 + x] = 5
    return a


SHADE = {1: 3, 2: 4, 3: 4, 4: 5, 5: 6, 6: 7, 7: 8, 8: 8}


def beast():
    """what lies in the pool: 128 x 80, a dark shape with a mane and a long fish's tail. 1 the body, 2 its soft edge"""
    W, H = 128, 80; inside = set()
    def disc(cx, cy, rx, ry): inside.update((x, y) for x in range(W) for y in range(H) if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1)
    for k in range(11): a = k / 11 * 2 * math.pi; disc(37 + 18 * math.cos(a), 41 + 15.5 * math.sin(a), 6, 5)                  # the mane
    disc(37, 41, 15, 13); disc(20, 45, 7, 6)
    for k in range(60):                                                                      # the body, bending back on itself into the tail
        t = k / 59; x = 42 + 62 * math.sin(t * 2.0) - 8 * t; y = 46 + 17 * math.sin(t * 3.1) - 34 * t * t; r = 15 * (1 - t) ** .6 + 3.2; disc(x, y, r, r * .78)
    for s, d in ((-1, 0), (1, 0)):                                                           # the fin at its end
        for k in range(16): disc(88 + s * k * .9 + 2, 18 - k * .55 + (2 if s > 0 else 0), 4.6 - k * .12, 3.4 - k * .1)
    for k in range(9): disc(50 + k, 62 + k * .9, 5 - k * .4, 3.4 - k * .25)                    # a paw
    edge = {(x, y) for x, y in inside if any((x + i, y + j) not in inside for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))}
    return {p: 2 if p in edge else 1 for p in inside}


def net(x, y):
    """Team Torrent's net over the pool: tarred rope, a float at every other knot"""
    a, b = (x + y) % 16, (x - y) % 16
    if a < 4 and b in (14, 15, 0, 1) and (x // 16 + y // 16) % 2 == 0: return 8 if a < 2 else 9
    return 9 if a == 0 else 10 if a == 1 and y % 2 else 9 if b == 0 else None


def ring(x, y):
    """carved in the hall's floor, 96 x 80 about its middle: a circle, and five roundels on it, one for each giant"""
    X, Y = x / 1.0, y / .8; d = math.hypot(X, Y); spots = [(34 * math.cos(math.radians(a)), 34 * math.sin(math.radians(a))) for a in range(-90, 270, 72)]
    for k, (a, b) in enumerate(spots):
        e = math.hypot(X - a, Y - b)
        if e < 10.5: return 5 if e > 9 else 2 if e > 7.6 else 4 if (e < 3 if k != 4 else 2 < e < 4) else 3
    for R in (34, 28):
        if R - .8 <= d < R + .8: return 5
        if R - 2 <= d < R - .8 and Y > 0 or R + .8 <= d < R + 2 and Y < 0: return 2
    if d < 9: return 5 if d > 7.6 else 2 if d > 6 else None
    return None


class Scene:
    def __init__(s, text, full=True):
        s.full = full; s.rows = [r for r in text[1:-1].split('\n')]; s.w, s.h = max(map(len, s.rows)), len(s.rows); s.rows = [r.ljust(s.w) for r in s.rows]
        W, H = s.w * 16, s.h * 16; s.back, s.stone, s.over, s.pool, s.deep, s.carved = (Plane(W, H) for _ in range(6)); s.solid = set(); s.kind = {}
        s.paint()
    def ch(s, x, y): return s.rows[y][x] if 0 <= x < s.w and 0 <= y < s.h else ' '
    def find(s, c): return [(x, y) for y in range(s.h) for x in range(s.w) if s.rows[y][x] == c]
    def ground(s, x, y): return s.ch(x, y) not in ' #hS'

    def paint(s):
        C = clouds(); st = s.stone
        for y in range(s.back.h):
            for x in range(s.back.w): s.back.px[y][x] = (CLOUD, C[y % CH][x % CW])
        for cy in range(s.h):                                                                # floor, steps and faces
            for cx in range(s.w):
                c = s.ch(cx, cy); X, Y = cx * 16, cy * 16
                if c == ' ':
                    up = next((k for k in (1, 2) if s.ch(cx, cy - k) != ' '), None)
                    if up and (s.ground(cx, cy - up) or s.ch(cx, cy - up) in 'S' or s.ch(cx, cy - up) in '#h') : s.face(cx, cy, up)
                    continue
                if c == '~': s.water(cx, cy); continue
                for y in range(16):
                    for x in range(16):
                        px, py = X + x, Y + y
                        if c == 'S' or c == 'v': v = steps(px, py)
                        elif c in '#h':
                            d = py - Y
                            k = cy
                            while s.ch(cx, k - 1) in '#hS': k -= 1
                            v = brick(px, py, py - k * 16)
                        else: v = floor(px, py)
                        if c == 'v': v = min(8, v + (y + 4) // 5)
                        s.stone.set(px, py, v)
                if c == 'h':
                    for y, r in enumerate(HOLDS):
                        for x, q in enumerate(r):
                            if q != '.': st.set(X + x, Y + y, (1, 2, 3, 4, 5, 6, 7)[int(q) - 1])
                if c not in '#h': s.edges(cx, cy)
        for x, y in s.find('*'):
            for j in range(-40, 40):
                for i in range(-48, 48):
                    v = ring(i + .5, j + .5)
                    if v: s.carved.set(x * 16 + i, y * 16 + j, v)
        if SECOND: s.shadows()
        s.props()

    def water(s, cx, cy):
        """the pool: its rim, then whatever is under the water, then the net"""
        x0, y0 = s.find('~')[0]; shape = beast() if s.full else {}; n = len([1 for q in s.find('~') if q[1] == y0]) * 16; m = len({q[1] for q in s.find('~')}) * 16
        for y in range(16):
            for x in range(16):
                u, v = (cx - x0) * 16 + x, (cy - y0) * 16 + y; c = None
                if s.full: s.deep.set(cx * 16 + x, cy * 16 + y, 3 if (u, v) not in shape else 6 if shape[u, v] == 1 else 5); c = net(u, v)
                if SECOND:
                    if v < 9: c = 12 if v == 0 else 15 if v == 8 else 14 if v == 4 or (u + 8 * (v // 5)) % 16 == 15 else 13
                    elif u < 2: c = 14 if u else 13
                    elif u > n - 3: c = 11 if u == n - 1 else 12
                    elif v > m - 3: c = 11 if v == m - 1 else 12
                elif min(u, n - 1 - u, v, m - 1 - v) < 2: c = 13
                s.pool.set(cx * 16 + x, cy * 16 + y, c)

    def face(s, cx, cy, up):
        """under a terrace that stands in the cloud: two rows of wall, the cloud lapping round the second"""
        for y in range(16):
            for x in range(16):
                d = (up - 1) * 16 + y
                if s.ch(cx, cy - up) in '#h':
                    k = cy - up
                    while s.ch(cx, k - 1) in '#hS': k -= 1
                    d += (cy - up - k + 1) * 16
                q = (cx * 16 + x) % 32; lap = 4 + (abs(q - 9) ** 1.6 * .22 if q < 19 else abs(q - 25.5) ** 1.8 * .2)
                side = (s.ch(cx - 1, cy - up) == ' ' and x < JAG[y]) or (s.ch(cx + 1, cy - up) == ' ' and x > 15 - JAG[15 - y])
                if (up == 1 or y < lap) and not side: s.stone.set(cx * 16 + x, cy * 16 + y, brick(cx * 16 + x, 0, d))

    def edges(s, cx, cy):
        """broken slabs along the sides and the back"""
        X, Y = cx * 16, cy * 16; none = lambda i, j: s.ch(cx + i, cy + j) == ' '
        for y in range(16):
            for x in range(16):
                n = min([x - JAG[(y + 3) % 16]] * none(-1, 0) + [15 - x - JAG[y]] * none(1, 0) + [y - JAG[(x + 5) % 16]] * none(0, -1) + [99])
                if n < 0: s.stone.set(X + x, Y + y, None)
                elif n == 0: s.stone.set(X + x, Y + y, 6 if none(1, 0) and 15 - x - JAG[y] == 0 else 1)
                elif n == 1 and none(1, 0) and 15 - x - JAG[y] == 1: s.stone.set(X + x, Y + y, 5)

    def shadows(s):
        """under every face that stands on a floor"""
        for cy in range(1, s.h):
            for cx in range(s.w):
                if s.ground(cx, cy) and s.ch(cx, cy - 1) in '#h':
                    for y in range(4):
                        for x in range(16): s.dark(cx * 16 + x, cy * 16 + y)

    def dark(s, x, y):
        if 0 <= x < s.stone.w and 0 <= y < s.stone.h and s.stone.px[y][x] is not None: s.stone.px[y][x] = SHADE.get(s.stone.px[y][x], s.stone.px[y][x])

    def stand(s, a, x0, y0, foot):
        """a prop: the part in its own lowest row of squares is ground, what rises above that hides people"""
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x] is not None: (s.stone if y0 + y >= foot * 16 else s.over).set(x0 + x, y0 + y, a.px[y][x])

    def props(s):
        size = {'C': (58, False), 'B': (34, True), 'D': (14, True)}
        for c, (h, b) in size.items():
            for x, y in s.find(c):
                if SECOND:
                    sh = {(x * 16 + i, y * 16 + j) for i in range(4, 34) for j in range(3, 14) if ((i - 19) / 15) ** 2 + ((j - 9) / 5.5) ** 2 <= 1}
                    for p in sh: s.dark(*p)
                a = column(h, b, 3); s.stand(a, x * 16 - 4, y * 16 + 16 - a.h + 1, y); s.solid |= {(x, y), (x + 1, y)}
        for x, y in s.find('F'):
            a = drum()
            for i in range(6, 36):
                for j in range(11, 15): s.dark(x * 16 + i - 2, y * 16 + j) if SECOND else None
            s.stand(a, x * 16 - 4, y * 16 - 11, y); s.solid |= {(x, y), (x + 1, y)}
        for x, y in s.find('r'): s.stand(rubble(1), x * 16, y * 16, y); s.solid.add((x, y))


# ---- cutting the pictures into squares ----------------------------------------------------------------------------------------------------------
class Packed(Derived):
    """gTileset_TiksiTemple: nothing in it but what the two maps use"""
    def __init__(s):
        c = tsio.Tileset('secondary/mt_drake'); s.tiles = [[[0] * 8 for _ in range(8)]]; s.metas = [(0,) * 8]; s.at = [0]; s.names = {}; s.index = {bytes(64): 0}; s.seen = {((0,) * 8, 0): 512}
        s.pals = [list(p) for p in tsio.Tileset('primary/general').pals[:6]] + [[(0, 0, 0)] * 16 for _ in range(len(c.pals) - 6)]; s.pals[12] = [tuple(v) for v in c.pals[12]]
        for n, p in PALS.items():
            for i, v in enumerate(p): s.pals[n][i] = snap(v)
        s.water = [e & 0xfff | 12 << 12 for e in c.metatiles[0x27B - 512][:4]]
        assert all(e & 1023 < 512 for e in s.water)

    def square(s, sc, cx, cy, behaviour):
        lo, hi, front = [0] * 4, [0] * 4, False; cut = lambda pl, X, Y: [[pl.px[Y + y][X + x] or 0 for x in range(8)] for y in range(8)]
        for i in range(4):
            X, Y = cx * 16 + (i & 1) * 8, cy * 16 + (i >> 1) * 8; st, ov = cut(sc.stone, X, Y), cut(sc.over, X, Y); full = all(all(r) for r in st)
            if sc.ch(cx, cy) == '~':
                lo[i] = s.put(cut(sc.deep, X, Y), POOL) or s.water[i]; q = cut(sc.pool, X, Y); hi[i] = s.put(q, POOL); assert not any(map(any, st))
                if any(map(any, ov)): raise SystemExit('a column in the pool')
                continue
            if full: lo[i] = s.put(st, STONE)
            else: lo[i] = s.put([[v[1] for v in sc.back.px[Y + y][X:X + 8]] for y in range(8)], CLOUD)
            if any(map(any, ov)): front = True; hi[i] = s.put(ov if full else [[b or a for a, b in zip(*r)] for r in zip(st, ov)], STONE)
            elif not full: hi[i] = s.put(st, STONE)
            else: hi[i] = s.put(cut(sc.carved, X, Y), STONE)
        if not any(lo[i] == 0 for i in range(4)) and not front and not any(hi): pass
        k = (tuple(lo + hi), behaviour | (0 if front else 0x1000))
        if k not in s.seen: s.seen[k] = 512 + len(s.metas); s.metas.append(k[0]); s.at.append(k[1])
        return s.seen[k]

    def put(s, q, pal): return s.tile(q) | pal << 12 if any(map(any, q)) else 0


BEHAVE = {'v': 'MB_SOUTH_ARROW_WARP', '^': 'MB_NORTH_ARROW_WARP', 'h': 'MB_ROCK_CLIMB'}


def cells(t, sc):
    ids = [[t.square(sc, x, y, MB[BEHAVE[sc.ch(x, y)]] if sc.ch(x, y) in BEHAVE else 0) for x in range(sc.w)] for y in range(sc.h)]
    return ids, [[(1, 0) if sc.ch(x, y) in ' #h~' or (x, y) in sc.solid else (0, 3) for x in range(sc.w)] for y in range(sc.h)]


def make():
    t = Packed(); o = {}
    for n, text, full in (('TiksiTemple_Stair', STAIR, True), ('TiksiTemple_Hall', HALL, True), ('empty', HALL, False)): sc = Scene(text, full); o[n] = (sc, *cells(t, sc))
    print(len(t.tiles), 'tiles', len(t.metas), 'metatiles'); return t, o


def pool_without():
    """[(x, y, metatile)]: the pool once the net is cut and what was in it has gone"""
    t, o = make(); sc, ids, _ = o['empty']; return [(x, y, ids[y][x]) for x, y in sc.find('~')]


def main():
    t, o = make(); v = t.view()
    for n, (sc, ids, col) in o.items():
        if '--install' in sys.argv:
            if n != 'empty': write_map(n, ids, col, [ids[0][0] | 1 << 10, ids[0][1] | 1 << 10, ids[1][0] | 1 << 10, ids[1][1] | 1 << 10])
        else: picture(v, ids).save(f'{sys.argv[-1]}/temple_{n.split("_")[-1].lower()}{"" if SECOND else "_1"}.png')
    if '--install' in sys.argv: t.save('tiksi_temple')


if __name__ == '__main__': main()
