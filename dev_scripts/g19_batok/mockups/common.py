"""G19 (Mt. Batok, all the way up): shared drawing for the mockups. Read only: nothing here writes a map or a tileset.

Caves are drawn with dev_scripts/tiksi/cavern.py in gTileset_Cave's brown rock (the rock all five Batok floors use today), plus
Victory Road's pieces from the same tileset: its pools, waterfalls, foam and ledges. Outside maps are drawn with
dev_scripts/kantu_falls/cliffs.py: General's mountain rock, grass, water and waterfalls, as on Kantu Falls, Faber Town and Route 302.

Cave text. Heights as cavern.py: '#' rock, '.' floor, ',' rough floor, '+' raised floor, '*' raised rough floor, '~' water, 's' steps.
Letters (all floor unless said):
  U ladder up (a warp)        H hole with a ladder down (a warp)    X way out to the south: the last floor row (a warp)
  D doorway north in a rock row (the rock cell is the warp)         F waterfall (a rock cell, in the face of a cliff)
  v ledge, hop south          < ledge, hop west                     > ledge, hop east
  o item ball                 i hidden item                         b Strength boulder
  t Trainer                   n person (not a Trainer)              k the Strength hiker (G2)
  g a G2 rock Pokemon         P the player, for scale               r loose rock (solid)
"""
import os, sys
from collections import deque
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cavern                                  # noqa: E402
from cavern import Room, SKIN                  # noqa: E402
from tk import Tiles, font, paragraph, wrap    # noqa: E402

BROWN = SKIN['brown']
SCALE = 3
PICS = os.path.join(ROOT, 'graphics', 'object_events', 'pics')

# Victory Road's pieces (gTileset_Cave + General), read off LAYOUT_VICTORY_ROAD_B2F
FALL_TOP = (0x0BB, 0x0B3, 0x0BC)      # General's waterfall, as Victory Road uses it in the cave
FALL = 0x0B9
FOAM = (0x374, 0x375, 0x376)
LEDGE_S = (0x24E, 0x252, 0x24F)
LEDGE_W, LEDGE_E = 0x238, 0x23B
LADDER_UP, LADDER_TOP, LADDER_DOWN = 0x23E, 0x20F, 0x205
ROCK_LOOSE = (0x202, 0x203)

COLOURS = dict(main=(255, 214, 64), surf=(90, 170, 255), fall=(150, 235, 255), strength=(255, 140, 60), item=(255, 255, 255),
               trainer=(255, 90, 90), warp=(120, 255, 140), fork=(235, 150, 255))


def sprite(rel, frame=0, w=16, h=None):
    """an overworld picture as RGBA (index 0 clear)"""
    b = Image.open(os.path.join(PICS, rel + '.png'))
    h = h or min(b.height, 32)
    z = Image.new('L', b.size)
    z.putdata([255 if v else 0 for v in b.getdata()])
    a = b.convert('RGBA')
    a.putalpha(z)
    return a.crop((frame * w, 0, frame * w + w, h))


def mon(species):
    p = os.path.join(ROOT, 'graphics', 'pokemon', species, 'overworld.png')
    b = Image.open(p)
    z = Image.new('L', b.size)
    z.putdata([255 if v else 0 for v in b.getdata()])
    a = b.convert('RGBA')
    a.putalpha(z)
    s = b.height if b.height <= 64 else 32
    return a.crop((0, 0, min(b.width, s), s))


SPR = {
    'P': lambda: sprite('people/brendan/walking', 0),
    'k': lambda: sprite('people/hiker', 0),
    't': lambda: sprite('people/hiker', 0),
    'n': lambda: sprite('people/camper', 0),
    'o': lambda: sprite('misc/ball_poke', 0, 16, 32),
    'b': lambda: sprite('misc/pushable_boulder', 0, 16, 16),
}
TRAINERS = {'hiker': 'people/hiker', 'camper': 'people/camper', 'picnicker': 'people/picnicker', 'black_belt': 'people/black_belt',
            'expert_m': 'people/expert_m', 'expert_f': 'people/expert_f', 'psychic_m': 'people/psychic_m', 'fisher': 'people/fisherman',
            'swimmer_m': 'people/swimmer_m_water', 'swimmer_f': 'people/swimmer_f_water', 'cooltrainer_f': 'people/cooltrainer_f'}


def paste_sprite(im, spr, x, y):
    im.paste(spr, (x * 16 + 8 - spr.width // 2, y * 16 + 16 - spr.height), spr)


class Cave:
    """a cave floor from rows of text; .ids/.col as cavern.Room.cells(), plus what the letters mean"""

    def __init__(self, name, text, size=None, seed=1, people=None, notes=None):
        rows = [r for r in text.strip('\n').split('\n')]
        self.name, self.raw = name, rows
        self.w, self.h = len(rows[0]), len(rows)
        if size:
            assert (self.w, self.h) == size, (name, 'is', self.w, self.h, 'not', size)
        self.marks = {}
        for y, r in enumerate(rows):
            for x, c in enumerate(r):
                if c not in '#.,+*~s':
                    self.marks.setdefault(c, []).append((x, y))
        # cavern sees falls and doorways as rock, ledges as the floor they sit on
        def base(x, y, c):
            if c == '~': return '.'                # water is drawn afterwards, Victory Road's way: edges on the water, shores walkable
            if c in '#.,+*s': return c
            if c in 'FD': return '#'
            if c in 'r': return '.'
            if c in 'v<>':                         # a ledge is the edge of the shelf it drops from
                around = [rows[b][a] for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)) if 0 <= a < self.w and 0 <= b < self.h]
                return '+' if any(a in '+*' for a in around) else '.'
            if c.isalpha():
                around = [rows[b][a] for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)) if 0 <= a < self.w and 0 <= b < self.h]
                return '+' if sum(a in '+*' for a in around) >= 2 else '.'
            return c
        text2 = '\n'.join(''.join(base(x, y, c) for x, c in enumerate(r)) for y, r in enumerate(rows))
        self.room = Room(text2, BROWN, seed)
        self.room.scatter = 1
        self.people = people or {}          # (x, y) -> sprite rel path, for 't' and 'n'
        self.notes = notes or []
        self.tags = []                      # (x, y, label, colour)
        self.build()

    def at(self, x, y):
        return self.raw[y][x] if 0 <= x < self.w and 0 <= y < self.h else '#'

    def build(self):
        r = self.room
        for x, y in self.marks.get('D', []):
            r.door(x, y)
        for x, y in self.marks.get('X', []):
            r.mat(x, y)
        ids, col = r.cells()
        self.ids, self.col = ids, col
        S = lambda x, y, m, c=None: self._set(x, y, m, c)
        self.water()
        for x, y in self.marks.get('U', []):
            S(x, y, LADDER_UP, (0, 3))
            if self.at(x, y - 1) == '#': S(x, y - 1, LADDER_TOP, (1, 0))
        for x, y in self.marks.get('H', []):
            S(x, y, LADDER_DOWN, (0, 3))
        for x, y in self.marks.get('r', []):
            S(x, y, ROCK_LOOSE[(x + y) % 2], (1, 0))
        for k in 'v':
            for x, y in self.marks.get(k, []):
                l, rr = self.at(x - 1, y) == 'v', self.at(x + 1, y) == 'v'
                S(x, y, LEDGE_S[1] if l and rr else LEDGE_S[0] if rr else LEDGE_S[2] if l else LEDGE_S[1], (0, 3))
        for x, y in self.marks.get('<', []):
            S(x, y, LEDGE_W, (0, 3))
        for x, y in self.marks.get('>', []):
            S(x, y, LEDGE_E, (0, 3))
        falls = set(self.marks.get('F', []))
        for x, y in falls:
            top = (x, y - 1) not in falls
            if top:
                l, rr = (x - 1, y) not in falls, (x + 1, y) not in falls
                S(x, y, FALL_TOP[0] if l else FALL_TOP[2] if rr else FALL_TOP[1], (0, 1))
            else:
                S(x, y, FALL, (0, 1))
            if (x, y + 1) not in falls and self.at(x, y + 1) == '~':
                l, rr = (x - 1, y) not in falls, (x + 1, y) not in falls
                S(x, y + 1, FOAM[0] if l else FOAM[2] if rr else FOAM[1], (0, 1))
        # A corridor that runs into a shelf from the north: the shelf's back rim (0x209) is a one-way wall in the game
        # (MB_IMPASSABLE_NORTH), so where the floor above it is open the shelf's own floor is drawn instead (G19 install, 25 Dec).
        for y in range(1, self.h):
            for x in range(self.w):
                if (self.ids[y][x] & 1023) == 0x209 and self.col[y][x][0] == 0 and self.col[y - 1][x][0] == 0 \
                        and self.at(x, y - 1) not in '~F':
                    self.ids[y][x] = (self.ids[y][x] & ~1023) | 0x211

    def water(self):
        """Victory Road B2F's pieces: the water carries its own rim; a floor square with water to its north gets the lip"""
        wet = lambda x, y: self.at(x, y) == '~' or (x, y) in set(self.marks.get('F', [])) or not (0 <= x < self.w and 0 <= y < self.h) and False
        for y in range(self.h):
            for x in range(self.w):
                if self.at(x, y) == '~':
                    N, W, E = not wet(x, y - 1), not wet(x - 1, y), not wet(x + 1, y)
                    m = 0x180 if N and W else 0x181 if N and E else 0x189 if N else 0x190 if W else 0x192 if E else \
                        0x198 if not wet(x - 1, y - 1) else 0x19A if not wet(x + 1, y - 1) else 0x27B
                    self._set(x, y, m, (0, 1))
                elif self.at(x, y) in '.,' or self.at(x, y).isalpha() and self.at(x, y) not in 'FDUHX':
                    if wet(x, y - 1) and self.col[y][x][0] == 0 and self.at(x, y - 1) == '~':
                        m = 0x357
                        self.ids[y][x] = m
                elif self.at(x, y) == '#' and self.at(x, y - 1) == '~' and (self.ids[y][x] & 1023) in (0x208, 0x209, 0x20A):
                    self.ids[y][x] = {0x208: 0x354, 0x209: 0x355, 0x20A: 0x356}[self.ids[y][x] & 1023]

    def _set(self, x, y, m, c=None):
        self.ids[y][x] = m
        if c is not None:
            self.col[y][x] = c

    # ---------------------------------------------------------------- the game's rules, roughly, for checking
    def walk_ok(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h and self.col[y][x][0] == 0 and self.at(x, y) not in '~F'

    def reach(self, start, surf=False, waterfall=False, strength=True, blocked=()):
        """cells a player can get to from start. Boulders block unless strength (then they are treated as moveable, so passable)"""
        boulders = set(self.marks.get('b', []))
        solid = set(self.marks.get('o', [])) | set(self.marks.get('t', [])) | set(self.marks.get('n', [])) | set(self.marks.get('k', [])) \
            | set(self.marks.get('g', [])) | set(blocked)
        falls = set(self.marks.get('F', []))
        seen, q = {start}, deque([start])
        while q:
            x, y = q.popleft()
            here = self.at(x, y)
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                a, b = x + dx, y + dy
                if not (0 <= a < self.w and 0 <= b < self.h) or (a, b) in seen or (a, b) in solid:
                    continue
                c = self.at(a, b)
                if (a, b) in boulders and not strength:
                    continue
                # ledges: you may only cross them in their direction
                if c == 'v' and dy != 1 or c == '<' and dx != -1 or c == '>' and dx != 1:
                    continue
                if here == 'v' and dy == -1 or here == '<' and dx == 1 or here == '>' and dx == -1:
                    continue
                if (a, b) in falls:
                    if not (surf and waterfall and dy == -1):
                        # going down a fall is allowed for a surfer
                        if not (surf and dy == 1):
                            continue
                    seen.add((a, b)); q.append((a, b)); continue
                if here in 'F' or (x, y) in falls:
                    pass
                if c == '~' or (a, b) in set(cavern_foam(self)):
                    if surf:
                        seen.add((a, b)); q.append((a, b))
                    continue
                if self.walk_ok(a, b) or c in 'UHXv<>' or (a, b) in boulders:
                    seen.add((a, b)); q.append((a, b))
        return seen

    def walk_cells(self):
        return {(x, y) for y in range(self.h) for x in range(self.w) if self.walk_ok(x, y)}

    # ---------------------------------------------------------------- pictures
    def picture(self, tiles=None, extra=()):
        tiles = tiles or Tiles('cave')
        im = cavern.picture(tiles, self.ids).convert('RGBA')
        for k in 'obkP':
            for x, y in self.marks.get(k, []):
                paste_sprite(im, SPR[k](), x, y)
        for k in 'tn':
            for x, y in self.marks.get(k, []):
                rel = self.people.get((x, y), 'people/hiker' if k == 't' else 'people/camper')
                paste_sprite(im, sprite(rel, 0), x, y)
        for x, y in self.marks.get('g', []):
            pass
        g = self.marks.get('g', [])
        for (x, y), sp in zip(g, ('roggenrola', 'boldore', 'gigalith')):
            paste_sprite(im, mon(sp), x, y)
        for spr, x, y in extra:
            paste_sprite(im, spr, x, y)
        return im

    def unique_ids(self):
        return sorted({m & 1023 for r in self.ids for m in r})


def cavern_foam(c):
    return [(x, y + 1) for x, y in c.marks.get('F', []) if (x, y + 1) not in set(c.marks.get('F', [])) and c.at(x, y + 1) == '~']


def scaled(im, s=SCALE):
    return im.resize((im.width * s, im.height * s), Image.NEAREST)


def tag(d, x, y, label, colour, s=SCALE, f=None):
    """a small round label on cell x, y of a picture scaled by s"""
    f = f or font(13 * s // 3 + 4, True)
    cx, cy = x * 16 * s + 8 * s, y * 16 * s + 2 * s
    r = 9 * s // 3 + 4
    d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=colour, outline=(20, 20, 20), width=2)
    d.text((cx, cy), label, font=f, fill=(20, 20, 20), anchor='mm')


def outline_cells(d, cells, colour, s=SCALE, width=3):
    """draw the outer edge of a set of cells"""
    cells = set(cells)
    for x, y in cells:
        X, Y, Z = x * 16 * s, y * 16 * s, 16 * s
        if (x, y - 1) not in cells: d.line((X, Y, X + Z, Y), fill=colour, width=width)
        if (x, y + 1) not in cells: d.line((X, Y + Z, X + Z, Y + Z), fill=colour, width=width)
        if (x - 1, y) not in cells: d.line((X, Y, X, Y + Z), fill=colour, width=width)
        if (x + 1, y) not in cells: d.line((X + Z, Y, X + Z, Y + Z), fill=colour, width=width)


def panel(title, sub, body_im, legend, width=None, note=None):
    """a sheet: title, subtitle, the picture, then a legend of (colour, text) and a note paragraph"""
    f1, f2, f3 = font(34, True), font(20), font(19)
    d0 = ImageDraw.Draw(Image.new('RGB', (10, 10)))
    W = max(body_im.width + 60, width or 0, 1100, int(d0.textlength(sub, font=f2)) + 70, int(d0.textlength(title, font=f1)) + 70)
    leg_lines = []
    for col, text in legend:
        leg_lines.append((col, wrap(d0, text, f3, W - 120)))
    note_lines = wrap(d0, note, f3, W - 60) if note else []
    hgt = 110 + body_im.height + 30 + sum(len(l) * 25 + 8 for _, l in leg_lines) + (len(note_lines) * 25 + 20 if note else 0) + 30
    im = Image.new('RGB', (W, hgt), (28, 30, 36))
    d = ImageDraw.Draw(im)
    d.text((30, 22), title, font=f1, fill=(255, 255, 255))
    d.text((30, 68), sub, font=f2, fill=(190, 196, 210))
    im.paste(body_im, (30, 110))
    y = 110 + body_im.height + 24
    for col, lines in leg_lines:
        if col:
            d.ellipse((34, y + 3, 52, y + 21), fill=col, outline=(0, 0, 0))
        for ln in lines:
            d.text((64, y), ln, font=f3, fill=(225, 228, 235))
            y += 25
        y += 8
    if note:
        y += 10
        for ln in note_lines:
            d.text((30, y), ln, font=f3, fill=(200, 205, 215))
            y += 25
    return im


def side_by_side(left, right, gap=40, labels=('Today', 'Proposal')):
    f = font(26, True)
    W = left.width + right.width + gap
    H = max(left.height, right.height) + 44
    im = Image.new('RGB', (W, H), (28, 30, 36))
    d = ImageDraw.Draw(im)
    d.text((0, 4), labels[0], font=f, fill=(200, 200, 200))
    d.text((left.width + gap, 4), labels[1], font=f, fill=(255, 214, 64))
    im.paste(left, (0, 44))
    im.paste(right, (left.width + gap, 44))
    return im
