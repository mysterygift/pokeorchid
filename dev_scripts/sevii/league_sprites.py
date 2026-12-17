"""The Sevii League's own sprites: a battle picture (64x64) and an overworld sheet (9 frames of 16x32) each, the way Tosa's Leaders were made
(dev_scripts/gym_leaders): a body from the game, recoloured, with the differences drawn on top.

usage: .venv/bin/python -B dev_scripts/sevii/league_sprites.py [install]      writes leaders_out/, and with "install" graphics/ as well
"""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); sys.dont_write_bytecode = True
sys.path[:0] = [os.path.join(HERE, '..', p) for p in ('gym_leaders', 'corral_gym')]
from marina import F, O, load, remap, stamp, rgba                      # noqa: E402
import leaders as TOSA                                                 # noqa: E402
OUT = os.path.join(HERE, 'leaders_out'); G = os.path.join(HERE, '..', '..', 'graphics')
SKIN, WX = TOSA.SKIN, TOSA.WX
FLESH = TOSA.FLESH
PAL = {
    'celio': {**SKIN, **WX, 'Y': 'e6c573', 'Z': 'bd944a', 'z': '73572c', 'g': 'd5dee6', 'G': 'a4b4c5', 'H': '73839c', 'N': '41504a', 'y': 'c5d56a', 'P': 'de5a4a'},
    'lostelle': {**SKIN, **WX, 'h': 'b47b4a', 'H': '8b5a39', 'k': '5a3929', 'l': 'dec5f6', 'L': 'b494de', 'M': '8b6ab4', 'm': '5a4183', 'p': 'f68bb4', 'P': 'c55a83'},
    'janine': {**SKIN, **WX, 'h': '9c73cd', 'H': '6a4a9c', 'k': '3d2a62', 's': '6a6a94', 'S': '4a4a73', 'D': '2c2c4a', 'r': 'ff83a4', 'R': 'd54a73', 'q': '9c2c52'},
    'morty': {'a': 'ffdecd', 'b': 'deb494', 'c': 'b4836a', 'd': '7b4f39', 'x': '10101c', 'h': 'ffe694', 'H': 'deac4a', 's': '5a5a83', 'S': '39395a', 'p': 'b483e6', 'P': '8352b4', 'q': '4f2f73', 'w': 'f6f6ff', 'g': 'bdbdd5', 'm': '737394'},
    'crag': {'a': 'f6cd9c', 'b': 'd59c73', 'c': 'a46a4a', 'd': '523929', 'x': '000000', 'h': 'e6ded5', 'H': 'aca49c', 'n': '39312f', 'A': 'bd8b5a', 'B': '8b5f3d', 's': '94acbd', 'S': '627b94', 'm': '7b7b83', 'M': '4a4a5a', 'r': 'c55a3d'},
}


# ---------------------------------------------------------------- Celio: FireRed's Scientist, with his walking sprite's fair hair and no flask
def celio():
    c = load(F + 'scientist_frlg.png')
    stamp(c, 46, 7, ['_' * 18] * 11)                                   # the bubbles
    stamp(c, 47, 17, ['_' * 12] * 18)                                  # the flask
    stamp(c, 45, 22, ['_' * 3] * 2)

    def f(x, y, v):
        if v in FLESH and not (y >= 60): return FLESH[v]
        if y <= 18 and v in '67ad' and x >= 22: return {'6': 'Y', '7': 'Z', 'a': 'z', 'd': 'w'}[v]
        if v == '5': return 'P'
        if v in '89': return {'8': 'y', '9': 'Z'}[v]
        if y >= 35 and x >= 26 and v in '67a': return {'6': 'G', '7': 'H', 'a': 'N'}[v]
        return {'1': 'H', '2': 'H', '3': 'H', '4': 'x', '6': 'G', '7': 'H', 'a': 'N', 'b': 'H', 'c': 'G', 'd': 'g', 'e': 'w', 'f': 'x'}[v]
    remap(c, f)
    stamp(c, 45, 20, ['...dd...', '..dbad..', '.dbaaad.', '.dabaabd', 'dbabacd.', 'dbbbbcd.', 'ccbbcd..', 'cccdd...'])     # an open hand
    return c


# ---------------------------------------------------------------- Lostelle: FireRed's Lass, grown into a long violet dress
def lostelle():
    c = load(F + 'lass_frlg.png')

    def f(x, y, v):
        if v in FLESH: return FLESH[v]
        if y <= 33 and v in '9ab': return {'b': 'h', 'a': 'H', '9': 'k'}[v]
        if v in '678': return {'8': 'p', '7': 'P', '6': 'q'}[v] if y <= 18 and x >= 24 else {'8': 'L', '7': 'M', '6': 'm'}[v]
        if v == '5': return 'R'
        if y >= 55 and v in '9ab': return {'b': 'M', 'a': 'm', '9': 'm'}[v]
        if y >= 50: return {'c': 'L', 'd': 'l', 'e': 'w', 'f': 'x'}.get(v, 'm')
        return {'c': 'L', 'd': 'l', 'e': 'w', 'f': 'x'}[v]
    remap(c, f)
    for y in range(len(c)):
        for x in range(64):
            if c[y][x] == 'R': c[y][x] = 'P'                          # her mouth, and the top of the Poké Ball
            if c[y][x] == 'q': c[y][x] = 'm'
    stamp(c, 22, 33, [                                                 # the dress, down to the shins
        '......mLLLLLLLMm...',
        '.....mLLLLLLLLMm...',
        '....mLLLlLLLLLMMm..',
        '....mLLLlLLLLLMMm..',
        '...mLLLLlLLLLLLMm..',
        '...mLLLllLLlLLLMMm.',
        '..mLLLLlLLLlLLLMMm.',
        '..mLLLLlLLLlLLLLMm.',
        '.mLLLLllLLLlLLLLMMm',
        '.mLLLLlLLLLllLLLMMm',
        'mMLLLLlLLLLLlLLLLMm',
        'mMMLLLLLLMLLlLLLMMm',
        '.mMMMLLLMMMLLLLMMm.',
        '..mmMMMMMmMMMMMMm..',
        '....mmmmm.mmmmmm...'])
    return c


# ---------------------------------------------------------------- Janine: her father's stance and scarf, in her own colours
def janine():
    c = load(F + 'leader_koga_frlg.png')

    def f(x, y, v):
        if v in FLESH: return FLESH[v]
        if y <= 24 and v in '89' and x <= 37: return {'8': 'h', '9': 'H'}[v]
        if v in 'bcd': return {'b': 'r', 'c': 'R', 'd': 'q'}[v]
        return {'5': 'w', '6': 's', '7': 'S', '8': 's', '9': 'S', 'a': 'D', 'e': 'w', 'f': 'x'}[v]
    remap(c, f)
    stamp(c, 21, 7, [                                                  # a high, spiky tail of hair, and a fringe
        '.......kk...k.......',
        '...kk..kHk.kHk......',
        '...kHk.khHkhHk.k....',
        '....khHkhHhhHkkHk...',
        '..kk.khHhhhhHkHHk...',
        '..kHkkhhhhhhHHHk....',
        '...kHhhhhhhhHHHk....',
        '..kHhhhhhhhhhHHHk...',
        '..khhhHhhhhhhHHHHk..',
        '.kHhhHhhhHhhhhHHHk..',
        '.khhHhhhHhhhhhHHHk..',
        '.khHahhHahhHhhHHHk..'])
    stamp(c, 23, 19, ['kHaahHaaahkHHk', 'kaaaaHaaaakHHk', 'kaddaaadda bHk'.replace(' ', 'a'), 'caxwaaawxaabkk', 'caaaaaaaaabbk.', 'cbaaaaaaaabc..', '.caaRRaaabcc..', '..cbbaabbc....'])
    return c


# ---------------------------------------------------------------- Crag: the Hiker's broad build, without hat or pack. A leather apron, rolled sleeves, grey hair tied back, and a sledgehammer to lean on
def crag():
    c = load(F + 'hiker.png')
    stamp(c, 22, 0, ['_' * 26] * 9)                                    # the hat and its feather
    for y in range(14, 22):
        for x in range(10, 27 - max(0, y - 19)):
            if c[y][x] in '478bd' and x < 25 + (y > 16): c[y][x] = '.'  # the pack
    for y in range(22, 64):
        edge = next((x for x in range(10, 30) if c[y][x] in '9a123' and not (y > 37)), 19)
        for x in range(8, edge): c[y][x] = '.'
        if y < 38: c[y][edge - 1] = '4'

    def f(x, y, v):
        if v in 'cd' and 19 <= y <= 28 and x <= 42: return {'c': 'r', 'd': 'c'}[v]       # the kerchief
        if v in '123': return FLESH[v]
        if v == 'd': return 'c'
        if v in '9a': return {'9': 's', 'a': 'S'}[v]
        if v in '56' and y <= 43: return ({'5': 's', '6': 'S'} if x >= 42 else {'5': 'A', '6': 'B'})[v]
        if v in '56': return 'B' if y >= 54 else {'5': 'A', '6': 'B'}[v]
        if v in '78b' and y >= 43: return {'7': 'm', '8': 'm', 'b': 'M'}[v] if y < 54 else {'7': 'A', '8': 'B', 'b': 'n'}[v]
        if v in '78b': return {'7': 'A', '8': 'B', 'b': 'B'}[v]
        return {'4': 'n', 'e': 'h', 'f': 'x'}[v]
    remap(c, f)
    stamp(c, 23, 1, [
        '.......nnnnnnn.......',
        '....nnnhhhhhhhnn.....',
        '...nhhhhhHhhhhhHnn...',
        '..nhhhhhHhhhhhhhHHn..',
        '..nhhhhHhhhhhHhhhHHn.',
        '..nhhhHhhhhhHhhhhHHn.',
        '..nrrrrrrrrrrrrrrrHHn',
        '..ncccccrrrrrrrrrcHHn',
        '..nbaaaaacccbbccnHHHn',
        '..nHHHaaaHHHHbbcnHHHn',
        '..nccHaaaHcccbbbcHHHn'])
    stamp(c, 25, 12, ['cdnnaaaannnbbbcaHHHnn', 'nbcaaaabaabbbccbHHnhhn', 'cbaaaaabbbbcbbbbnnHHhn', 'ncaaabccbcccbbcbn.nHHn', '.nabahhhhhbccbcn...nn.'])
    stamp(c, 25, 43, ['nAAAAAAAAAAAAn', 'nAAAAAAAAABABn', 'nAAAAAAAAAABBn', 'nAAAAAAAAABABn', 'nABAAAAAAAABBn', 'nABAAAAAAABABn', 'nAABAAAAAABBBn', '.nAAAAAAAABBn.', '..nnnnnnnnnn..'])        # the apron, down to the knee
    stamp(c, 44, 9, ['___'] * 3)
    for y in range(38, 55): stamp(c, 15, y, ['nAABn' if y % 4 else 'nABBn'])   # the sledgehammer
    stamp(c, 10, 53, ['.nnnnnnnnnnnnn.', 'nHhhhhhhhhhhHmn', 'nHHHnAABnHHHHmn', 'nHHHHnnnHHHHHmn', 'nmmmmmmmmmmmMMn', 'nmmmmmmmmmmmMMn', 'nmmmmmmmmmmMMMn', 'nmmmmmmmmmmMMMn', 'nMMMMMMMMMMMMMn', '.xxxxxxxxxxxxx.'])
    return c


def lostelle_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH: return FLESH[v]
        if y <= 23 and v in '567': return {'5': 'h', '6': 'H', '7': 'k'}[v]
        if y <= 23 and v == 'f' and not (face != 'up' and 18 <= y <= 20 and x in (5, 6, 9, 10)): return 'k'
        if v == 'd' and y <= 22: return 'k'
        if v in '89a': return {'8': 'p', '9': 'P', 'a': 'm'}[v]
        return {'5': 'L', '6': 'M', '7': 'm', 'b': 'l', 'c': 'L', 'd': 'M', 'e': 'l', 'f': 'x'}[v]
    remap(f, m)
    if face == 'down': stamp(f, 3, 12 + dy, ['pp', 'Pp'])
    elif face == 'up': stamp(f, 11, 12 + dy, ['pp', 'pP'])


def janine_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH: return FLESH[v]
        if y <= 23 and v in '567': return {'5': 'h', '6': 'H', '7': 'k'}[v]
        if y <= 23 and v in '89a': return {'8': 'r', '9': 'R', 'a': 'q'}[v]
        return {'5': 's', '6': 'S', '7': 'D', '8': 's', '9': 'S', 'a': 'D', 'b': 'R', 'c': 'S', 'd': 'D', 'e': 'r', 'f': 'x'}[v]
    remap(f, m)


def crag_ow(f, face, dy):
    """the Hiker's walk: grey hair and a headband for his hat and beard, and an apron"""
    stamp(f, 0, 10 + dy, ['_' * 16] * 7)

    def m(x, y, v):
        y -= dy
        if v in FLESH: return FLESH[v]
        if y <= 21 and face != 'up' and v in 'bcd' and 5 <= x <= 10: return 'b' if y < 21 else 'c'                                        # no beard
        if y <= 23: return {'7': 'a' if face != 'up' else 'h', '8': 's', '9': 'S', 'a': 'n', 'b': 'H', 'c': 'H', 'd': 'n', 'e': 'h', 'f': 'x'}[v]
        return {'8': 's', '9': 'S', 'a': 'n', 'b': 'm', 'c': 'm', 'd': 'M', 'f': 'x'}[v]
    remap(f, m)
    if face == 'down':
        stamp(f, 1, 9 + dy, ['..............', '...nnnnnnnn...', '..nHhhhhhhHn..', '.nHhhHhhHhhHn.', '.nhhHhhhhHhHn.', 'nHhhhhhhhhhHHn', 'nrrrrrrrrrrccn', 'nHcccccccccHHn', '.HaaaaaaaabbH.', '..HHHaaHHHbc..'])
        stamp(f, 5, 19 + dy, ['axbbxb'[0:6], 'bbbbbc', 'cbnnbc'])
        stamp(f, 5, 19 + dy, ['x.bb.x'])
        stamp(f, 4, 22 + dy, ['BrrrrrrB', 'nArrrrBn', '.AAAAAB.', '.AAAAAB.', '.AAAABB.', '.nAAABn.'])
    elif face == 'up':
        stamp(f, 1, 9 + dy, ['..............', '...nnnnnnnn...', '..nHhhhhhhHn..', '.nHhhHhhHhhHn.', '.nhhHhhhhHhHn.', 'nHhhHhhhhHhHHn', 'nrrrrrrrrrrccn', 'nHHhhHHhHHhHHn', 'nhhhhHhhhhhHHn', 'nhhhHhhhhHhHHn', 'nhhhHhhhhHhHHn', '.nHhHHHHHhHHn.', '..nnHhhhHnnn..', '...nHhhHHn....', '....nHHHn.....'])
        stamp(f, 4, 23 + dy, ['B.nHn..B', '.B.n..B.', '..BBBB..'])
    else:
        stamp(f, 1, 9 + dy, ['..............', '...nnnnnnnn...', '..nhhhhhhhHn..', '.nhhhHhhHhhHn.', '.nhhHhhhHhhHHn', 'nhhHhhhHhhHHHn', 'nrrrrrrrrrrccn', '.ccccccHHhHHHn', '.baaaabHhhhHHn', '.aaaabHHhhhHHn', '.HHaabbcHhhHHnnn', '.axaabcbcHHHnHHn', '.bbbbbbcbHHnnHn.', '..cbbbbcnnn..n..'])
        stamp(f, 5, 22 + dy, ['rrr'])
        for y in range(23 + dy, 27 + dy): stamp(f, 4, y, ['A'])


# ---------------------------------------------------------------- Morty: Steven's easy stance, in a dark sweater and pale trousers, with fair hair, the headband and the long scarf
def morty():
    c = load(F + 'steven.png')

    def f(x, y, v):
        if y <= 15 and v not in '1234ef': return {'9': 'h', 'a': 'h', 'b': 'H', '7': 'd' if y > 1 else 'H', '8': 'd'}.get(v, 'x')
        if y <= 15 and v == 'f' and not (11 <= y <= 12): return 'd'
        if v in '1234': return FLESH[v]
        if y >= 59: return {'6': 'S', '7': 's', '8': 'S'}.get(v, 'x')
        if y >= 38 and x <= 41 or y >= 44: return {'7': 'w', '8': 'g', 'f': 'm', '5': 'w', '6': 'g'}.get(v, 'g')
        if y >= 38 and v == 'f': return 'x'
        if x <= 18 and y >= 33 and v in 'bef2': return 'c'
        return {'7': 's', '8': 'S', '5': 's', '6': 'S', 'f': 'x', 'c': 's', 'd': 'S', '9': 's', 'a': 'S', 'b': 'S', 'e': 's'}[v]
    remap(c, f)
    for x, y in ((28, 7), (29, 7), (30, 7), (31, 7), (32, 7), (33, 7), (34, 7), (35, 7), (36, 7)): c[y][x] = 'p' if x < 33 else 'P'    # the headband, under the fringe
    for x in range(27, 38): c[8][x] = 'P' if x < 34 else 'q'
    for x, y in ((29, 8), (30, 9), (33, 8), (34, 9), (37, 8), (27, 9), (38, 8)): c[y][x] = 'H'
    for x, y in ((29, 7), (33, 7), (37, 7)): c[y][x] = 'h'
    stamp(c, 25, 15, [                                                 # the scarf: round the neck, with an end that hangs to the belt
        '......qPPPPPq...',
        '....qqpppppPPq..',
        '...qpppppppPPPq.',
        '..qppppPPPppPPq.',
        '..qPPPqqqqPPPPq.',
        '...qqpppPqPPqq..',
        '....qppPPqqq....',
        '....qppPPq......',
        '....qpPpPq......',
        '....qppPPq......',
        '....qppPPq......',
        '....qpPpPq......',
        '....qppPPq......',
        '....qppPPq......',
        '....qpPpPq......',
        '....qppPPq......',
        '....qppPPq......',
        '....qwwwgq......',
        '....qpwgPq......',
        '....qwwwgq......',
        '.....qqqq.......'])
    return c


def morty_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v == 'd' and 18 <= y <= 19 and face != 'up' and (5 <= x <= 10 if face == 'down' else x <= 5): return 'x'
        if y <= 21 and v in 'bcd': return {'b': 'h', 'c': 'h' if (x * 2 + y) % 7 not in (0, 1) else 'H', 'd': 'd'}[v]
        if v == 'b' and y <= 21: return 'h'
        if y <= 21 and v == '1' and y == 16 or y <= 19 and v == '1' and face == 'up': return 'P'
        if v in FLESH: return FLESH[v]
        if 22 <= y <= 24 and v in '9a8e' or y == 22 and v == 'e': return {'9': 'P', 'a': 'q', '8': 'p', 'e': 'p'}[v]
        if y >= 27 and v in 'df9c': return {'d': 'g', 'c': 'w', '9': 'g', 'f': 'g' if 5 <= x <= 10 and y <= 28 else 'm' if y <= 29 else 'x'}[v]
        return {'f': 'x', 'd': 'S', 'c': 's', '9': 'S', 'e': 'p', '8': 'p', 'a': 'q', '5': 's', '6': 'S', '7': 'x', 'b': 's'}[v]
    remap(f, m)
    if face == 'down':
        stamp(f, 3, 15 + dy, ['...P.PPP..', 'PPPpHpPpPP'][1:]); stamp(f, 5, 21 + dy, ['qppPPq', 'qpPPPq', '.qpPq.', '..pPq.', '..pPq.', '..wgq.'])
    elif face == 'up': stamp(f, 2, 16 + dy, ['PPpppppPPPPq']); stamp(f, 5, 21 + dy, ['qppPPq', 'qPPPPq'])
    else: stamp(f, 2, 16 + dy, ['.PPppPPPPPPq'][0:1]); stamp(f, 4, 21 + dy, ['.qpPPPq', '.qPPPq.', '..pPq..', '..pPq..', '..wgq..'])


SHEETS = (('celio', celio, None), ('lostelle', lostelle, lambda: TOSA.ow_sheet('lass', lostelle_ow)), ('janine', janine, lambda: TOSA.ow_sheet('crush_girl', janine_ow)), ('crag', crag, lambda: TOSA.ow_sheet('hiker', crag_ow)),
          ('morty', morty, lambda: TOSA.ow_sheet('steven', morty_ow)))


def save(c, pal, name):
    used = [v for v in pal if any(v in r for r in c)]; bad = {v for r in c for v in r} - set(pal) - {'.'}
    assert len(used) <= 15 and not bad, (name, len(used), bad)
    im = Image.new('P', (len(c[0]), len(c))); p = [0x73, 0xC5, 0xA4] + [int(pal[v][i:i + 2], 16) for v in used for i in (0, 2, 4)]
    im.putpalette(p + [0] * (768 - len(p))); im.putdata([0 if v == '.' else used.index(v) + 1 for r in c for v in r])
    os.makedirs(OUT, exist_ok=True); im.save(os.path.join(OUT, name + '.png'), bits=4); return im


def install(n):
    Image.open(os.path.join(OUT, n + '_front.png')).save(os.path.join(G, 'trainers/front_pics', n + '.png'), bits=4)
    f = os.path.join(OUT, n + '_ow.png')
    if not os.path.exists(f): return
    ow = Image.open(f); ow.save(os.path.join(G, 'object_events/pics/people', n + '.png'), bits=4); p = (ow.getpalette() + [0] * 48)[:48]
    with open(os.path.join(G, 'object_events/palettes', n + '.pal'), 'w', newline='') as h: h.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(p[i:i + 3]) for i in range(0, 48, 3)))


if __name__ == '__main__':
    z, W = 5, Image.new('RGB', (560, 330 * len(SHEETS)), (150, 190, 180))
    for i, (n, fr, ow) in enumerate(SHEETS):
        a = rgba(save(fr(), PAL[n], n + '_front')).resize((320, 320), 0); W.paste(a, (0, i * 330), a)
        if ow:
            s = rgba(save(ow(), PAL[n], n + '_ow'))
            for k in range(9):
                q = s.crop((k * 16, 0, k * 16 + 16, 32)).resize((64, 128), 0); W.paste(q, (340 + k % 3 * 72, i * 330 + k // 3 * 108 - 20), q)
        if 'install' in sys.argv: install(n)
    W.save(os.path.join(OUT, 'sheet.png'))
