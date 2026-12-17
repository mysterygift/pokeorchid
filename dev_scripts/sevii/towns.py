"""Puts a town's Gym on its map: islands.site() says which squares change, and every other square keeps its block.

usage: .venv/bin/python -B dev_scripts/sevii/towns.py OneIsland [shot.png]
"""
import collections, json, struct, sys
import kit as K
from islands import site, T
from sv import draw

BLOCKS = collections.defaultdict(collections.Counter)


def blocks():
    """how each of General's metatiles is usually laid: what stops you and how high it is"""
    for l in json.loads(K.rd('data/layouts/layouts.json'))['layouts']:
        if l.get('primary_tileset') == 'gTileset_General':
            b = open(K.P(l['blockdata_filepath']), 'rb').read()
            for v in struct.unpack('<%dH' % (len(b) // 2), b):
                if v & 1023 < 512: BLOCKS[v & 1023][v & 0xFC00] += 1


def put(m, g):
    """writes the map's grid of metatiles, touching only what changed"""
    if not BLOCKS: blocks()
    l = next(x for x in json.loads(K.rd('data/layouts/layouts.json'))['layouts'] if x.get('name') == m + '_Layout'); f = K.P(l['blockdata_filepath']); b = open(f, 'rb').read(); old = list(struct.unpack('<%dH' % (len(b) // 2), b)); n = 0
    for i, v in enumerate(old):
        t = g[i // l['width']][i % l['width']] & 1023
        if t != v & 1023: old[i] = t | BLOCKS[t].most_common(1)[0][0]; n += 1
    open(f, 'wb').write(struct.pack('<%dH' % len(old), *old)); return n


if __name__ == '__main__':
    m = sys.argv[1]; g, at = site(m); print(m, 'squares changed:', put(m, g), 'Gym door at', (at[0] + 3, at[1] + 4), [hex(BLOCKS[t].most_common(1)[0][0]) for t in (0x1CD, 0x1B3, 0x1AB, 1, 3)])
    if len(sys.argv) > 2: draw(g, T).convert('RGB').save(sys.argv[2])
