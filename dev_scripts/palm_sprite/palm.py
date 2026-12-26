"""Professor Palm's walking sprite, after his intro picture (graphics/birch_speech/birch.png): curly auburn hair, a short
beard, white shirt with the sleeves showing, brown waistcoat, blue-grey trousers, brown shoes.

Built from vanilla pieces, as the house rules ask: the body is man_4's (long trousers, arms at the sides), recoloured part by
part into Palm's palette; the head is either man_4's reshaped into curls (V1) or Steven's fuller hair in auburn (V2). Both
get the beard. Nine 16x32 frames in the usual order: down, up, left, down walk x2, up walk x2, left walk x2.

The owner picked V1 (2026-12-26).

usage: .venv/bin/python -B dev_scripts/palm_sprite/palm.py [--write]
writes out/palm_v1.png, out/palm_v2.png (the sheets) and out/compare.png (both beside the intro picture, 6x). With --write it
also writes V1 to graphics/object_events/pics/people/prof_palm.png and graphics/object_events/palettes/prof_palm.pal
(OBJ_EVENT_GFX_PROF_PALM). If the owner touches those files up by hand, don't rerun --write."""
import sys
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(HERE, 'out')
PEOPLE = os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'people')

PAL = [
    (115, 197, 164),                                            # 0 transparent
    (255, 213, 180), (255, 197, 148), (222, 148, 115), (123, 65, 65),  # 1-4 skin, as vanilla
    (214, 156, 106), (180, 115, 74), (98, 57, 41),              # 5-7 hair and beard, the intro's browns
    (148, 98, 65), (115, 74, 49), (74, 49, 24),                 # 8-10 waistcoat, belt and shoes
    (205, 205, 213),                                            # 11 shirt shade
    (123, 131, 156), (82, 90, 115),                             # 12-13 trousers
    (255, 255, 255),                                            # 14 white
    (32, 32, 49),                                               # 15 outline, eyes
]

KIND = {0: 'down', 3: 'down', 4: 'down', 1: 'up', 5: 'up', 6: 'up', 2: 'side', 7: 'side', 8: 'side'}
DY = {0: 0, 1: 0, 2: 0, 3: 1, 4: 1, 5: 1, 6: 1, 7: 1, 8: 1}
# last row of the head in man_4's frame 0 / 1 / 2 coordinates
HEAD_END = {'down': 20, 'up': 20, 'side': 22}
SHOES_FROM = 28
# columns that are waistcoat rather than sleeve; side frames list the sleeve instead
VEST_COLS = range(4, 12)
SIDE_ARM = {2: range(5, 9), 7: range(5, 9), 8: range(6, 10)}


def load(name):
    im = Image.open(os.path.join(PEOPLE, name + '.png'))
    px = im.load()
    return [[[px[f * 16 + x, y] for x in range(16)] for y in range(32)] for f in range(9)]


def body(frame, f):
    """Recolour man_4's body (everything below the head) into Palm's clothes."""
    kind, dy = KIND[f], DY[f]
    out = [row[:] for row in frame]
    top = HEAD_END[kind] + dy + 1
    for y in range(top, 32):
        for x in range(16):
            c = frame[y][x]
            if c in (0, 1, 2, 3, 4, 15):
                continue
            if c == 7:
                edge = any(not (0 <= x + dx < 16 and 0 <= y + ey < 32) or frame[y + ey][x + dx] == 0
                           for dx, ey in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                out[y][x] = 15 if edge else 13
            elif c == 6:
                out[y][x] = 12
            elif y >= SHOES_FROM:
                out[y][x] = {9: 9, 12: 8, 10: 13, 11: 11, 13: 15}[c]
            else:
                vest = (x not in SIDE_ARM[f]) if kind == 'side' else (x in VEST_COLS)
                if vest:
                    out[y][x] = {11: 8, 12: 9, 13: 10, 9: 9, 10: 10}[c]
                else:
                    out[y][x] = {11: 14, 12: 11, 13: 13, 9: 11, 10: 13}[c]
    return out


def hexrow(s):
    return [None if ch == '?' else (0 if ch == '.' else int(ch, 16)) for ch in s]


def patch(frame, rows, dy):
    for y, s in rows.items():
        assert len(s) == 16, (y, s)
        for x, c in enumerate(hexrow(s)):
            if c is not None:
                frame[y + dy][x] = c


# ---- the beard and collar, shared by both heads (rows in frame 0/1/2 coordinates) ----
BEARD = {
    'down': {
        19: '???76??????67???',
        20: '...7767777677...',
        21: '?????776677?????',
    },
    'up': {},
    'side': {
        20: '...477667777f...',
        21: '....7766677f....',
        22: '.....7767ff.....',
    },
}

# ---- the torso, drawn over man_4's for each frame: white sleeves and collar, brown waistcoat, belt (absolute rows) ----
TORSO = {
    0: {21: '..dee766667eed..',
        22: '.dee9aeeeea9eed.',
        23: '.d4e889ee99ae4d.',
        24: '.423889999aa324.',
        25: '.433899999aa334.',
        26: '..4daaaaaaaad4..'},
    1: {21: '..de99eeee99ed..',
        22: '.dee99999999eed.',
        23: '.d4e99999999e4d.',
        24: '.4238999999a324.',
        25: '.4338999999a334.',
        26: '..4daaaaaaaad4..'},
    2: {23: '....deeeb99a....',
        24: '....89e44e9a....',
        25: '....894224aa....',
        26: '....aa4334aa....'},
    3: {22: '.42ee766667ed...',
        23: '.43d9aeeeea9ed..',
        24: '..4d889ee99aed..',
        25: '...d8899999add..',
        26: '...daaaaaaa4224.',
        27: '...fddccccd4334.'},
    5: {22: '..4e99eeee99e...',
        23: '.42e99999999ed..',
        24: '.43d8999999ad...',
        25: '..4d8999999dd...',
        26: '...daaaaaaa4224.',
        27: '...fddccccd4334.'},
    7: {24: '....deeeb99a....',
        25: '....8e44e99a....',
        26: '....8422499a....',
        27: '...fa4334aaff...'},
    8: {24: '....deeeb99a....',
        25: '....89ee44aa....',
        26: '....8994224a....',
        27: '...faaa4334af...'},
}
TORSO[4] = {y: r[::-1] for y, r in TORSO[3].items()}  # the second step is the first, mirrored
TORSO[6] = {y: r[::-1] for y, r in TORSO[5].items()}


# ---- V1: man_4's head, curled ----
CURLS_V1 = {
    'down': {
        10: '.....77..77.....',
        11: '....75577557....',
        12: '...7566556657...',
        13: '..756665566657..',
        14: '..765567655677..',
        15: '.77665766566777.',
        16: '.76771177117767.',
        17: '7417211111127147',
    },
    'up': {
        10: '.....77..77.....',
        11: '....75577557....',
        12: '...7566556657...',
        13: '..756665566657..',
        14: '..765567655677..',
        15: '.76657665667567.',
        16: '.77566576656677.',
        17: '7776567666576777',
        18: '.77667766776677.',
        19: '..777677776777..',
    },
    'side': {
        10: '......77.77.....',
        11: '....775775577...',
        12: '...7566566657...',
        13: '..7566655666557.',
        14: '..7766566656657.',
        15: '..7665765657667.',
        16: '..7176656756677.',
        17: '..411173766577..',
        18: '..411f237765777.',
    },
}


def head_v1(m4, f):
    kind, dy = KIND[f], DY[f]
    fr = [row[:] for row in m4[f]]
    if kind == 'up':  # the nape is drawn in black on man_4; Palm's is hair
        for y in range(0, HEAD_END['up'] + dy + 3):
            fr[y] = [7 if c == 15 else c for c in fr[y]]
    patch(fr, CURLS_V1[kind], dy)
    return fr


def head_v2(m4, st, f):
    """Steven's hair (b, c, d) in auburn on man_4's body. """
    kind, dy = KIND[f], DY[f]
    fr = [row[:] for row in m4[f]]
    sdy = 0  # Steven's side head is a row higher than man_4's: it keeps its rows and man_4's neck fills the gap
    end = HEAD_END[kind] + dy
    for y in range(0, 32):
        if y <= end:
            fr[y] = [0] * 16
    for y in range(0, end + 1 - (1 if kind == 'side' else 0)):
        for x in range(16):
            c = st[f][y][x]
            c = {11: 5, 12: 6, 13: 7, 15: 7}.get(c, c)
            fr[y + sdy][x] = c
    if kind == 'down':  # Steven's eyes are drawn in his hair colour
        for y in (18, 19):
            for x in (6, 9):
                fr[y + dy][x] = 15
    if kind == 'side':
        for y in (18, 19):
            fr[y + dy][5] = 15
    return fr


def build(variant):
    m4, st = load('man_4'), load('steven')
    frames = []
    for f in range(9):
        kind, dy = KIND[f], DY[f]
        fr = body(m4[f], f)
        hd = head_v1(m4, f) if variant == 1 else head_v2(m4, st, f)
        for y in range(HEAD_END[kind] + dy + 1):
            fr[y] = hd[y]
        patch(fr, TORSO[f], 0)
        patch(fr, BEARD[kind], dy)
        frames.append(fr)
    return frames


def sheet(frames):
    im = Image.new('P', (144, 32))
    im.putpalette([v for c in PAL for v in c])
    px = im.load()
    for f, fr in enumerate(frames):
        for y in range(32):
            for x in range(16):
                px[f * 16 + x, y] = fr[y][x]
    return im


def main():
    os.makedirs(OUT, exist_ok=True)
    sheets = {v: sheet(build(v)) for v in (1, 2)}
    for v, im in sheets.items():
        im.save(os.path.join(OUT, 'palm_v%d.png' % v))
    if '--write' in sys.argv:
        sheets[1].save(os.path.join(PEOPLE, 'prof_palm.png'), bits=4)
        with open(os.path.join(ROOT, 'graphics', 'object_events', 'palettes', 'prof_palm.pal'), 'w', newline='\r\n') as f:
            f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in PAL))
    # compare: intro picture, then each sheet in the order down, left, right, up and a walk cycle
    S = 6
    intro = Image.open(os.path.join(ROOT, 'graphics', 'birch_speech', 'birch.png')).convert('RGBA')
    W = 64 * S + 20 + 16 * 7 * S
    out = Image.new('RGBA', (W, max(64 * S, 2 * 32 * S + 30)), PAL[0] + (255,))
    out.alpha_composite(intro.resize((64 * S, 64 * S), Image.NEAREST), (0, 0))
    for i, v in enumerate((1, 2)):
        rgba = sheets[v].convert('RGBA')
        frames = [rgba.crop((f * 16, 0, f * 16 + 16, 32)) for f in range(9)]
        frames.insert(3, frames[2].transpose(Image.FLIP_LEFT_RIGHT))  # right = left flipped
        order = [0, 2, 3, 1, 4, 5, 8]  # down, left, right, up, down walk x2, left walk
        for j, k in enumerate(order):
            out.alpha_composite(frames[k].resize((16 * S, 32 * S), Image.NEAREST),
                                (64 * S + 20 + j * 16 * S, i * (32 * S + 30)))
    out.save(os.path.join(OUT, 'compare.png'))


if __name__ == '__main__':
    main()
