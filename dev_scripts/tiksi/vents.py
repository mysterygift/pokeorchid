"""The vents under Mt. Drake (phase 10): gTileset_DrakeVents and MtDrake_B1F.

The rock is gTileset_Cave's brown rock turned red. The lava is the cave's own, and so are its edges and its movement. The vents are new: they carry Lavaridge Gym's behaviour, so stepping on one throws the
player up in a cloud of ash and drops them at its twin. Every vent has exactly one twin, and the twin leads back, so nobody can be cut off.

usage: .venv/bin/python -B dev_scripts/tiksi/vents.py <folder>       draws the map, and mockups/drake_vents.png with both passes of the vent
       .venv/bin/python -B dev_scripts/tiksi/vents.py --install
"""
from cavern import *

RED = {1: (248, 208, 160), 2: (216, 144, 112), 3: (192, 120, 96), 4: (152, 88, 80), 5: (120, 64, 64), 6: (88, 40, 48), 7: (56, 24, 32)}
PAL = 12
# capitals are the vents, in pairs. L the ladder, H Heatran, t Trainers, o items, i the hidden one
PLAN = """
######################################
######################################
######################################
#####......#####~~~~~~~####.......####
####...B....###~~..H..~~##...E....####
####........##~~.......~~#........####
####..o.....~~~~~.....~~~~..t....#####
#####......~~~~~~..F..~~~~~.....######
######....~~~~~~~~~~~~~~~~~~.D.#######
######~~~~~~~~~~~~~~~~~~~~~~~~~~~#####
#####~~~~~~~~~~~~~~~~~~~~~~~~~~~~~####
####~~~~....~~~~~~~.....~~~~~~....~~##
####~~......~~~~~........~~~~..G..~~##
####~~.A.....~~~...t.....~~~......~~##
####~~.......~~~..C...E..~~~....o.~~##
####~~..t..B.~~~~.......~~~~..D...~~##
####~~......~~~~~~.....~~~~~~.....~~##
####~~~....~~~~~~~~~~~~~~~~~~~...~~~##
####~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~##
#####~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~###
######~~~~~~~~~~~.....~~~~~~~~~~~~~###
#####.....~~~~~~.......~~~~~~......###
####...C...~~~~....L....~~~~..F.....##
####........~~~.........~~~.........##
####..K..o..~~~..A...G..~~~..K.i...###
#####......~~~~~.......~~~~~......####
######....######.......#####....######
################.......###############
######################################
######################################
"""
VENTS = 'ABCDEFGK'
SK = dict(SKIN['brown']); SK.update(LAVA)


def vent(second=True):
    """a split in the rock with steam in it. Slots of PAL: 1 to 7 the rock, 8 to 10 the glow, 11 to 13 steam"""
    o = [[0] * 16 for _ in range(16)]
    def oval(cx, cy, rx, ry, v):
        for y in range(16):
            for x in range(16):
                if ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2 <= 1: o[y][x] = v
    if not second:
        oval(8, 9, 7, 5, 6); oval(8, 9, 5.5, 3.6, 7); return o
    oval(8, 9.5, 7.6, 5.6, 5); oval(8, 9, 7.6, 5.4, 3); oval(8, 8.7, 7, 4.7, 2)          # a low rim of crusted stone, its foot in shade
    for y in range(16):                                                                  # lit from the top left
        for x in range(16):
            if o[y][x] == 2 and x + y * 1.4 < 13: o[y][x] = 1
            if o[y][x] == 2 and x + y * 1.2 > 22: o[y][x] = 3
    oval(8, 9, 5.4, 3.5, 6); oval(8, 9.4, 4.8, 3, 7); oval(8, 10.6, 3.6, 1.8, 10); oval(8.2, 11, 2.2, 1, 9); o[11][7] = o[11][8] = 8           # looking down into it: the far wall, then the glow
    for x, y in ((2, 6), (13, 12), (4, 13), (12, 5)): o[y][x] = 5                                # chips out of the rim
    return o


def tiles(second=True):
    d = Derived({6: RED}, quiet=True); d.pals[PAL] = [(0, 0, 0)] + [snap(RED[i]) for i in range(1, 8)] + [(248, 216, 96), (248, 144, 48), (200, 56, 24)] + [(0, 0, 0)] * 5
    d.add('vent', SKIN['brown']['floor'], vent(second), PAL, MB['MB_LAVARIDGE_GYM_B1F_WARP']); return d


class Vents(Room):
    """lava draws its own shores: a floor square only changes where there's lava to its north"""
    def shape(s, x, y):
        wet = lambda a, b: s.ch(a, b) == '~'
        if wet(x, y):
            n, w, e = (not wet(x, y - 1)), (not wet(x - 1, y)), (not wet(x + 1, y))
            if n: return 0x365 if w else 0x367 if e else 0x366
            if w and not wet(x - 1, y - 1): return 0x371               # where the shore has lava to its north too, the shore's own rounded corner is enough
            if e and not wet(x + 1, y - 1): return 0x370
            if w or e: return 0x35F
            if not wet(x - 1, y - 1): return 0x373
            if not wet(x + 1, y - 1): return 0x372
            return 0x364 if (x * 7 + y * 5) % 11 == 0 else 0x35F
        if s.ch(x, y) != '#':
            if wet(x, y - 1): return 0x360 if wet(x - 1, y) else 0x362 if wet(x + 1, y) else 0x361
            return None
        return super().shape(x, y)

    def walk(s, x, y): return s.ch(x, y) not in '#~'


def room(d):
    r = Vents(PLAN, dict(SK, ws=SK['s'], ww=SK['w'], we=SK['e']), 5); r.deadly = 1; r.scatter = 1
    for c in VENTS:
        f = r.find(c); assert len(f) == 2, (c, f)
        for x, y in f: r.put(x, y, d.names['vent'])
    x, y = r.one('L'); r.put(x, y, SK['up']); return r


if __name__ == '__main__':
    d = tiles(); r = room(d); ids, col = r.cells()
    twin = {a: b for c in VENTS for a, b in (r.find(c), r.find(c)[::-1])}; seen = r.reach(col, r.one('L'), extra={a: [b] for a, b in twin.items()}); floor = {(x, y) for y in range(r.h) for x in range(r.w) if not col[y][x][0]}
    print('reached', len(seen), 'of', len(floor), [c for c in 'Ht' for p in r.find(c) if p not in seen], {c: r.find(c) for c in 'LHtoi' + VENTS})
    if '--install' in sys.argv: d.save('drake_vents'); write_map('MtDrake_B1F', ids, col, [SK['floor'] | 1 << 10] * 4)
    else:
        picture(d.view(), ids).save(sys.argv[1] + '/vents.png'); P = []
        for second in (False, True): e = tiles(second); P.append(picture(e.view(), room(e).cells()[0]).crop((224, 304, 400, 416)).resize((704, 448), 0))
        im = Image.new('RGB', (1428, 484), (40, 24, 32)); t = ImageDraw.Draw(im); f = font(18)
        for i, p in enumerate(P): im.paste(p, (i * 724, 36)); t.text((i * 724 + 8, 8), ('First pass: a flat hole', 'Second pass: a raised rim lit from the left, and the glow at the bottom')[i], fill='white', font=f)
        im.save(OUT + '/drake_vents.png')
