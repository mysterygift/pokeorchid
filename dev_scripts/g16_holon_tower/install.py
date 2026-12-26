"""G16 (Holon's Research Tower): installs the approved art and both floors, from the mockups' own drawing code (mockups/art.py,
mockups/make.py), with no redrawing.

    .venv/bin/python -B dev_scripts/g16_holon_tower/install.py          # writes; run once
    .venv/bin/python -B dev_scripts/g16_holon_tower/install.py --check  # only says what it would do

What it writes:
  data/tilesets/secondary/lab/tiles.png     new tiles in free slots (blank and unreferenced by Lab, HolonLab and SilphCoTiksi)
  data/tilesets/secondary/lab/palettes/     10: the cable's colours in entries nothing drew with; 11 and 12: copies (cables 2 and 3)
  data/tilesets/secondary/holon_lab/        new metatiles appended (ids in kit.json)
  data/layouts/HolonResearchTower_1F/       new layout (1F was on Route 119's Weather Institute layout, left as it is)
  data/layouts/HolonResearchTower_2F/       20 x 14
  dev_scripts/g16_holon_tower/kit.json      every new metatile's id, for the scripts and the C

Reads the tilesets as they are on disk, so it refuses to run twice (kit.json present). Don't rerun it after Porymap edits.
"""
import json, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'mockups'))
import importlib.util                                                           # noqa: E402
import art as A                                                                 # noqa: E402


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec)
    sys.modules[name] = m; spec.loader.exec_module(m); return m


M = _load('g16_make', os.path.join(HERE, 'mockups', 'make.py'))                 # G15 has a make.py of its own on the path

ROOT = A.ROOT
P = lambda *a: os.path.join(ROOT, *a)                                            # noqa: E731
LAB = P('data/tilesets/secondary/lab'); HL = P('data/tilesets/secondary/holon_lab')
KIT = os.path.join(HERE, 'kit.json')
CHECK = '--check' in sys.argv


# ---------------------------------------------------------------- tiles
def load_tiles(path):
    im = Image.open(path); px = im.load(); w, h = im.size
    return im, [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8)) for ty in range(h // 8) for tx in range(w // 8)]


lab_im, LABT = load_tiles(os.path.join(LAB, 'tiles.png'))
_, PRIMT = load_tiles(P('data/tilesets/primary/building/tiles.png'))


def flips(t):
    return [(t, 0, 0), (tuple(r[::-1] for r in t), 1, 0), (t[::-1], 0, 1), (tuple(r[::-1] for r in t[::-1]), 1, 1)]


INDEX = {}
for i, t in enumerate(PRIMT):
    for k, h, v in flips(t): INDEX.setdefault(k, (i, h, v))
ref = set()
for d in ('lab', 'holon_lab', 'silph_co_tiksi'):
    raw = open(P('data/tilesets/secondary', d, 'metatiles.bin'), 'rb').read()
    for e in struct.unpack('<%dH' % (len(raw) // 2), raw):
        if e & 1023 >= 512: ref.add((e & 1023) - 512)
for i, t in enumerate(LABT):
    if i in ref or i == 0:
        for k, h, v in flips(t): INDEX.setdefault(k, (512 + i, h, v))
BLANK = tuple((0,) * 8 for _ in range(8))
FREE = [i for i in range(1, 500) if i not in ref and LABT[i] == BLANK]
new_tiles = {}                                                                   # slot -> tile


def tile_id(t):
    t = tuple(tuple(r) for r in t)
    if t == BLANK: return 0, 0, 0
    if t in INDEX: return INDEX[t]
    slot = FREE.pop(0); new_tiles[slot] = t
    for k, h, v in flips(t): INDEX.setdefault(k, (512 + slot, h, v))
    return 512 + slot, 0, 0


def quads(g):
    return [[r[qx * 8:qx * 8 + 8] for r in g[qy * 8:qy * 8 + 8]] for qy in range(2) for qx in range(2)]


def entries(grid, pal):
    """pal: one palette, or one per quadrant"""
    pals = pal if isinstance(pal, list) else [pal] * 4
    out = []
    for q, pq in zip(quads(grid), pals):
        t, h, v = tile_id(q); out.append(t | h << 10 | v << 11 | (pq << 12 if t else 0))
    return out


# ---------------------------------------------------------------- metatiles
raw = open(os.path.join(HL, 'metatiles.bin'), 'rb').read()
METAS = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
araw = open(os.path.join(HL, 'metatile_attributes.bin'), 'rb').read()
ATTRS = list(struct.unpack('<%dH' % (len(araw) // 2), araw))
N0 = len(METAS)
KITD = {}
COVERED = 0x1000
ENC_FLOOR = 0x29E                                     # the lab floor with wild encounters (2F, as today)


def meta(name, bottom, top=None, attr=0):
    m = bottom + (top or [0] * 4)
    for i, (mm, aa) in enumerate(zip(METAS, ATTRS)):
        if i >= N0 and mm == m and aa == attr: KITD[name] = 0x200 + i; return KITD[name]
    METAS.append(m); ATTRS.append(attr); KITD[name] = 0x200 + len(METAS) - 1
    return KITD[name]


EMPTY = [[0] * 16 for _ in range(16)]
SEG_PAL = {1: 10, 2: 11, 3: 12}


def split(big, ox, oy, li):
    """a 16x16 cut of one layer of a layered picture -> (grid, a palette per 8x8 quadrant)"""
    g = [[big[li][oy + y][ox + x][1] for x in range(16)] for y in range(16)]
    pals = []
    for qy in (0, 8):
        for qx in (0, 8):
            ps = {big[li][oy + qy + y][ox + qx + x][0] for y in range(8) for x in range(8) if big[li][oy + qy + y][ox + qx + x][1]}
            assert len(ps) <= 1, (ox, oy, li, ps)
            pals.append(ps.pop() if ps else 0)
    return g, pals


def build():
    for seg in (1, 2, 3):
        for k in A.SRC: meta('cab_%s_%d' % (k, seg), entries(A.cable2(k, True), SEG_PAL[seg]))
    floor = A.floor()
    unders = {}
    f2 = M.floor2(True)
    for spec in f2.c.values():
        if isinstance(spec, tuple) and spec[0] in ('mach', 'coll'): unders[spec[:-1]] = spec[-1]
    for name in ('A', 'B', 'C'):
        for off in (False, True):
            big = A.machine(off, True)
            for q in range(4):
                u = unders.get(('mach', name, q))
                bot = entries(A.cable2(u[0], True), SEG_PAL[u[1]]) if u else entries(floor, 10)
                tg, tp = split(big, q % 2 * 16, q // 2 * 16, 1)
                meta('mach_%s_%d_%s' % (name, q, 'off' if off else 'on'), bot, entries(tg, tp), COVERED)
    big = A.collector(True)
    for i in range(6):
        u = unders.get(('coll', i))
        if u: bot = entries(A.cable2(u[0], True), SEG_PAL[u[1]])
        else:
            bg, bp = split(big, i % 3 * 16, i // 3 * 16, 0); bot = entries(bg, bp)
        tg, tp = split(big, i % 3 * 16, i // 3 * 16, 1)
        meta('coll_%d' % i, bot, entries(tg, tp), COVERED)
    for w in ('tkmh', 'svdl', 'fhnk', 'dmts'):
        for i, g in enumerate(A.plinth(w, True)): meta('plinth_%s_%d' % (w, i), entries(g, 10))
    silph = open(P('data/tilesets/secondary/silph_co_tiksi/metatiles.bin'), 'rb').read()
    sattr = open(P('data/tilesets/secondary/silph_co_tiksi/metatile_attributes.bin'), 'rb').read()
    for name, sid in (('board_chart', M.BOARD_CHART), ('board_map', M.BOARD_MAP), ('board_notes', M.BOARD_NOTES)):
        i = sid - 0x200
        meta(name, list(struct.unpack_from('<4H', silph, i * 16)), list(struct.unpack_from('<4H', silph, i * 16 + 8)),
             struct.unpack_from('<H', sattr, i * 2)[0])


# ---------------------------------------------------------------- the floors
WALK_IDS = {0x252, 0x269, 0x26A, 0x27A, 0x272, 0x277, 0x29E, 0x25E, 0x256}
WALK, SOLID, WARP = 0x3000, 0x0400, 0x0000


def cell_id(spec):
    if isinstance(spec, int): return spec
    k = spec[0]
    if k == 'cab': return KITD['cab_%s_%d' % (spec[1], spec[2])]
    if k == 'mach': return KITD['mach_%s_%d_on' % (spec[1], spec[2])]
    if k == 'coll': return KITD['coll_%d' % spec[1]]
    if k == 'plinth': return KITD['plinth_%s_%d' % (spec[2], spec[1])]
    if k == 'silph': return KITD[{M.BOARD_CHART: 'board_chart', M.BOARD_MAP: 'board_map', M.BOARD_NOTES: 'board_notes'}[spec[1]]]
    raise KeyError(spec)


STAIRS = {(16, 0): SOLID, (17, 0): SOLID, (18, 0): SOLID, (16, 1): SOLID, (17, 1): WARP, (18, 1): SOLID,
          (16, 2): WALK, (17, 2): WALK, (18, 2): WALK}


def layout(f, warps, encounters=None):
    out = []
    for y in range(f.h):
        for x in range(f.w):
            spec = f.c.get((x, y), M.FLOOR2)
            mid = cell_id(spec)
            if (x, y) in warps: col = WARP
            elif (x, y) in STAIRS: col = STAIRS[x, y]
            elif isinstance(spec, tuple): col = WALK if spec[0] == 'cab' else SOLID
            else: col = WALK if mid in WALK_IDS else SOLID
            if encounters and mid == M.FLOOR2 and encounters(x, y): mid = ENC_FLOOR
            out.append(mid | col)
    return out


def write_layout(folder, cells, border):
    d = P('data/layouts', folder); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % len(cells), *cells))
    open(os.path.join(d, 'border.bin'), 'wb').write(border)


def main():
    if os.path.exists(KIT) and not CHECK: raise SystemExit('kit.json is there: already installed. Not running twice.')
    build()
    f1 = M.floor1(True); f2 = M.floor2(True)
    c1 = layout(f1, {(9, 12), (10, 12), (17, 1)})
    # 2F keeps its wild encounters (Magnemite and friends) on the open floor in the middle, as today
    c2 = layout(f2, {(17, 1)}, encounters=lambda x, y: 5 <= x <= 16 and 3 <= y <= 13)
    print('new tiles %d (free slots left %d), new metatiles %d (HolonLab now %d)' % (len(new_tiles), len(FREE), len(METAS) - N0, len(METAS)))
    if CHECK: return
    # tiles
    px = lab_im.load()
    for slot, t in new_tiles.items():
        for y in range(8):
            for x in range(8): px[slot % 16 * 8 + x, slot // 16 * 8 + y] = t[y][x]
    lab_im.save(os.path.join(LAB, 'tiles.png'), bits=4)
    # palettes: 10 gets the cable (lit) and the slot's darks; 11 and 12 are copies of it
    p10 = A.cable2_pal(True)
    jasc = lambda p: 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c[:3]) for c in p)  # noqa: E731
    for n in (10, 11, 12):
        p = list(p10)
        if n != 10: p[15] = A.lab_pal(n)[15]                                  # palette 11's entry 15 is drawn with: kept
        open(os.path.join(LAB, 'palettes', '%02d.pal' % n), 'w', newline='').write(jasc(p))
    # metatiles
    open(os.path.join(HL, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in METAS))
    open(os.path.join(HL, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(ATTRS), *ATTRS))
    # layouts
    border = open(P('data/layouts/HolonResearchTower_2F/border.bin'), 'rb').read()
    write_layout('HolonResearchTower_1F', c1, open(P('data/layouts/Route119_WeatherInstitute_1F/border.bin'), 'rb').read())
    write_layout('HolonResearchTower_2F', c2, border)
    lj = P('data/layouts/layouts.json'); L = json.load(open(lj))
    for l in L['layouts']:
        if l and l['id'] == 'LAYOUT_HOLON_RESEARCH_TOWER_2F': l['height'] = 14; l2 = l
    if not any(l and l['id'] == 'LAYOUT_HOLON_RESEARCH_TOWER_1F' for l in L['layouts']):
        n = dict(l2); n.update({'id': 'LAYOUT_HOLON_RESEARCH_TOWER_1F', 'name': 'HolonResearchTower_1F_Layout', 'height': 13,
                                'border_filepath': 'data/layouts/HolonResearchTower_1F/border.bin',
                                'blockdata_filepath': 'data/layouts/HolonResearchTower_1F/map.bin'})
        L['layouts'].append(n)
    open(lj, 'w').write(json.dumps(L, indent=2, ensure_ascii=False) + '\n')
    json.dump({'metatiles': KITD, 'new_tiles': sorted(new_tiles), 'off_palette': {str(k): v for k, v in A.DEAD2.items()},
               'lit_palette': {str(k): v for k, v in A.LIT2.items()}}, open(KIT, 'w'), indent=1)
    print('wrote', KIT)


if __name__ == '__main__':
    main()
