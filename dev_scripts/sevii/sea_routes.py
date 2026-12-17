"""The four sea routes: as they are, and redrawn, with somewhere to dive on each. usage: .venv/bin/python -B dev_scripts/sevii/sea_routes.py"""
from sea import *
T = Tiles('sevii_islands')


def route_a():
    """Kindle Road to Two Island: a holiday beach"""
    s = Sea(40, 17)
    s.sandbar(oval(17.5, 8, 5.4, 2.6) | oval(21, 9.5, 3, 1.6)); s.islet(blob((28, 2, 3), (28, 3, 5), (28, 4, 5)))
    s.dive(oval(8, 12, 2, 1.6)); s.dive(oval(31, 12, 2.2, 1.6))
    s.reef((4, 3), (6, 2), (8, 3), (24, 14), (26, 13), (26, 6), (34, 6), (2, 14), (36, 14)); s.spire((10, 1), (35, 9), (22, 2))
    return s, ((0, 8), (39, 8)), [('swimmer_m', 7, 6), ('swimmer_f', 25, 11), ('tuber_f', 15, 8), ('tuber_m', 19, 9)]


def route_b():
    """Two Island to Three Isle Port: round the rocks, or under them"""
    s = Sea(36, 22)
    s.islet(blob((14, -1, 30), (14, 0, 30), (14, 1, 30), (14, 2, 30), (16, 3, 28), (16, 4, 28), (18, 5, 26), (21, 6, 23), (21, 7, 23), (24, 8, 20), (24, 9, 20), (24, 10, 20), (27, 11, 17)))
    s.islet(blob((8, 10, 3), (7, 11, 5), (7, 12, 6), (8, 13, 5)))
    s.sandbar(oval(6, 16.5, 3.2, 1.4)); s.shallows(oval(19, 9.5, 2.5, 1.4))
    s.dive(oval(4, 6, 2, 1.7)); s.dive(oval(20.5, 18, 2.3, 1.6))
    s.reef((10, 3), (12, 5), (14, 7), (2, 11), (12, 16), (14, 17), (25, 13), (27, 14), (16, 14)); s.spire((8, 5), (29, 18), (16, 19))
    return s, ((5, 0), (35, 15)), [('swimmer_m', 7, 8), ('swimmer_f', 17, 12), ('swimmer_m', 31, 16)]


def route_c():
    """Four Island to Five Island: quiet water with a long bar of sand"""
    s = Sea(40, 24)
    s.islet(blob((26, -1, 30), (26, 0, 30), (26, 1, 30), (28, 2, 28), (28, 3, 28), (33, 4, 20), (33, 5, 20)))
    s.sandbar(oval(12, 14, 4.5, 1.6) | oval(17, 16, 5, 1.7) | oval(23, 17.5, 4, 1.3)); s.islet(blob((3, 18, 3), (2, 19, 5), (2, 20, 5), (3, 21, 4)))
    s.dive(oval(6, 8, 2.3, 1.7)); s.dive(oval(24, 10, 2.6, 1.8)); s.dive(oval(34, 19, 2.2, 1.7))
    s.reef((12, 4), (14, 5), (16, 7), (18, 6), (29, 13), (31, 12), (10, 20), (12, 21), (36, 10)); s.spire((20, 3), (3, 13), (28, 20))
    return s, ((8, 0), (39, 15)), [('swimmer_f', 10, 10), ('swimmer_m', 28, 8), ('fisherman', 16, 16)]


def route_d():
    """Seven Island to Six Island, over Soval Trench: the deepest water in Sevii"""
    s = Sea(40, TRENCH[3])
    s.islet(blob((11, 0, 4), (10, 1, 6), (10, 2, 6))); s.islet(blob((28, 8, 5), (27, 9, 8), (27, 10, 9), (28, 11, 8), (29, 12, 6))); s.islet(blob((35, 29, 3), (34, 30, 5), (34, 31, 5), (35, 32, 4)))
    s.sandbar(oval(33.5, 46, 3, 1.5))
    deep = floor()                                                    # the dark water is exactly the bottom of the chasms
    s.dive({c for c in deep if s.g[c[1]][c[0]] == WATER})
    s.reef((18, 3), (20, 4), (22, 6), (33, 18), (35, 20), (36, 23), (13, 12), (15, 14), (16, 17), (22, 22)); s.spire((24, 2), (33, 14), (3, 28), (36, 5), (17, 7), (14, 26))
    return s, ((0, 4), (39, 4)), [('swimmer_m', 20, 11), ('swimmer_f', 23, 18), ('swimmer_m', 22, 46)]


TRENCH = (20, 8, 40, 54)                                              # the piece of Route 127's sea floor: x, y, width, height
CAP = ((55, 25, 38), (56, 27, 36), (57, 29, 34))                      # the big chasm goes on to the south there. Here it narrows and stops: row, first and last square


def seabed():
    p = 'data/layouts/Underwater_Route127/map.bin'; c = subprocess.run(['git', 'log', '--format=%H', '--all', '--diff-filter=D', '--', p], capture_output=True, text=True, cwd=ROOT).stdout.split()[-1]
    v = struct.unpack('<6400H', subprocess.run(['git', 'show', c + '^:' + p], capture_output=True, cwd=ROOT).stdout); g = [[a & 1023 for a in v[y * 80:y * 80 + 80]] for y in range(80)]; f = set()
    for start in ((25, 13), (48, 29)):                                # the big chasm, and the small one beside it
        q = [start]; f.add(start)
        while q:
            x, y = q.pop()
            for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if c not in f and 0 <= c[0] < 80 and 0 <= c[1] < 80 and not v[c[1] * 80 + c[0]] >> 10 & 3: f.add(c); q.append(c)
    keep = {(x, y) for x, y in f if y < CAP[0][0] or x > 41 or any(y == r and a <= x <= b for r, a, b in CAP)}; DEEP = {'N': 0x221, 'NE': 0x209, 'NW': 0x208, 'E': 0x211, 'W': 0x210}
    for y in range(CAP[0][0], TRENCH[1] + TRENCH[3]):
        for x in range(23, 42):
            if (x, y) in keep or (x, y) not in f and not any((x + i, y + j) in keep for i in (-1, 0, 1) for j in (-1, 0, 1)) and x not in range(24, 40): continue
            side = ''.join(k for k, i, j in (('N', 0, -1), ('E', 1, 0), ('W', -1, 0)) if (x + i, y + j) in keep)
            g[y][x] = DEEP[side] if side else 0x223 if (x + 1, y - 1) in keep else 0x222 if (x - 1, y - 1) in keep else 0x213
    other = {(x, y) for y in range(80) for x in range(54, 62) if not v[y * 80 + x] >> 10 & 3}    # Route 127's other hollows, filled in
    for x, y in other:
        for i in (-1, 0, 1):
            for j in (-2, -1, 0, 1):
                if x + i >= 54 and 0 <= y + j: g[y + j][x + i] = 0x213
    g[12][24] = 0x22E; x0, y0, w, h = TRENCH                          # the cave mouth, in the wall at the head of the big chasm
    return [r[x0:x0 + w] for r in g[y0:y0 + h]], {(x - x0, y - y0) for x, y in keep if 0 <= x - x0 < w and 0 <= y - y0 < h}


def floor(): return seabed()[1]


def trench(): return seabed()[0]


ROUTES = (('A', 'One to Two Island', 'SeviiSeaRouteA', route_a, "Holiday water. A sandbar to land on, with tubers on it."),
          ('B', 'Two to Three Island', 'SeviiSeaRouteB', route_b, 'The cliffs step back towards the port. A short cut runs under the rocks.'),
          ('C', 'Four to Five Island', 'SeviiSeaRouteC', route_c, "Quiet, with a long curved sandbar and an angler who likes it that way."),
          ('D', 'Six to Seven Island', 'SeviiSeaRouteD', route_d, 'Dark water all the way down: Soval Trench is underneath.'))

if __name__ == '__main__':
    K = 2; o = Image.new('RGB', (2020, 2330), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'The sea routes, redrawn', font=font(46, True), fill=INK)
    d.text((30, 82), "The first picture of each pair is the route today. The dark patches are where you can dive. Every piece is one the game already has.", font=font(24), fill=SOFT)
    pos = {'A': (30, 140), 'B': (30, 860), 'C': (30, 1570 + 0), 'D': None}; y = 140
    for k, name, m, f, t in ROUTES:
        s, (a, b), who = f(); r = s.reach(a); assert b in r, (k, 'no way through'); lost = [(x, yy) for yy in range(s.h) for x in range(s.w) if s.open(x, yy) and (x, yy) not in r]
        print(k, s.w, s.h, 'cut off:', len(lost), lost[:6])
        im = draw(s.g, T).convert('RGB')
        for n, x, yy in who: person(im, n, x, yy, 0)
        now = draw(grid(m), T).convert('RGB')
        if k != 'D':
            d.text((30, y), f'{k}. {name}', font=font(30, True), fill=GOLD); d.text((30, y + 38), t, font=font(21), fill=SOFT); y += 74
            o.paste(now.resize((now.width, now.height), 0), (30, y)); o.paste(im.resize((im.width, im.height), 0) if 0 else im, (30 + 660, y)); y += max(im.height, now.height) + 30
        else:
            D = (im, now, name, t)
    im, now, name, t = D; y += 10
    d.text((30, y), f'D. {name}', font=font(30, True), fill=GOLD); d.text((30, y + 38), t, font=font(21), fill=SOFT); y += 74
    o.paste(now, (30, y)); o.paste(im, (30 + 660, y)); 
    u = draw(trench(), Tiles('underwater')).convert('RGB'); o.paste(u, (690 + 660, y)); d.text((1352, y - 34), 'The same water, underneath', font=font(22, True), fill=INK)
    o = o.crop((0, 0, 2020, y + im.height + 30)); o.save(os.path.join(OUT, 'sea_routes.png')); print(o.size)
