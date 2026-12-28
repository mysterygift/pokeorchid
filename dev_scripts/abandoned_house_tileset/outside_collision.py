"""Puts the collision back on the Abandoned House's outdoor map: 165b3fbf86 enlarged it with every cell walkable.

Each metatile gets the collision and elevation it has most often, in the last solid version of this map (dadff04bc2) first, then on the
other maps of the same tileset. The secondary tileset was redrawn since, so its solid pieces are listed here. Only cells that are walkable at elevation 3 are touched, so later edits in Porymap stay. --write installs.
"""
import collections
import json
import os
import struct
import subprocess
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
MAP = 'data/layouts/AbandonedHouse/map.bin'
W = 30
SOLID = set(range(0x22A, 0x25D)) - {0x25B} | {0x214, 0x215}                # the house but not its door, and blocks of rubble


def words(b):
    return list(struct.unpack('<%dH' % (len(b) // 2), b))


old, others = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
for v in words(subprocess.run(['git', 'show', 'dadff04bc2:' + MAP], capture_output=True, check=True).stdout):
    old[v & 0x3FF][v >> 10] += 1
for l in json.load(open('data/layouts/layouts.json'))['layouts']:
    if l.get('primary_tileset') == 'gTileset_General' and l['name'] != 'AbandonedHouse_Layout' and os.path.exists(l['blockdata_filepath']):
        for v in words(open(l['blockdata_filepath'], 'rb').read()):
            if v & 0x3FF < 0x200:
                others[v & 0x3FF][v >> 10] += 1

cur = words(open(MAP, 'rb').read())
new = list(cur)
for i, v in enumerate(cur):
    m = v & 0x3FF
    votes = (old[m] or others[m]) if m < 0x200 else collections.Counter([0xD if m in SOLID else 0xC])
    if v >> 10 == 0xC and votes:                                          # elevation 3, walkable
        new[i] = votes.most_common(1)[0][0] << 10 | m
unknown = sorted({v & 0x3FF for v in cur if v & 0x3FF < 0x200 and not (old[v & 0x3FF] or others[v & 0x3FF])})
print('never seen elsewhere:', ['%03x' % m for m in unknown])
print('split votes:', [('%03x' % m, dict(old[m] or others[m])) for m in sorted({v & 0x3FF for v in cur if v & 0x3FF < 0x200}) if (c := (old[m] or others[m])) and c.most_common(1)[0][1] < .8 * sum(c.values())])

start, seen, todo = (9, 11), {(9, 11)}, [(9, 11)]
H = len(new) // W
while todo:
    x, y = todo.pop()
    for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
        if 0 <= a < W and 0 <= b < H and (a, b) not in seen and not new[b * W + a] >> 10 & 3:
            seen.add((a, b))
            todo.append((a, b))
for y in range(H):
    print('%2d ' % y + ''.join('D' if (x, y) == (9, 10) else '#' if new[y * W + x] >> 10 & 3 else 'o' if (x, y) in seen else '?' for x in range(W)), ' '.join(sorted({'%x' % (new[y * W + x] >> 12) for x in range(W)})))
if '--write' in sys.argv:
    open(MAP, 'wb').write(struct.pack('<%dH' % len(new), *new))
