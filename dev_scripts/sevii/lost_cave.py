"""Lost Cave's fifteen rooms (S4), square for square from FireRed, in the grey cave gTileset_Cave already has (0x2E8 to 0x316).

The puzzle is FireRed's: the boulders in a room are an hour, and the hour is a direction. ROOMS says where each way out leads, and is what phase4.py
makes the warps from. Every wrong way goes back to the first room. usage: .venv/bin/python -B dev_scripts/sevii/lost_cave.py [shot.png]
"""
import struct, subprocess, sys
import kit as K
sys.path.insert(0, K.P('dev_scripts/voyages/sevii'))
import icefall_translate as IT                                        # noqa: E402
GIT = '8ee39561d7^'
NAMES = ['Entrance'] + ['Room%d' % i for i in range(1, 15)]
# the way out that isn't wrong, and the rooms with something in them
ROOMS = {1: {'E': 2}, 2: {'N': 3, 'S': 11}, 3: {'S': 4}, 4: {'S': 5, 'N': 12}, 5: {'E': 6}, 6: {'W': 7, 'E': 13}, 7: {'S': 8}, 8: {'E': 9, 'W': 14}, 9: {'N': 10}, 10: {}, 11: {}, 12: {}, 13: {}, 14: {}}
DOORS = {**{i: 'NESW' for i in range(1, 10)}, 10: 'S', 11: 'N', 12: 'S', 13: 'W', 14: 'E'}
HOUR = {'E': 3, 'S': 6, 'W': 9, 'N': 12}
S = 0x400; FLOOR = 0x2F5 | 0x3000


def old(n):
    b = subprocess.run(['git', 'show', f'{GIT}:data/layouts/FiveIsland_LostCave_{n}_Frlg/map.bin'], capture_output=True, cwd=K.ROOT, check=True).stdout
    m = struct.unpack('<%dH' % (len(b) // 2), b); return [m[y * 11:y * 11 + 11] for y in range(11)]


def room(n):
    g = old(n); i = int(n[4:]) if n[0] == 'R' else 0; ways = DOORS.get(i, 'S')
    c = [['.' if 2 <= x <= 8 and 2 <= y <= 8 else '#' for x in range(11)] for y in range(11)]
    for s, sq in (('E', ((9, 5), (10, 5))), ('W', ((1, 5), (0, 5)))):
        if s in ways:
            for x, y in sq: c[y][x] = '.'
    cells = [[(IT.wall_piece(c, x, y) - 0x90 | S) if c[y][x] == '#' else FLOOR for x in range(11)] for y in range(11)]; rocks = 0
    for y in range(2, 9):
        for x in range(2, 9):
            if g[y][x] & 0xC00: cells[y][x] = 0x2ED | S; rocks += 1
    if 'N' in ways: cells[0][5], cells[1][5] = 0x2FE | S, 0x306 | 0x3000
    if 'S' in ways: cells[8][5], cells[9][5] = 0x2F6 | 0x3000, 0x2E6 | S; cells[9][4], cells[9][6] = 0x2E5 | S, 0x2E7 | S
    if i == 1: cells[2][8] = 0x23D | 0x3000
    if i == 0: cells[5][5] = 0x205 | 0x3000
    return cells, rocks


if __name__ == '__main__':
    out = []
    for n in NAMES:
        c, rocks = room(n); i = NAMES.index(n)
        if 1 <= i <= 9: good = next(iter(ROOMS[i])); assert HOUR[good] == rocks, (n, good, rocks)
        K.layout('FiveIsland_LostCave_' + n, [v for r in c for v in r], 11, 'gTileset_General', 'gTileset_Cave', [0x2F1 | S] * 4); out.append(c)
    if len(sys.argv) > 1:
        from PIL import Image
        p = K.tsio.Pair('primary/general', 'secondary/cave'); im = Image.new('RGB', (5 * 186, 3 * 186))
        for k, c in enumerate(out):
            for y in range(11):
                for x in range(11): p.render_meta(im, c[y][x] & 1023, k % 5 * 186 + x * 16, k // 5 * 186 + y * 16)
        im.resize((im.width * 2, im.height * 2), 0).save(sys.argv[1])
