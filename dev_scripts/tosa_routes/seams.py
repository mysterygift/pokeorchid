"""Do two joined maps with different second tilesets draw each other's edge the same? The game draws what shows of the neighbour with the tileset of
the map you are on. Lists every square within 8 of a join that would change. usage: seams.py Route302 Route308 ...   Read only."""
import sys, json, os
from wild import *
NAME = {}
for d in os.listdir(f'{ROOT}/data/maps'):
    p = f'{ROOT}/data/maps/{d}/map.json'
    if os.path.exists(p): NAME[json.load(open(p))['id']] = d
def one(a, b, d, o):
    """b's squares seen from a"""
    _, la, _, _ = load(a); _, lb, g, _ = load(b)
    if la['secondary_tileset'] == lb['secondary_tileset']: return []
    w, h = lb['width'], lb['height']; s = {'up': (0, h - 7, w, h), 'down': (0, 0, w, 7), 'left': (w - 8, 0, w, h), 'right': (0, 0, 8, h)}[d]
    if d in ('up', 'down'): s = (max(0, -o - 8), s[1], min(w, la['width'] - o + 8), s[3])
    else: s = (s[0], max(0, -o - 7), s[2], min(h, la['height'] - o + 7))
    r = [q[s[0]:s[2]] for q in g[s[1]:s[3]]]; x, y = draw(r, lb['secondary_tileset']).convert('RGB'), draw(r, la['secondary_tileset']).convert('RGB'); bad = {}
    for j, q in enumerate(r):
        for i, v in enumerate(q):
            box = (i * 16, j * 16, i * 16 + 16, j * 16 + 16)
            if v >= 0x200 and x.crop(box).tobytes() != y.crop(box).tobytes(): bad.setdefault(hex(v), []).append((i + s[0], j + s[1]))
    return bad
for a in sys.argv[1:]:
    for c in json.load(open(f'{ROOT}/data/maps/{a}/map.json'))['connections'] or []:
        b = NAME[c['map']]; back = {'up': 'down', 'down': 'up', 'left': 'right', 'right': 'left'}[c['direction']]
        for p, q, d, o in ((a, b, c['direction'], c['offset']), (b, a, back, -c['offset'])):
            r = one(p, q, d, o); print('%-14s seen from %-14s' % (q, p), 'same' if not r else {k: (len(v), v[:3]) for k, v in r.items()})
