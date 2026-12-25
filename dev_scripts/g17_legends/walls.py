"""G17: pick Ruin Valley's own mountain-wall pieces for any shape, by learning them from the Sevii maps that already use them.

Every map on gTileset_General + gTileset_SeviiIslands is read: for each rock square next to open ground, its 8 neighbours' open/closed
pattern is noted with the metatile that sits there. `pick(open_cells, w, h)` then gives each rock square of a new shape the piece the
islands use most for that pattern (rock top 0x071 where no ground touches it). Read only.
"""
import json, os, struct
from collections import Counter, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
N8 = [(-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1)]
ROCK = 0x071
_TABLE = None


def _layouts():
    for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts']:
        if l.get('primary_tileset') == 'gTileset_General' and l.get('secondary_tileset') == 'gTileset_SeviiIslands':
            yield l


def _mask(isopen, x, y):
    return tuple(bool(isopen(x + dx, y + dy)) for dx, dy in N8)


def table():
    global _TABLE
    if _TABLE: return _TABLE
    t = defaultdict(Counter)
    walls = set(range(0x072, 0x080)) | {0x089, 0x08A, 0x090, 0x0A9, 0x091, 0x08D, 0x08E}
    for l in _layouts():
        w, h = l['width'], l['height']
        d = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
        v = struct.unpack('<%dH' % (w * h), d)
        # open = passable and not part of the mountain frame
        isopen = lambda x, y: 0 <= x < w and 0 <= y < h and (v[y * w + x] >> 10) & 3 == 0 and (v[y * w + x] & 0x3FF) not in walls | {ROCK}
        for y in range(h):
            for x in range(w):
                m = v[y * w + x] & 0x3FF
                if m in walls:
                    t[_mask(isopen, x, y)][m] += 1
    _TABLE = t
    return t


def pick(open_cells, w, h, face=None):
    """{(x, y): id} for every rock square of a w x h map whose open squares are open_cells"""
    t = table()
    isopen = lambda x, y: (x, y) in open_cells
    out, missing = {}, []
    for y in range(h):
        for x in range(w):
            if (x, y) in open_cells: continue
            m = _mask(isopen, x, y)
            if not any(m):
                out[x, y] = ROCK
            elif m in t:
                out[x, y] = t[m].most_common(1)[0][0]
            else:
                missing.append((x, y, m))
                out[x, y] = 0x075
    return out, missing
