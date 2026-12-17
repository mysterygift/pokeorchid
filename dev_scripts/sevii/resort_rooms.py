"""Resort Gorgeous's lobby and its cellars, Five Island (S4). Both are laid out from tiles that are already in the game: the lobby from the Villa de Pula's
and the cellars from the stores under Juran City's casino, which were Tycoon Lee's too. His suite is his old office, and the free room is the Villa's bedroom:
those two maps use the very same layouts.

usage: .venv/bin/python -B dev_scripts/sevii/resort_rooms.py
"""
import json, struct
import kit as K


def cells(n):
    l = next(l for l in json.loads(K.rd('data/layouts/layouts.json'))['layouts'] if l.get('id') == n); w = l['width']
    m = struct.unpack('<%dH' % (w * l['height']), open(K.P(l['blockdata_filepath']), 'rb').read()); return [list(m[i:i + w]) for i in range(0, len(m), w)], struct.unpack('<4H', open(K.P(l['border_filepath']), 'rb').read())


SOLID = 0x0C00
def put(g, x, y, rows, solid=()):                                      # noqa: E302
    """metatiles from a corner. solid: which rows nobody walks on; the others keep the floor's height"""
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v: g[y + j][x + i] = v | (SOLID if j in solid else 0x3000)


def lobby():
    g, b = cells('LAYOUT_BATTLE_RESORT_VILLA_HALL')
    for y in range(3, 9): put(g, 5, y, [[0x366, 0x367, 0x367, 0x367, 0x36B] if y == 3 else [0x369, 0x360, 0x360, 0x360, 0x363] if y == 8 else [0x368, 0x35F, 0x35F, 0x35F, 0x362]])
    put(g, 0, 4, [[0x2BD, 0x2BE, 0x2BF], [0x2CD, 0x2CE, 0x2CF]], (0, 1))                       # the desk
    put(g, 11, 5, [[0x245, 0x246, 0x247], [0x24D, 0x24E, 0x24F], [0x255, 0x256, 0x257]])       # a rug, with somewhere to sit
    put(g, 14, 2, [[0x2D8], ], (0,)); put(g, 0, 7, [[0x2D8]], (0,)); put(g, 14, 8, [[0x2D8]], (0,))
    K.layout('FiveIsland_ResortGorgeous_Lobby', [v for r in g for v in r], 15, 'gTileset_SecretBase', 'gTileset_VillaDePula', b); return g


FLOOR = 0x3220
def cellar():                                                          # noqa: E302
    _, b = cells('LAYOUT_JURAN_CASINO_STORES'); W, H = 15, 13
    pipe = {1, 2, 3, 4, 10, 11, 12, 13}; g = [[0x0600 if x in pipe else 0x0601 for x in range(W)], [0x0608 if x in pipe else 0x060D for x in range(W)], [0x3216] * W] + [[FLOOR] * W for _ in range(H - 3)]
    for y in range(2, H): g[y][0] = 0x322D if y > 2 else 0x3218
    for x, y, n, fronts in ((1, 3, 3, (0x628, 0x629, 0x628)), (11, 3, 3, (0x629, 0x628, 0x628)), (1, 7, 2, (0x628, 0x62E)), (11, 7, 3, (0x628, 0x628, 0x629)), (1, 10, 3, (0x629, 0x628, 0x628)), (12, 10, 2, (0x62E, 0x628))):
        for i in range(n): g[y][x + i] = 0x3225 if i == 0 else 0x3226 if i < n - 1 else 0x3227; g[y + 1][x + i] = fronts[i]
        if x + n < W: g[y + 1][x + n] = 0x321F
        for i in range(n):
            if y + 2 < H: g[y + 2][x + i] = 0x3224 if i == 0 else 0x3222
    for x in (7, 8): g[H - 1][x] = 0x3233
    for x, y in MACHINE: g[y][x] = FLOOR | SOLID
    K.layout('FiveIsland_ResortGorgeous_Cellar', [v for r in g for v in r], W, 'gTileset_Building', 'gTileset_JuranCasinoBack', b); return g


MACHINE = [(x, y) for x in (6, 7, 8) for y in (3, 4)]                  # what the big counter stands on, until it's gone

if __name__ == '__main__': lobby(); cellar()
