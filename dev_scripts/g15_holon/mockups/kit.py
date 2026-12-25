"""G15 (Holon's places): shared drawing for the mockups. Read only: nothing here writes a map or a tileset.

Set       a secondary tileset as it would be with the new pieces added: copies of other tilesets' metatiles (recoloured into a
          free palette slot when needed) and new art, every 8x8 tile merged with any equal one (flips included), so the tile and
          metatile counts on the sheets are what an install would cost.
Grid      a map as text, turned into General's (and Holon's) metatiles: trees, grass, tall grass, sand on the sea, ponds, paths.
Sheet     a page: a title, pictures with captions, notes.
"""
import os, sys, struct, json
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hr                                                                       # noqa: E402
ROOT, D = hr.ROOT, hr.D
OUT = HERE
PICS = D('graphics', 'object_events', 'pics')


# ---------------------------------------------------------------- text
def font(n, bold=False):
    return ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc', n, index=1 if bold else 0)


def wrap(d, text, f, width):
    out = []
    for para in text.split('\n'):
        cur = ''
        for w in para.split(' '):
            t = (cur + ' ' + w).strip()
            if d.textlength(t, font=f) > width and cur: out.append(cur); cur = w
            else: cur = t
        out.append(cur)
    return out


def paragraph(d, x, y, text, f, width, fill=(30, 34, 32), lead=1.35):
    for line in wrap(d, text, f, width):
        d.text((x, y), line, font=f, fill=fill); y += int(f.size * lead)
    return y


# ---------------------------------------------------------------- sprites
def pic(rel, frame=0, w=16, h=None):
    """an overworld picture (graphics/object_events/pics/<rel>.png) as RGBA, index 0 clear"""
    b = Image.open(os.path.join(PICS, rel + '.png')); h = h or min(b.height, 32)
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()]); a = b.convert('RGBA'); a.putalpha(z)
    return a.crop((frame * w, 0, frame * w + w, h))


def mon(species, frame=0):
    b = Image.open(D('graphics', 'pokemon', species, 'overworld.png'))
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()]); a = b.convert('RGBA'); a.putalpha(z)
    s = 32 if b.width >= 32 else b.width
    return a.crop((frame * s, 0, frame * s + s, s))


PLAYER = lambda: pic('people/brendan/walking', 0)                                # noqa: E731
P = {
    'player': PLAYER, 'may': lambda: pic('people/may/walking', 0),
    'researcher': lambda: pic('people/holon_researcher'), 'expert_m': lambda: pic('people/expert_m'), 'expert_f': lambda: pic('people/expert_f'),
    'farmer_m': lambda: pic('people/farmer_m'), 'farmer_f': lambda: pic('people/farmer_f'), 'lass': lambda: pic('people/lass'),
    'hiker': lambda: pic('people/hiker'), 'camper': lambda: pic('people/camper'), 'picnicker': lambda: pic('people/picnicker'),
    'man': lambda: pic('people/man_4'), 'woman': lambda: pic('people/woman_5'), 'girl': lambda: pic('people/girl_2'), 'boy': lambda: pic('people/boy_1'),
    'sailor': lambda: pic('people/sailor'), 'scientist': lambda: pic('people/scientist_1'), 'old_man': lambda: pic('people/old_man'),
    'old_woman': lambda: pic('people/old_woman'), 'ruin_maniac': lambda: pic('people/ruin_maniac'), 'cooltrainer_m': lambda: pic('people/cooltrainer_m'),
    'fisherman': lambda: pic('people/fisherman'), 'swimmer': lambda: pic('people/swimmer_m_water'), 'black_belt': lambda: pic('people/black_belt'),
    'psychic_f': lambda: pic('people/psychic_f'), 'beauty': lambda: pic('people/beauty'), 'bug_catcher': lambda: pic('people/bug_catcher'),
    'ball': lambda: pic('misc/ball_poke', 0, 16, 16), 'rock': lambda: pic('misc/breakable_rock', 0, 16, 16), 'boulder': lambda: pic('misc/pushable_boulder', 0, 16, 16),
    'boat': lambda: pic('misc/mr_brineys_boat', 0, 32, 32), 'sphere': lambda: pic('misc/holon_sphere', 0, 32, 32),
    'castform': lambda: mon('castform'), 'cynthia': lambda: pic('people/cynthia'),
}


def sprite(k):
    if isinstance(k, Image.Image): return k
    if k in P:
        try: return P[k]()
        except FileNotFoundError: pass
    for rel in ('people/' + k, 'misc/' + k):
        if os.path.exists(os.path.join(PICS, rel + '.png')): return pic(rel)
    if os.path.exists(D('graphics', 'pokemon', k, 'overworld.png')): return mon(k)
    raise KeyError(k)


# ---------------------------------------------------------------- tilesets with pieces added
def _flip(px, f):
    rows = px[::-1] if f & 2 else px
    return tuple(tuple(r[::-1]) if f & 1 else tuple(r) for r in rows)


class _TS:
    pass


class Set:
    """a secondary tileset, plus pieces. keep: the metatiles that must stay (the rest, and the tiles and palettes only they use, are free)"""

    def __init__(self, pair, keep=None, name=''):
        self.name = name; self.prim = pair.p
        s = _TS(); s.tiles = list(pair.s.tiles); s.pals = [list(p) for p in pair.s.pals]; s.meta = [list(m) for m in pair.s.meta]; s.attr = list(pair.s.attr)
        while len(s.tiles) < 512: s.tiles.append(((0,) * 8,) * 8)
        self.s = s; self.pair = hr.Pair(pair.p, s)
        n = len(s.meta)
        keep = set(range(512, 512 + n)) if keep is None else set(keep)
        self.keep = keep
        need_t, need_p = {0}, set()
        for m in keep:
            if m < 512 or m - 512 >= n: continue
            for e in s.meta[m - 512]:
                if e & 1023 >= 512: need_t.add((e & 1023) - 512)
                if e & 1023 or e: need_p.add(e >> 12)
        self.free_tiles = [i for i in range(1, 496) if i not in need_t]          # 496-511: the doors' frames
        self.free_meta = [i for i in range(1, 512) if i >= n or 512 + i not in keep]
        self.free_pals = [p for p in range(6, 13) if p not in need_p]
        self.used_tiles = {}                                                     # tile slot -> group
        self.index = {}
        for i in range(512):
            if i in need_t and i: self.index.setdefault(bytes(v for r in s.tiles[i] for v in r), i)
        self.new_meta = {}                                                       # id -> (group, name)
        self.pal_owner = {}
        self.groups = {}

    # palettes
    def palette(self, slot, colours, owner):
        colours = [tuple(c[:3]) for c in colours] + [(0, 0, 0)] * (16 - len(colours))
        if slot in self.pal_owner:
            assert self.s.pals[slot] == colours, ('palette %d is %s already' % (slot, self.pal_owner[slot]))
            return slot
        assert slot in self.free_pals, ('palette %d is not free' % slot, self.free_pals)
        self.s.pals[slot] = colours; self.pal_owner[slot] = owner; return slot

    def find_palette(self, colours, owner):
        colours = [tuple(c[:3]) for c in colours] + [(0, 0, 0)] * (16 - len(colours))
        for k, o in self.pal_owner.items():
            if self.s.pals[k] == colours: return k
        left = [p for p in self.free_pals if p not in self.pal_owner]
        assert left, ('no palette left for', owner, self.pal_owner)
        return self.palette(left[0], colours, owner)

    # tiles
    def tile(self, px, group):
        px = tuple(tuple(r) for r in px)
        if not any(any(r) for r in px): return 0
        for f in range(4):
            b = bytes(v for r in _flip(px, f) for v in r)
            if b in self.index:
                i = self.index[b]; self.groups.setdefault(group, {'t': set(), 'm': set()})['t'].add(i)
                return (512 + i) | f << 10
        free = [i for i in self.free_tiles if i not in self.used_tiles]
        assert free, ('no tiles left', group)
        i = free[0]; self.used_tiles[i] = group; self.s.tiles[i] = px; self.index[bytes(v for r in px for v in r)] = i
        self.groups.setdefault(group, {'t': set(), 'm': set()})['t'].add(i)
        return 512 + i

    def _meta(self, entries, attr, group, name):
        free = [i for i in self.free_meta if 512 + i not in self.new_meta]
        assert free, ('no metatiles left', group)
        i = free[0]
        while len(self.s.meta) <= i: self.s.meta.append([0] * 8); self.s.attr.append(0)
        self.s.meta[i] = list(entries); self.s.attr[i] = attr; self.new_meta[512 + i] = (group, name)
        self.groups.setdefault(group, {'t': set(), 'm': set()})['m'].add(512 + i)
        return 512 + i

    def add(self, name, art, pal, under=None, covered=True, behaviour=0, group=None, replace_top=False):
        """art: 16 x 16 palette indices (0 clear) in palette `pal`, drawn over metatile `under` (its bottom layer)"""
        group = group or name; lo = [0] * 4
        if under is not None:
            m = self.pair.meta(under); assert replace_top or not any(e & 1023 for e in m[4:]), ('the ground has a top layer already', hex(under)); lo = list(m[:4])
        hi = []
        for q in range(4):
            px = [[art[(q >> 1) * 8 + y][(q & 1) * 8 + x] for x in range(8)] for y in range(8)]
            t = self.tile(px, group); hi.append(t | pal << 12 if t else 0)
        if under is None: lo, hi = hi, [0] * 4                                    # a solid square goes in the bottom layer
        return self._meta(lo + hi, behaviour | (0x1000 if covered else 0), group, name)

    def add_rgba(self, name, img, pal, under=None, covered=True, behaviour=0, group=None, replace_top=False):
        """img: a 16 x 16 RGBA picture in the colours of palette `pal` (clear = alpha 0)"""
        cols = {tuple(c): i for i, c in enumerate(self.s.pals[pal]) if i}; px = img.load(); art = [[0] * 16 for _ in range(16)]
        for y in range(16):
            for x in range(16):
                c = px[x, y]
                if c[3] < 128: continue
                k = tuple(c[:3])
                if k not in cols: k = min(cols, key=lambda q: sum((a - b) ** 2 for a, b in zip(q, k)))
                art[y][x] = cols[k]
        return self.add(name, art, pal, under, covered, behaviour, group, replace_top)

    def piece(self, name, img, pal, under=None, covered=True, group=None, replace_top=False, behaviour=0):
        """a picture w*16 x h*16 cut into metatiles -> rows of ids (a square with nothing drawn on it stays the ground)"""
        w, h = img.width // 16, img.height // 16; group = group or name; out = []
        for y in range(h):
            row = []
            for x in range(w):
                c = img.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)); u = under[y][x] if isinstance(under, list) else under
                if c.getextrema()[3][1] == 0: row.append(u); continue
                row.append(self.add_rgba('%s_%d_%d' % (name, x, y), c, pal, u, covered, behaviour, group, replace_top))
            out.append(row)
        return out

    def top_rgba(self, m):
        """a metatile's top layer alone"""
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 0)); hr._top(self.pair, im, m, 0, 0); return im

    def copy(self, pair, mid, palmap=None, group='copy', name=None, loose=()):
        """loose: their palettes whose tiles may land in one of ours with other colours (a recolour)"""
        """another tileset's metatile, its own tiles copied in; palmap: their palette -> ours (their colours are copied over)"""
        palmap = palmap or {}; ents = []
        for e in pair.meta(mid):
            n, p = e & 1023, e >> 12
            if n < 512 and pair.tile(n) != self.pair.tile(n): n = -1                 # their primary's tile isn't ours (an older General): copy it
            if 0 <= n < 512 and p < 6: ents.append(e); continue                       # General's own tile in General's colours
            q = palmap.get(p, p)
            px = pair.tile(e & 1023)
            if n < 0 and p < 6:                                                      # an older General's tile in its colours: matched to ours
                t = self.tile(px, group); ents.append((t ^ (e & 0xc00)) | p << 12 if t else 0); continue
            if p >= 6:
                if p in loose: pass
                elif q in self.pal_owner:                                      # a palette set up already: the colours this tile uses must agree
                    used = {v for r in px for v in r if v}
                    bad = [i for i in used if tuple(pair.pal(p)[i][:3]) != tuple(self.s.pals[q][i][:3])]
                    assert not bad, ('palette', q, 'differs at', bad, group, hex(mid))
                else: self.palette(q, pair.pal(p), f'{group} (their {p})')
            if 0 <= n < 512: ents.append(e & 0x0fff | q << 12); continue
            t = self.tile(px, group)
            ents.append((t ^ (e & 0xc00) if t else 0) | q << 12 if t else 0)
        return self._meta(ents, pair.attr(mid), group, name or '%s_%03X' % (group, mid))

    def same(self, pair, mid):
        """a metatile this set keeps that draws exactly like `mid` of `pair`, or None"""
        if not hasattr(self, '_looks'):
            self._looks = {}
            for m in sorted(self.keep):
                if m >= 512 and m - 512 < len(self.s.meta): self._looks.setdefault(self.img(m).tobytes(), m)
        return self._looks.get(pair.metatile_img(mid).tobytes())

    def auto_palmap(self, pair, mids, group):
        """their palettes (6-15) -> ours: one of ours with the same colours on every index their tiles use, else a free slot"""
        use = {}
        for m in mids:
            for e in pair.meta(m):
                p = e >> 12
                if p >= 6 and e & 1023: use.setdefault(p, set()).update(v for r in pair.tile(e & 1023) for v in r if v)
        out = {}
        for p, idx in sorted(use.items()):
            ok = [q for q in range(6, 13) if (q not in self.free_pals or q in self.pal_owner) and all(tuple(self.s.pals[q][i][:3]) == tuple(pair.pal(p)[i][:3]) for i in idx)]
            if ok: out[p] = ok[0]; continue
            left = [q for q in self.free_pals if q not in self.pal_owner]
            assert left, ('no palette left for', group, p)
            self.palette(left[0], pair.pal(p), '%s (their %d)' % (group, p)); out[p] = left[0]
        return out

    def copies(self, pair, rows, palmap=None, group='copy', loose=(), reuse=False):
        memo = {}
        def one(v):
            if v is None or v < 512: return v
            if v not in memo: memo[v] = (reuse and self.same(pair, v)) or self.copy(pair, v, palmap, group, loose=loose)
            return memo[v]
        return [[one(v) for v in r] for r in rows]

    def cost(self, group):
        g = self.groups.get(group, {'t': set(), 'm': set()})
        return len([t for t in g['t'] if self.used_tiles.get(t) is not None]), len(g['m'])

    def report(self):
        t_used = len(self.used_tiles); m_used = len(self.new_meta)
        return dict(tiles_new=t_used, tiles_free=len(self.free_tiles) - t_used, metas_new=m_used, metas_free=len(self.free_meta) - m_used,
                    pals=dict(self.pal_owner), pals_free=[p for p in self.free_pals if p not in self.pal_owner])

    # drawing
    def img(self, m):
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 0)); self.pair.draw(im, m, 0, 0); return im


WILD, TOWN = ('HolonLake', 'HolonMirageForest'), ('HolonVillage',)


def holon_keep(maps=WILD + TOWN, art=True):
    """what a copy of gTileset_Holon must keep: everything the maps place, and (art) Holon's own art (0x320-0x36F) and the route
    gatehouse (0x370-)"""
    k = set()
    for n in maps:
        d, w, h, c = hr.load(n); k |= {v & 1023 for v in c if v & 1023 >= 512}
    if art: k |= set(range(0x320, 0x200 + len(hr.holon_pair().s.meta)))
    return k


def holon_set(prune=True, maps=WILD + TOWN, art=True, name='gTileset_Holon'):
    return Set(hr.holon_pair(), holon_keep(maps, art) if prune else None, name)


# ---------------------------------------------------------------- maps as text
TREE_TOP, TREE, TREE_FOOT = 0x0E, 0xC6, (0x16, 0x17)
GRASS, GRASS2, TALL, TALL_FOOT = 0x01, 0x04, 0x15, 0x208
SEA, SAND = 0x170, 0x124
SHORE = dict(t=0x11C, b=0x12C, l=0x123, r=0x125, tl=0x11B, tr=0x11D, bl=0x12B, br=0x12D, itl=0x13D, itr=0x13E, ibl=0x145, ibr=0x146)
PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, 'c': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}
ROCKS = dict(big=[[0x334, 0x336], [0x339, 0x33A]], small=0x331, pebble=0x333, stone=0x35C, post=0x35A)
WALK = 0, 3
SOLID = 1, 0


class Grid:
    """rows of letters -> metatile ids. '.' grass  ',' grass with flowers  '"' tall grass  'T' trees  's' sand  '~' sea  'w' pond  'p' path"""

    def __init__(self, w, h, fill='T'):
        self.w, self.h = w, h; self.c = [[fill] * w for _ in range(h)]; self.over = {}; self.col = {}; self.people = []; self.tags = []

    def at(self, x, y, out='T'):
        return self.c[y][x] if 0 <= x < self.w and 0 <= y < self.h else out

    def rect(self, x0, y0, x1, y1, ch):
        for y in range(max(0, y0), min(self.h, y1 + 1)):
            for x in range(max(0, x0), min(self.w, x1 + 1)): self.c[y][x] = ch

    def blob(self, cx, cy, rx, ry, ch, snap2=True):
        """an ellipse, squared off to 2x2 blocks so tree edges stay even"""
        for y in range(self.h):
            for x in range(self.w):
                X, Y = (x // 2 * 2 + 1, y // 2 * 2 + 1) if snap2 else (x, y)
                if ((X - cx) / rx) ** 2 + ((Y - cy) / ry) ** 2 <= 1: self.c[y][x] = ch

    def text(self, x0, y0, rows, keep=' '):
        for j, r in enumerate(rows):
            for i, ch in enumerate(r):
                if ch != keep and 0 <= x0 + i < self.w and 0 <= y0 + j < self.h: self.c[y0 + j][x0 + i] = ch

    def stamp(self, x, y, rows, solid=None):
        for j, r in enumerate(rows):
            for i, v in enumerate(r):
                if v is not None:
                    self.over[x + i, y + j] = v
                    if solid is not None: self.col[x + i, y + j] = SOLID if solid else WALK

    def put(self, x, y, who):
        self.people.append((x, y, who))

    def tag(self, x, y, label, colour=(255, 214, 64)):
        self.tags.append((x, y, label, colour))

    # the letters' own pieces
    def _tree(self, x, y):
        up, dn = self.at(x, y - 1), self.at(x, y + 1)
        if dn != 'T': return TREE_FOOT[x & 1]
        if up != 'T': return TREE_TOP
        return TREE

    def _sand(self, x, y):
        sea = lambda a, b: self.at(a, b, 's') == '~'                              # noqa: E731
        U, Dn, L, R = sea(x, y - 1), sea(x, y + 1), sea(x - 1, y), sea(x + 1, y)
        if U and L: return SHORE['tl']
        if U and R: return SHORE['tr']
        if Dn and L: return SHORE['bl']
        if Dn and R: return SHORE['br']
        if U: return SHORE['t']
        if Dn: return SHORE['b']
        if L: return SHORE['l']
        if R: return SHORE['r']
        if sea(x - 1, y - 1): return SHORE['itl']
        if sea(x + 1, y - 1): return SHORE['itr']
        if sea(x - 1, y + 1): return SHORE['ibl']
        if sea(x + 1, y + 1): return SHORE['ibr']
        return SAND

    def _pond(self, x, y):
        land = lambda a, b: self.at(a, b, 'w') not in 'w~'                        # noqa: E731
        U, L, R = land(x, y - 1), land(x - 1, y), land(x + 1, y)
        if U and L: return 0x188
        if U and R: return 0x18A
        if U: return 0x189
        if L: return 0x190
        if R: return 0x192
        if land(x - 1, y - 1): return 0x198
        if land(x + 1, y - 1): return 0x19A
        return SEA

    def _path(self, x, y):
        p = lambda a, b: self.at(a, b, '.') in 'pP'                               # noqa: E731
        n, s, w, e = p(x, y - 1), p(x, y + 1), p(x - 1, y), p(x + 1, y)
        k = ('' if n else 'n') + ('' if s else 's')
        k = (k if k in ('n', 's') else '') + ('' if w else 'w') + ('' if e else 'e')
        k = k if k in PATH else 'c'
        return PATH[k]

    def _tall(self, x, y):
        return TALL if self.at(x, y + 1) == '"' else TALL_FOOT

    def cells(self):
        ids = [[0] * self.w for _ in range(self.h)]; col = [[WALK] * self.w for _ in range(self.h)]
        for y in range(self.h):
            for x in range(self.w):
                ch = self.c[y][x]
                m = {'T': self._tree, 's': self._sand, 'w': self._pond, 'p': self._path, '"': self._tall}.get(ch)
                if m: v = m(x, y)
                elif ch == '~': v = SEA
                elif ch == ',': v = GRASS2
                elif ch in '.': v = GRASS
                else: v = GRASS
                ids[y][x] = v
                col[y][x] = SOLID if ch == 'T' else (0, 1) if ch in '~w' else WALK
        for (x, y), v in self.over.items():
            if 0 <= x < self.w and 0 <= y < self.h: ids[y][x] = v
        for (x, y), v in self.col.items():
            if 0 <= x < self.w and 0 <= y < self.h: col[y][x] = v
        return ids, col


def draw(ids, pair, people=(), objects_first=True):
    """a map picture at 1x: ids (rows), people [(x, y, sprite key or picture)]"""
    w, h = len(ids[0]), len(ids)
    flat = [v for r in ids for v in r]
    im, _, _ = hr.render(cells=flat, w=w, pair=pair, objects=False, extra=[(y, x, sprite(k)) for x, y, k in people])
    return im


def scale(im, s):
    return im.resize((im.width * s, im.height * s), Image.NEAREST)


def marks(im, tags, s, r=9):
    """numbered or lettered pins at (x, y) squares, on a picture scaled by s"""
    d = ImageDraw.Draw(im); f = font(max(11, r + 3), True)
    for x, y, label, col in tags:
        cx, cy = x * 16 * s + 8 * s, y * 16 * s + 8 * s
        tw = d.textlength(label, font=f); rr = max(r, int(tw / 2) + 5)
        d.ellipse((cx - rr, cy - r, cx + rr, cy + r), fill=col, outline=(20, 20, 20), width=2)
        d.text((cx - tw / 2, cy - f.size / 2 - 1), label, font=f, fill=(20, 20, 20))
    return im


def outline(im, cells, s, col=(255, 90, 90), width=3, dash=False):
    """a box round a set of squares (x0, y0, x1, y1), on a picture scaled by s"""
    d = ImageDraw.Draw(im); x0, y0, x1, y1 = cells
    d.rectangle((x0 * 16 * s, y0 * 16 * s, (x1 + 1) * 16 * s - 1, (y1 + 1) * 16 * s - 1), outline=col, width=width)
    return im


def arrow(im, pts, s, col=(255, 214, 64), width=4):
    """a line through squares' centres, with a head"""
    d = ImageDraw.Draw(im); q = [(x * 16 * s + 8 * s, y * 16 * s + 8 * s) for x, y in pts]
    d.line(q, fill=col, width=width, joint='curve')
    (ax, ay), (bx, by) = q[-2], q[-1]
    import math
    a = math.atan2(by - ay, bx - ax); L = 6 * s
    d.polygon([(bx, by), (bx - L * math.cos(a - .5), by - L * math.sin(a - .5)), (bx - L * math.cos(a + .5), by - L * math.sin(a + .5))], fill=col)
    return im


def grid_numbers(im, w, h, s, every=5, col=(255, 255, 255, 90)):
    d = ImageDraw.Draw(im, 'RGBA'); f = font(10)
    for x in range(0, w, every): d.text((x * 16 * s + 2, 2), str(x), font=f, fill=(255, 255, 160, 255))
    for y in range(0, h, every): d.text((2, y * 16 * s + 2), str(y), font=f, fill=(255, 255, 160, 255))
    return im


# ---------------------------------------------------------------- pages
BG, INK, MUTED, RULE = (244, 243, 238), (28, 32, 30), (92, 100, 96), (200, 204, 198)


class Sheet:
    def __init__(self, title, sub='', width=1800):
        self.w = width; self.items = []; self.title, self.sub = title, sub

    def pic(self, im, caption='', at=None):
        self.items.append(('pic', im, caption)); return self

    def row(self, ims, captions=(), gap=24):
        self.items.append(('row', ims, list(captions) + [''] * (len(ims) - len(captions)), gap)); return self

    def text(self, t, size=17, bold=False, col=INK):
        self.items.append(('text', t, size, bold, col)); return self

    def head(self, t):
        self.items.append(('head', t)); return self

    def cols(self, blocks, size=16):
        """columns of (heading, text)"""
        self.items.append(('cols', blocks, size)); return self

    def save(self, path):
        pad = 40; W = self.w; scratch = ImageDraw.Draw(Image.new('RGB', (10, 10)))
        H = 0; plan = []
        ft, fs = font(34, True), font(18)
        H += pad + 44 + (30 if self.sub else 0) + 18
        for it in self.items:
            if it[0] == 'pic':
                im = it[1]; cap = it[2]
                ch = len(wrap(scratch, cap, font(16), W - 2 * pad)) * 22 + 10 if cap else 0
                plan.append((it, H)); H += im.height + ch + 24
            elif it[0] == 'row':
                ims, caps, gap = it[1], it[2], it[3]
                hh = max(i.height for i in ims)
                ch = max((len(wrap(scratch, c, font(15), i.width)) * 20 + 8 if c else 0) for i, c in zip(ims, caps))
                plan.append((it, H)); H += hh + ch + 24
            elif it[0] == 'text':
                f = font(it[2], it[3]); n = len(wrap(scratch, it[1], f, W - 2 * pad)); plan.append((it, H)); H += int(n * it[2] * 1.4) + 14
            elif it[0] == 'head':
                plan.append((it, H)); H += 44
            elif it[0] == 'cols':
                blocks, size = it[1], it[2]; n = len(blocks); cw = (W - 2 * pad - (n - 1) * 30) // n; f = font(size)
                hh = max(30 + len(wrap(scratch, t, f, cw)) * int(size * 1.4) for _, t in blocks)
                plan.append((it, H)); H += hh + 16
        H += pad
        im = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(im)
        y = pad; d.text((pad, y), self.title, font=ft, fill=INK); y += 44
        if self.sub: d.text((pad, y), self.sub, font=fs, fill=MUTED); y += 30
        d.line((pad, y + 4, W - pad, y + 4), fill=RULE, width=2)
        for it, y in plan:
            if it[0] == 'pic':
                p = it[1]; x = pad; im.paste(p.convert('RGB'), (x, y))
                if it[2]: paragraph(d, x, y + p.height + 6, it[2], font(16), W - 2 * pad, MUTED, 1.35)
            elif it[0] == 'row':
                x = pad
                for p, c in zip(it[1], it[2]):
                    im.paste(p.convert('RGB'), (x, y))
                    if c: paragraph(d, x, y + max(q.height for q in it[1]) + 6, c, font(15), p.width, MUTED, 1.3)
                    x += p.width + it[3]
            elif it[0] == 'text':
                paragraph(d, pad, y, it[1], font(it[2], it[3]), W - 2 * pad, it[4], 1.4)
            elif it[0] == 'head':
                d.text((pad, y + 8), it[1], font=font(24, True), fill=INK)
            elif it[0] == 'cols':
                blocks, size = it[1], it[2]; n = len(blocks); cw = (W - 2 * pad - (n - 1) * 30) // n
                for i, (hd, t) in enumerate(blocks):
                    x = pad + i * (cw + 30); d.text((x, y), hd, font=font(size + 2, True), fill=INK)
                    paragraph(d, x, y + 28, t, font(size), cw, INK, 1.4)
        im.save(path); print('wrote', os.path.relpath(path, ROOT), im.size)
        return im


def frame(im, label=None, col=(60, 66, 62), pad=0):
    """a thin border (and a label above) round a picture"""
    f = font(16, True); top = 24 if label else 0
    o = Image.new('RGB', (im.width + 4, im.height + 4 + top), BG); d = ImageDraw.Draw(o)
    if label: d.text((2, 2), label, font=f, fill=INK)
    d.rectangle((0, top, im.width + 3, im.height + 3 + top), outline=col, width=2); o.paste(im.convert('RGB'), (2, top + 2))
    return o
