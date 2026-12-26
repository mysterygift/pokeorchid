"""Reading and writing Gen 3 tilesets for the Galangal Forest / Challenger's Trail install.

Sec builds a secondary tileset from scratch: pieces copied from other tilesets (their tiles and palettes come along) and new art
given as opaque 16 x 16 pictures in one of General's palettes. Tiles are shared when equal, flips included.
"""
import os, re, struct, json
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TS = os.path.join(ROOT, 'data', 'tilesets')
NORMAL, COVERED, SPLIT = 0, 1, 2


def behaviours():
    """MB_* name -> value, counted from the enum (it has no explicit values)"""
    src = open(os.path.join(ROOT, 'include', 'constants', 'metatile_behaviors.h')).read()
    body = src[src.index('enum {') + 6:src.index('};')]
    names = [m.group(1) for m in re.finditer(r'^\s*(MB_\w+)\s*,', body, re.M)]
    return {n: i for i, n in enumerate(names)}


MB = behaviours()


def load_pal(path):
    v = open(path).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]


def save_pal(path, cols):
    with open(path, 'w') as f:
        f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in cols))


class Set:
    """an installed tileset: rel is 'primary/general' or 'secondary/tosa_port'"""
    def __init__(s, rel):
        s.rel = rel; s.dir = os.path.join(TS, rel); s.secondary = rel.startswith('secondary')
        im = Image.open(os.path.join(s.dir, 'tiles.png')); s.png_pal = im.getpalette()[:48]; px = im.load()
        s.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8))
                   for ty in range(im.height // 8) for tx in range(im.width // 8)]
        s.pals = [load_pal(os.path.join(s.dir, 'palettes', '%02d.pal' % i)) for i in range(16)]
        mt = open(os.path.join(s.dir, 'metatiles.bin'), 'rb').read(); at = open(os.path.join(s.dir, 'metatile_attributes.bin'), 'rb').read()
        s.mt = [list(struct.unpack('<8H', mt[i * 16:i * 16 + 16])) for i in range(len(mt) // 16)]
        s.at = list(struct.unpack('<%dH' % (len(at) // 2), at))
        s.base = 512 if s.secondary else 0

    def meta(s, mid): return s.mt[mid - s.base], s.at[mid - s.base]

    def tile(s, t):
        """pixels of tile number t (primary numbers below 512)"""
        return s.tiles[t - s.base]

    def save(s):
        w = 128; n = len(s.tiles); rows = (n + 15) // 16
        im = Image.new('P', (w, rows * 8)); im.putpalette(s.png_pal + [0] * (768 - len(s.png_pal))); px = im.load()
        for i, t in enumerate(s.tiles):
            tx, ty = i % 16, i // 16
            for y in range(8):
                for x in range(8): px[tx * 8 + x, ty * 8 + y] = t[y][x]
        im.save(os.path.join(s.dir, 'tiles.png'))
        open(os.path.join(s.dir, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in s.mt))
        open(os.path.join(s.dir, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(s.at), *s.at))
        for i, p in enumerate(s.pals): save_pal(os.path.join(s.dir, 'palettes', '%02d.pal' % i), p)


def flips(t):
    h = tuple(tuple(r[::-1]) for r in t); v = tuple(t[::-1]); hv = tuple(tuple(r[::-1]) for r in t[::-1])
    return ((t, 0), (h, 1), (v, 2), (hv, 3))


GENERAL = None


def general():
    global GENERAL
    if GENERAL is None: GENERAL = Set('primary/general')
    return GENERAL


class Sec:
    """a new secondary tileset, built from nothing; ids start at 0x200"""
    def __init__(s, pals_from=None):
        s.tiles = [tuple(tuple(0 for _ in range(8)) for _ in range(8))]
        s.index = {s.tiles[0]: (0, 0)}
        g = general()
        s.pals = [list(g.pals[i]) for i in range(6)] + [None] * 10
        s.mt = []; s.at = []; s.names = {}
        s.free_tiles = None            # for patching an existing set: the slots that may be written

    # ---- palettes and tiles ----
    def slot(s, cols):
        cols = list(cols)
        for i in range(6, 13):
            if s.pals[i] == cols: return i
        for i in range(6, 13):
            if s.pals[i] is None: s.pals[i] = cols; return i
        raise RuntimeError('no palette slot left')

    def add_tile(s, t):
        """(tile number, flip bits); tile numbers from 512"""
        for f, k in flips(t):
            if f in s.index: i, k0 = s.index[f]; return 512 + i if i else 0, k ^ k0
        i = len(s.tiles); s.tiles.append(t); s.index[t] = (i, 0)
        return 512 + i, 0

    def entry(s, t, pal, flip=0):
        n, k = s.add_tile(t); return n | ((flip ^ k) << 10) | (pal << 12)

    # ---- metatiles ----
    def add(s, name, entries, attr):
        if name in s.names: return s.names[name]
        mid = 0x200 + len(s.mt); s.mt.append(list(entries)); s.at.append(attr); s.names[name] = mid
        return mid

    def copy(s, src, mid, name=None, layer=None, behaviour=None):
        """copy metatile mid of Set src: its secondary tiles and palettes come along; primary tiles stay General's"""
        e, a = src.meta(mid); out = []
        for v in e:
            t, f, p = v & 1023, (v >> 10) & 3, v >> 12
            if t < 512 and (p < 6 or not src.secondary):
                if src.rel not in ('primary/general',) and not src.secondary: raise RuntimeError('copy from a primary other than General')
                out.append(v); continue
            px = src.tile(t) if t >= 512 or not src.secondary else general().tile(t)
            out.append(s.entry(px, s.slot(src.pals[p]), f))
        if layer is not None: a = (a & 0x0FFF) | (layer << 12)
        if behaviour is not None: a = (a & ~0xFF) | behaviour
        return s.add(name or (src.rel, mid), out, a)

    def picture(s, name, im, pal, behaviour=0, layer=COVERED, under=None):
        """a new 16 x 16 picture. With under=None it fills the bottom layer, opaque, every colour from General palette pal.
        With under=(Set, metatile) its bottom layer is that metatile's, and the picture goes on top (index 0 clear)"""
        cols = general().pals[pal]; inv = {}
        for i, c in enumerate(cols):
            if i: inv.setdefault(c, i)           # index 0 is clear, never a colour
        px = im.convert('RGBA').load(); grid = [[0] * 16 for _ in range(16)]
        for y in range(16):
            for x in range(16):
                r, g, b, a = px[x, y]
                if a < 128:
                    if under is None: raise RuntimeError('%s: clear pixel in an opaque picture' % (name,))
                    continue
                if (r, g, b) not in inv:
                    raise RuntimeError('%s: colour %s not in General palette %d' % (name, (r, g, b), pal))
                grid[y][x] = inv[(r, g, b)]
        quads = [tuple(tuple(grid[qy * 8 + y][qx * 8 + x] for x in range(8)) for y in range(8)) for qy in (0, 1) for qx in (0, 1)]
        es = [s.entry(q, pal) for q in quads]
        if under is None: entries = es + [0, 0, 0, 0]
        else:
            ue, _ = under[0].meta(under[1]); entries = list(ue[:4]) + es
        return s.add(name, entries, (layer << 12) | behaviour)

    # ---- writing ----
    def write(s, rel, png_pal=None):
        d = os.path.join(TS, rel); os.makedirs(os.path.join(d, 'palettes'), exist_ok=True)
        n = len(s.tiles); rows = max(1, (n + 15) // 16)
        im = Image.new('P', (128, rows * 8)); pal = s.pals[6] or [(0, 0, 0)] * 16
        flat = [v for c in pal for v in c]; im.putpalette(flat + [0] * (768 - len(flat))); px = im.load()
        for i, t in enumerate(s.tiles):
            for y in range(8):
                for x in range(8): px[(i % 16) * 8 + x, (i // 16) * 8 + y] = t[y][x]
        im.save(os.path.join(d, 'tiles.png'))
        open(os.path.join(d, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in s.mt))
        open(os.path.join(d, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(s.at), *s.at))
        for i in range(16): save_pal(os.path.join(d, 'palettes', '%02d.pal' % i), s.pals[i] or [(0, 0, 0)] * 16)
        return n, len(s.mt)


def layouts():
    return json.load(open(os.path.join(ROOT, 'data', 'layouts', 'layouts.json')))


def read_bin(path, w):
    b = open(os.path.join(ROOT, path), 'rb').read(); v = struct.unpack('<%dH' % (len(b) // 2), b)
    return [list(v[y * w:(y + 1) * w]) for y in range(len(v) // w)]


def write_bin(path, rows):
    p = os.path.join(ROOT, path); os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(b''.join(struct.pack('<%dH' % len(r), *r) for r in rows))


def register(name, rel, comment):
    """add gTileset_<name> to the C tables (headers.h, graphics.h, metatiles.h, tilesets.h), once"""
    hdr = os.path.join(ROOT, 'src', 'data', 'tilesets', 'headers.h')
    if ('gTileset_%s =' % name) in open(hdr).read(): return False
    with open(hdr, 'a') as f:
        f.write('\n// %s\nconst struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_%s,\n'
                '    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n'
                '    .callback = NULL,\n};\n' % (comment, name, name, name, name, name))
    with open(os.path.join(ROOT, 'src', 'data', 'tilesets', 'graphics.h'), 'a') as f:
        f.write('\nconst u32 gTilesetTiles_%s[] = INCGFX_U32("data/tilesets/%s/tiles.png", ".4bpp.fastSmol");\n'
                'const u16 gTilesetPalettes_%s[][16] =\n{\n%s};\n' % (name, rel, name,
                ''.join('    INCGFX_U16("data/tilesets/%s/palettes/%02d.pal", ".gbapal"),\n' % (rel, i) for i in range(16))))
    with open(os.path.join(ROOT, 'src', 'data', 'tilesets', 'metatiles.h'), 'a') as f:
        f.write('\nconst u16 gMetatiles_%s[] = INCBIN_U16("data/tilesets/%s/metatiles.bin");\n'
                'const u16 gMetatileAttributes_%s[] = INCBIN_U16("data/tilesets/%s/metatile_attributes.bin");\n' % (name, rel, name, rel))
    th = os.path.join(ROOT, 'include', 'tilesets.h'); s = open(th).read()
    i = s.rindex('extern const struct Tileset gTileset_'); j = s.index('\n', i) + 1
    open(th, 'w').write(s[:j] + 'extern const struct Tileset gTileset_%s;\n' % name + s[j:])
    return True


def wet_metatiles(primary='gTileset_General'):
    """General's metatiles that the maps using it mostly lay as water (collision 0, elevation 1)"""
    import collections
    tally = collections.defaultdict(collections.Counter)
    for l in layouts()['layouts']:
        if not l or l.get('primary_tileset') != primary: continue
        p = os.path.join(ROOT, l['blockdata_filepath'])
        if not os.path.exists(p): continue
        b = open(p, 'rb').read()
        for v in struct.unpack('<%dH' % (len(b) // 2), b):
            if (v & 1023) < 512: tally[v & 1023][(v >> 10 & 3, v >> 12)] += 1
    return {m for m, c in tally.items() if c.most_common(1)[0][0] == (0, 1)}


def _set(*names): return {MB[n] for n in names if n in MB}
NORTH_BLOCKED = _set('MB_IMPASSABLE_NORTH', 'MB_IMPASSABLE_NORTHEAST', 'MB_IMPASSABLE_NORTHWEST', 'MB_IMPASSABLE_SOUTH_AND_NORTH', 'MB_BEAM_ACROSS', 'MB_BEAM_ACROSS_WINDY')
SOUTH_BLOCKED = _set('MB_IMPASSABLE_SOUTH', 'MB_IMPASSABLE_SOUTHEAST', 'MB_IMPASSABLE_SOUTHWEST', 'MB_IMPASSABLE_SOUTH_AND_NORTH', 'MB_BEAM_ACROSS', 'MB_BEAM_ACROSS_WINDY')
EAST_BLOCKED = _set('MB_IMPASSABLE_EAST', 'MB_IMPASSABLE_NORTHEAST', 'MB_IMPASSABLE_SOUTHEAST', 'MB_IMPASSABLE_WEST_AND_EAST', 'MB_SECRET_BASE_BREAKABLE_DOOR', 'MB_BEAM_UP_DOWN')
WEST_BLOCKED = _set('MB_IMPASSABLE_WEST', 'MB_IMPASSABLE_NORTHWEST', 'MB_IMPASSABLE_SOUTHWEST', 'MB_IMPASSABLE_WEST_AND_EAST', 'MB_SECRET_BASE_BREAKABLE_DOOR', 'MB_BEAM_UP_DOWN')


def blocked(dx, dy, frm, to):
    """event_object_movement.c's directional check: the square you leave and the one you enter, by behaviour"""
    if dy > 0: return frm in SOUTH_BLOCKED or to in NORTH_BLOCKED
    if dy < 0: return frm in NORTH_BLOCKED or to in SOUTH_BLOCKED
    if dx < 0: return frm in WEST_BLOCKED or to in EAST_BLOCKED
    return frm in EAST_BLOCKED or to in WEST_BLOCKED
