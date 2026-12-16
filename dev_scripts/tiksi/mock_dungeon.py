"""One floor of Mt. Drake in three Sinnoh looks. Same room, same tiles (gTileset_Cave's shapes), different palettes and dressing.

usage: .venv/bin/python -B dev_scripts/tiksi/mock_dungeon.py
"""
from tk import *

# '#' wall  '.' floor  '+' raised floor  '~' water, lava or ice  's' steps up  'R' boulder  'r' rubble  'L' ladder  'b' bridge
# 'p' standing stone (2 high)  'c' column (3 high)  'e' way out (mat)
ROOM = """
########################################
########################################
########################################
######......###########.........########
#####........##########..........#######
#####..L......########...c..c..c..######
#####.........########............######
#####..........######.............######
#####................p.......p....######
#####.............................######
#####...+++++++...................######
#####..+++++++++...................#####
#####..+++++++++......~~~~~~~......#####
#####..+++++++++.....~~~~~~~~~.....#####
#####..+++++++++....~~~~~~~~~~~....#####
#####..+++++++++....~~~~~~~~~~~....#####
#####...++s++++.....~~~~~~~~~~~...######
#####...............~~~~~~~~~~~...######
#####...............~~~~~~~~~~....######
#####......R.......~~~~~~~~~......######
#####.............~~~~~~~~........######
#####....r........~~~~~~....+++++.######
######............~~~~~....+++++++######
#######....................+++s+++######
########..........................######
########.....#####................######
##########...#######.............#######
##########...########...........########
##########.e.###########################
########################################
""".strip('\n').split('\n')
W, H = len(ROOM[0]), len(ROOM)
assert all(len(r) == W for r in ROOM), [len(r) for r in ROOM]


def ch(x, y):
    return ROOM[min(max(y, 0), H - 1)][min(max(x, 0), W - 1)]


def heights():
    h = [[0] * W for _ in range(H)]
    for y in range(H - 1, -1, -1):
        for x in range(W):
            c = ch(x, y)
            if c == '#':
                h[y][x] = 2 if y == H - 1 else min(2, h[y + 1][x] + 1 if h[y + 1][x] >= 0 else 1)
            else:
                h[y][x] = 1 if c in '+s' else -1 if c == '~' else 0
    return h


HT = heights()


def at(x, y):
    return HT[min(max(y, 0), H - 1)][min(max(x, 0), W - 1)]


def cell(x, y):
    """metatile of gTileset_Cave for a cell, from the heights round it"""
    k = at(x, y)
    if k < 0:
        return 0x27B
    lo = {d: at(x + dx, y + dy) for d, dx, dy in (('n', 0, -1), ('s', 0, 1), ('w', -1, 0), ('e', 1, 0), ('sw', -1, 1), ('se', 1, 1),
                                                  ('nw', -1, -1), ('ne', 1, -1))}
    L = {d: v < k for d, v in lo.items()}
    wet = lambda *ds: any(lo[d] < 0 for d in ds)
    if L['s']:
        i = 0 if L['w'] else 2 if L['e'] else 1
        return ((0x263, 0x264, 0x265) if wet('s') else (0x218, 0x219, 0x21A))[i]
    if L['n']:
        i = 0 if L['w'] else 2 if L['e'] else 1
        return ((0x26A, 0x26B, 0x26C) if wet('n') else (0x208, 0x209, 0x20A))[i]
    if L['w']:
        return 0x27A if wet('w') else 0x210
    if L['e']:
        return 0x27C if wet('e') else 0x212
    if L['sw']:
        return 0x21C
    if L['se']:
        return 0x21B
    if L['ne']:
        return 0x223
    if k == 0:
        return 0x201 if (x * 7 + y * 13) % 5 < 2 else 0x207 if (x + y) % 3 else 0x211
    return 0x211


def draw(cave, holon, ice=False):
    im = Image.new('RGBA', (W * 16, H * 16))
    def put(m, x, y, t=cave, layers=(0, 1), rows=16):
        a = t.img(m, layers)
        if t is holon:                      # stone only: leave out the grass shade round its foot
            stone = {tuple(c) for c in holon.pal(6)[1:15]} - {tuple(c) for c in holon.pal(2)}
            a = a.copy(); px = a.load()
            for j in range(16):
                for i in range(16):
                    if px[i, j][:3] not in stone or j >= rows: px[i, j] = (0, 0, 0, 0)
        im.paste(a, (x * 16, y * 16), a)
    for y in range(H):
        for x in range(W):
            c = ch(x, y)
            put(cell(x, y), x, y)
            if c == 's': put(0x204, x, y)
            if c == 'L': put(0x23F, x, y)
            if c == 'R': put(0x202, x, y)
            if c == 'r': put(0x203, x, y)
            if c == 'e': put(0x259, x, y)
            if ice and c == '.' and cell(x, y) in (0x201, 0x207, 0x211) and (16 <= x <= 20 and 9 <= y <= 15 or 22 <= x <= 33 and 9 <= y <= 10): put(0x38D, x, y)
    for y in range(H):
        for x in range(W):
            if ch(x, y) == 'p':
                put(0x35A, x, y, holon, (1,)); put(0x35C, x, y + 1, holon, (1,))
            if ch(x, y) == 'c':
                for j, m in enumerate((0x35E, 0x35F, 0x360)): put(m, x, y - 1 + j, holon, (1,), 10 if j == 2 else 16)
    return im


def mist(im, rows, tone, strength=70):
    """what WEATHER_FOG_HORIZONTAL does to the room: pale bands drifting across"""
    import math
    o = Image.new('RGBA', im.size, (0, 0, 0, 0)); px = o.load()
    for y in range(im.height):
        for x in range(im.width):
            v = math.sin(x / 61 + y / 23) + math.sin(x / 37 - y / 41 + 2) + math.sin(y / 19 + 1)
            px[x, y] = tone + (int(max(0, min(1, (v + 1.6) / 4)) * strength),)
    return Image.alpha_composite(im, o)


PAL = {  # indexes 1-7, light to dark: the cave ramp
    'now': None,
    'coronet': [(232, 232, 240), (200, 200, 216), (176, 172, 196), (144, 140, 168), (112, 104, 136), (80, 72, 104), (48, 40, 72)],
    'stark': [(255, 216, 160), (224, 168, 128), (200, 136, 104), (168, 104, 80), (136, 72, 56), (96, 48, 40), (56, 24, 24)],
    'snow': [(255, 255, 255), (224, 240, 255), (192, 216, 248), (160, 184, 232), (120, 144, 208), (80, 104, 176), (48, 64, 128)],
}


def look(name):
    cave, holon = Tiles('cave'), Tiles('holon')
    if PAL[name]:
        ramp = {i + 1: c for i, c in enumerate(PAL[name])}
        cave.recolour(6, ramp)
    blues = {}
    for m in (0x27B, 0x264, 0x263, 0x265, 0x26A, 0x26B, 0x27A, 0x27C):
        for e in cave.p.meta(m):
            if e and e >> 12 == 4:
                for r in cave.p.tile(e & 1023):
                    for v in r:
                        if v: blues[v] = cave.p.pal(4)[v]
    import collections
    n = collections.Counter(v for e in cave.p.meta(0x27B) if e for r in cave.p.tile(e & 1023) for v in r)
    order = sorted(blues, key=lambda i: -n[i])          # the flat colour first, then the ripple, then the shaded rim
    to = {'stark': [(208, 56, 8), (248, 136, 24), (152, 24, 8)], 'snow': [(208, 232, 248), (248, 248, 255), (136, 176, 224)],
          'coronet': [(72, 96, 168), (128, 152, 208), (48, 64, 128)]}.get(name)
    if to: cave.recolour(4, {i: to[min(j, 2)] for j, i in enumerate(order)})
    if name == 'stark':    # the carved stones in the mountain's own brown
        holon.recolour(6, {8: (56, 24, 24), 9: (248, 208, 168), 10: (216, 160, 120), 11: (192, 128, 96), 12: (160, 96, 72), 13: (128, 64, 48), 14: (88, 40, 32)})
    im = draw(cave, holon, ice=name == 'snow')
    if name == 'coronet': im = mist(im, None, (224, 228, 244), 70)
    if name == 'snow': im = mist(im, None, (255, 255, 255), 45)
    if name == 'stark': im = mist(im, None, (120, 24, 0), 60)
    people = {'now': [], 'coronet': [('team_aqua/aqua_member_m', 11, 12, 0), ('team_aqua/aqua_member_f', 30, 22, 0)], 'stark': [('hiker', 11, 12, 0), ('black_belt', 30, 22, 0)],
              'snow': [('hiker', 11, 12, 0), ('black_belt', 30, 22, 0)]}[name]
    for p in people + [('brendan/walking', 10, 18, 1)]: person(im, *p)
    return im.convert('RGB')


LOOKS = (
    ('coronet', '1. Mt. Coronet (picked)', "Pale violet rock, mist, deep water to cross and old carved pillars. The mountain feels holy, so a temple on the summit makes sense."),
    ('stark', '2. Stark Mountain', "Red rock and lava. Keeps your \"volcanic dragon mountain\" and the Torkoal already living there, and suits a hideout with machines."),
    ('snow', '3. Snowpoint Temple', "Ice, sliding floors and cold stone. Strong, but Frigo Cave is already the ice dungeon, so Tiksi would have two."),
)


def sheet():
    l, c = layout('MtDrake_1F'); t = Tiles('cave')
    now = Image.new('RGBA', (W * 16, H * 16))
    for y in range(H):
        for x in range(W): now.paste(t.img(c[(y + 2) * l['width'] + x + 2] & 1023), (x * 16, y * 16))
    pad, head = 30, 170
    o = Image.new('RGB', (pad * 3 + W * 32, 90 + (head + H * 16 + 20) * 2), (24, 26, 34)); d = ImageDraw.Draw(o)
    d.text((pad, 22), 'Inside Mt. Drake: the same cave in three looks', font=font(44, True), fill='white')
    for i, (im, ti, b) in enumerate([(now.convert('RGB'), 'Today', 'One open room per floor, nothing in it but ladders.')] + [(look(k), a, b) for k, a, b in LOOKS]):
        x, y = pad + i % 2 * (W * 16 + pad), 90 + i // 2 * (head + H * 16 + 20)
        d.text((x, y), ti, font=font(34, True), fill=(255, 210, 90)); paragraph(d, x, y + 46, b, font(22), W * 16 - 6, (206, 212, 226), 1.25)
        o.paste(im, (x, y + head - 20))
    o.save(os.path.join(OUT, 'mt_drake_looks.png')); print(o.size)


if __name__ == '__main__':
    sheet()
