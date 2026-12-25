"""Cassia's tarot deck: Pokémon tarot cards for her table at the Juran City casino (docs/orchid/battle_garden_and_cassia.md).

Each card is 64x96, the size of two OAM sprites stacked: a frame in Cassia's colours (its own palette, the panel's sky swapped per
card) with the Pokémon's own 64x64 battle sprite over it in the Pokémon's palette. The numeral is a Roman numeral; the name on the
plate is in the game's invented script (dev_scripts/gateways/sign_font.txt), like every other piece of writing in the world. The
card's English name is only ever said in the text box.

Before the battle she deals three face down ("Which card speaks to you?"), you pick one, and she names it ("Ahh... The Sun.") with a
short line of her own (LINES). In battle the text only states the effect. Every three turns you draw again, and the new card takes
the old one's place (the owner's rules, 25 December 2026).

Writes mockups/tarot_deck.png (every card and the back) and mockups/tarot_screens.png (the deal, the pick, the battle, the redraw).

    .venv/bin/python -B dev_scripts/cassia_table/tarot.py [install]      install: graphics/tarot, for src/tarot.c
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'orchid_ui'))
import gamefont                                                         # noqa: E402

S = '/private/tmp/claude-501/s/989566156548/scratchpad'
F = ImageFont.truetype('/Library/Fonts/Arial Unicode.ttf', 13); FB = ImageFont.truetype('/Library/Fonts/Arial Unicode.ttf', 17)


def hx(h): return tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))


# Cassia's colours, from her sprite (dev_scripts/sevii/cassia.py): plum, slate, gold, cream
PLUM, PLUM2, INK = hx('4a4a5a'), hx('7b738b'), hx('20202c')
GOLD, GOLD2, GOLD3 = hx('f6de7b'), hx('e6bd41'), hx('a47b20')
CREAM, CREAM2 = hx('fff6de'), hx('e6d5b4')

# number, name (said in the text box), Pokémon, sky (top, horizon), the rule, for both sides, for that battle
DECK = [
    (0, 'The Fool', 'psyduck', ('a4d5f6', 'e6f6ff'), 'Wonder Room: every Pokémon\'s Defence and Sp. Def swap'),
    (1, 'The Magician', 'alakazam', ('8b6ab4', 'c5a4de'), 'Magic Room: held items do nothing'),
    (2, 'The High Priestess', 'xatu', ('39417b', '7b83c5'), 'Psychic Terrain'),
    (3, 'The Empress', 'bellossom', ('83c55a', 'd5f6a4'), 'Grassy Terrain'),
    (4, 'The Emperor', 'tyranitar', ('b48b5a', 'e6cd94'), 'A sandstorm'),
    (5, 'The Hierophant', 'claydol', ('9c8bb4', 'd5cde6'), 'Gravity: nothing flies or levitates, and moves hit more often'),
    (6, 'The Lovers', 'luvdisc', ('f6a4c5', 'ffe6ee'), 'Every Pokémon gets back a little HP each turn'),
    (7, 'The Chariot', 'rapidash', ('31417b', '6a83c5'), 'Sometimes a Pokémon moves first, out of turn'),
    (8, 'Strength', 'machamp', ('cd5a4a', 'f6a483'), 'Critical hits come twice as often'),
    (9, 'The Hermit', 'shuckle', ('5a6a62', 'a4b4a4'), 'Nobody can switch out'),
    (10, 'Wheel of Fortune', 'spinda', ('e6bd41', 'fff6b4'), 'Two cards: she turns a second one face up, and both hold'),
    (13, 'Death', 'banette', ('31293f', '6a6283'), 'A Perish Song on the first turn'),
    (16, 'The Tower', 'bronzong', ('4a5a7b', '9cacc5'), 'Trick Room: the slowest move first'),
    (17, 'The Star', 'starmie', ('292f62', '6a62a4'), 'Misty Terrain'),
    (18, 'The Moon', 'lunatone', ('1c2441', '4a5a8b'), 'Every move can miss'),
    (19, 'The Sun', 'solrock', ('f6833f', 'ffde83'), 'Harsh sunlight'),
    (20, 'Judgement', 'absol', ('6a7383', 'c5cdd5'), 'Stat changes wear off at the end of each turn'),
    (21, 'The World', 'jirachi', ('3f8bb4', 'a4e6f6'), 'Cassia\'s own card: all three of hers at once'),
]


# What Cassia says once you've picked: "Ahh... <the card>." and then one short line (the owner's wording for the first part)
LINES = {
    'The Fool': 'Everything\'s upside down, and you look so pleased about it.',
    'The Magician': 'Whatever you\'re holding, it\'s only for show now.',
    'The High Priestess': 'She knows what you\'ll do next. So do I.',
    'The Empress': 'Let the garden do the work for once.',
    'The Emperor': 'He hates to be kept waiting. Mind the sand.',
    'The Hierophant': 'Feet on the ground, everyone. Those are the rules.',
    'The Lovers': 'Be kind to each other. A little, anyway.',
    'The Chariot': 'Somebody\'s in a hurry.',
    'Strength': 'Hit where it hurts, and it\'ll hurt twice.',
    'The Hermit': 'Nobody leaves. Make yourself comfortable.',
    'Wheel of Fortune': 'Why stop at one?',
    'Death': 'Don\'t look so worried. It only means change.',
    'The Tower': 'Everything topples, and the slowest go first.',
    'The Star': 'Something gentle, for a change.',
    'The Moon': 'Nothing\'s quite where it seems tonight.',
    'The Sun': 'Bright, isn\'t it? Try not to squint.',
    'Judgement': 'Whatever you build up, it won\'t last.',
    'The World': 'Mine, I\'m afraid. All of it.',
}


# ---------------------------------------------------------------- the invented script, for the name plate
def sign_font():
    g, cur = {}, None
    for line in open(os.path.join(ROOT, 'dev_scripts', 'gateways', 'sign_font.txt')):
        line = line.rstrip('\n')
        if line.startswith('//') or not line: continue
        if line.startswith(':'): cur = line[1:]; g[cur] = []; continue
        g[cur].append(line)
    return g


GLYPH = sign_font()
SOUND = {'b': 'v', 'c': 'k', 'g': 'k', 'p': 'f', 'w': 'u', 'y': 'i', 'j': 'd', 'x': 'k', 'z': 's', 'q': 'k'}


def script(word):
    """A name in the invented script, at half height (7 rows to 4: every other row, plus the last), so it fits the plate."""
    rows = [[] for _ in range(4)]
    for ch in word.lower():
        if ch == ' ':
            for r in rows: r.append('..')
            continue
        ch = SOUND.get(ch, ch)
        if ch not in GLYPH: continue
        gl = GLYPH[ch]; w = len(gl[0]); keep = [gl[0], gl[2], gl[4], gl[6]]
        for r, k in zip(rows, keep): r.append(k.ljust(w, '.') + '.')
    return [''.join(r) for r in rows]


# ---------------------------------------------------------------- numerals, drawn as 3x5 pixel strokes
NUM = {'I': ['#', '#', '#', '#', '#'], 'V': ['#.#', '#.#', '#.#', '#.#', '.#.'], 'X': ['#.#', '#.#', '.#.', '#.#', '#.#'], '0': ['.#.', '#.#', '#.#', '#.#', '.#.']}


def roman(n):
    if n == 0: return '0'
    out = ''
    for v, s in ((10, 'X'), (9, 'IX'), (5, 'V'), (4, 'IV'), (1, 'I')):
        while n >= v: out += s; n -= v
    return out


def blit(px, x, y, rows, col):
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c == '#': px[x + i, y + j] = col


def width(rows): return len(rows[0])


# ---------------------------------------------------------------- the Pokémon: the B frame (second frame) of its own battle sprite, in its palette
def mon(species):
    d = os.path.join(ROOT, 'graphics', 'pokemon', species)
    png = next(p for p in ('anim_front_gba.png', 'anim_front.png', 'front.png') if os.path.exists(os.path.join(d, p)))
    pal = next(p for p in ('normal_gba.pal', 'normal.pal') if os.path.exists(os.path.join(d, p)))
    cols = [tuple(map(int, l.split())) for l in open(os.path.join(d, pal)).read().split('\n')[3:19]]
    im = Image.open(os.path.join(d, png))
    im = im.crop((0, 64, 64, 128)) if im.size[1] >= 128 and im.crop((0, 64, 64, 128)).getbbox() else im.crop((0, 0, 64, 64))   # the B frame
    out = Image.new('RGBA', (64, 64))
    src, dst = im.load(), out.load()
    for y in range(64):
        for x in range(64):
            v = src[x, y]
            if v: dst[x, y] = cols[v] + (255,)
    return out


# ---------------------------------------------------------------- one card, 64x96
def frame(sky_top, sky_low):
    c = Image.new('RGBA', (64, 96)); d = ImageDraw.Draw(c)
    d.rectangle((0, 0, 63, 95), fill=INK)                              # the card's rim
    d.rectangle((1, 1, 62, 94), fill=GOLD2)
    d.line((1, 1, 62, 1), fill=GOLD); d.line((1, 1, 1, 94), fill=GOLD)   # lit top and left
    d.line((62, 2, 62, 94), fill=GOLD3); d.line((2, 94, 62, 94), fill=GOLD3)
    d.rectangle((3, 3, 60, 92), fill=CREAM)
    d.line((3, 92, 60, 92), fill=CREAM2); d.line((60, 3, 60, 92), fill=CREAM2)
    # the sky panel: top colour, a horizon band, and the lower colour, flat
    d.rectangle((6, 12, 57, 77), fill=PLUM)
    d.rectangle((7, 13, 56, 76), fill=hx(sky_top))
    d.rectangle((7, 52, 56, 76), fill=hx(sky_low))
    d.line((7, 51, 56, 51), fill=tuple((a + b) // 2 for a, b in zip(hx(sky_top), hx(sky_low))))
    # the name plate, with a gold rule either side
    d.rectangle((6, 80, 57, 89), fill=CREAM2); d.rectangle((7, 81, 56, 88), fill=CREAM)
    # corners: small gold diamonds
    for x, y in ((5, 5), (58, 5), (5, 90), (58, 90)): d.polygon([(x, y - 2), (x + 2, y), (x, y + 2), (x - 2, y)], fill=GOLD2)
    return c


def card(entry):
    n, name, species, sky, _ = entry
    c = frame(*sky); px = c.load()
    num = roman(n); glyphs = [NUM[ch] for ch in num]; w = sum(width(g) + 1 for g in glyphs) - 1; x = 32 - w // 2
    for g in glyphs: blit(px, x, 5, g, PLUM); x += width(g) + 1
    if name in ('The Moon', 'The Star', 'Death', 'The High Priestess'):          # a few stars in the night skies
        for sx, sy in ((11, 17), (50, 20), (44, 15), (15, 40), (53, 45), (24, 23)): px[sx, sy] = CREAM
    # the Pokémon, centred on its own outline and standing on the horizon, clipped to the panel
    m = mon(species); bb = m.getbbox(); m = m.crop(bb); mw, mh = m.size
    ox = 32 - mw // 2; oy = 77 - mh if mh < 60 else 13 + (60 - mh) // 2
    oy = max(oy, 13 - max(0, mh - 64))
    panel = Image.new('RGBA', (64, 96))
    if name == 'The Lovers':                                             # two Luvdisc, nose to nose: the left one mirrored
        l = m.transpose(Image.FLIP_LEFT_RIGHT); panel.paste(l, (31 - mw, 34), l); panel.paste(m, (33, 34), m)
    elif name == 'The Chariot':                                          # too wide for the panel, and it faces right: keep the head, lose the tail
        panel.paste(m, (57 - mw, 76 - mh), m)
    else:
        panel.paste(m, (ox, oy), m)
    mask = Image.new('L', (64, 96)); ImageDraw.Draw(mask).rectangle((7, 13, 56, 76), fill=255)
    c.paste(panel, (0, 0), Image.composite(panel, Image.new('RGBA', (64, 96)), mask))
    words = name.replace('The ', '').replace('Wheel of Fortune', 'Fortune').split()
    rows = script(' '.join(words))
    if width(rows) > 48: rows = script(words[-1])                          # long names keep their last word
    sw = width(rows); blit(px, 32 - sw // 2, 83, rows, PLUM)
    return c


def back():
    c = frame('7b738b', '7b738b'); d = ImageDraw.Draw(c); px = c.load()
    d.rectangle((6, 12, 57, 89), fill=PLUM); d.rectangle((7, 13, 56, 88), fill=PLUM2)
    d.rectangle((3, 3, 60, 10), fill=CREAM)
    # a diamond of gold round a Poké Ball eye: Cassia's "gold spot"
    d.polygon([(32, 20), (52, 50), (32, 80), (12, 50)], fill=PLUM)
    d.polygon([(32, 23), (49, 50), (32, 77), (15, 50)], fill=PLUM2)
    d.ellipse((22, 40, 42, 60), fill=GOLD3); d.ellipse((22, 40, 41, 59), fill=GOLD2); d.ellipse((23, 41, 39, 56), fill=GOLD)
    d.line((22, 50, 42, 50), fill=GOLD3, width=2); d.ellipse((29, 47, 35, 53), fill=CREAM, outline=GOLD3)
    for x, y in ((14, 20), (50, 20), (14, 80), (50, 80), (32, 16), (32, 84)): px[x, y] = GOLD; px[x - 1, y] = px[x + 1, y] = px[x, y - 1] = px[x, y + 1] = GOLD2
    d.rectangle((3, 85, 60, 92), fill=CREAM); d.line((3, 92, 60, 92), fill=CREAM2)
    return c


# ---------------------------------------------------------------- screens
class Cv:
    def __init__(self, im): self.px = im.load()
    def set(self, x, y, c): self.px[x, y] = c


def textbox(im, lines):
    d = ImageDraw.Draw(im)
    d.rectangle((0, 112, 239, 159), fill=hx('6a6a7b')); d.rectangle((2, 114, 237, 157), fill=hx('ffffff')); d.rectangle((3, 115, 236, 156), fill=hx('f6f6f6'))
    for i, l in enumerate(lines): gamefont.draw_text(Cv(im), 10, 118 + i * 16, l, hx('626262'), hx('d5d5cd'))


def shadow(im, x, y, w, h):
    px = im.load()
    for j in range(h):
        for i in range(w):
            if 0 <= x + 3 + i < 240 and 0 <= y + 3 + j < 160: px[x + 3 + i, y + 3 + j] = tuple(v * 3 // 5 for v in px[x + 3 + i, y + 3 + j])


def velvet():
    """Cassia's own table: plum velvet with a gold rail along the far edge, flat, in her colours."""
    im = Image.new('RGB', (240, 160), hx('5a3f6a')); d = ImageDraw.Draw(im)
    d.rectangle((0, 0, 239, 5), fill=hx('31203f')); d.line((0, 6, 239, 6), fill=GOLD3); d.line((0, 7, 239, 7), fill=GOLD2); d.line((0, 8, 239, 8), fill=GOLD3)
    d.rectangle((0, 9, 239, 11), fill=hx('4a3159'))                    # the rail's shadow on the cloth
    for x in range(8, 240, 32):                                        # a faint stitched pattern, every 32 px
        for y in range(24, 112, 32): d.point([(x, y), (x + 1, y), (x, y + 1)], fill=hx('6a4f7b'))
    return im


def pointer():
    im = Image.open(os.path.join(ROOT, 'graphics', 'casino', 'pointer.png'))
    pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, 'graphics', 'casino', 'pointer.pal')).read().split('\n')[3:19]]
    out = Image.new('RGBA', im.size); src, dst = im.load(), out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            if src[x, y]: dst[x, y] = pal[src[x, y]] + (255,)
    return out


def battle_bg():
    shot = os.path.join(S, 's13', 'silver_battle.png')
    return Image.open(shot).convert('RGB').resize((240, 160), Image.NEAREST) if os.path.exists(shot) else Image.new('RGB', (240, 160), (200, 200, 200))


def battle_text(im, lines):
    d = ImageDraw.Draw(im); d.rectangle((0, 112, 239, 159), fill=hx('283050')); d.rectangle((2, 114, 237, 157), fill=hx('f6f6f6'))
    for i, l in enumerate(lines): gamefont.draw_text(Cv(im), 10, 118 + i * 16, l, hx('484848'), hx('d0d0c8'))


def three(im, face=None, ptr=True, y=14):
    for k in range(3):
        x = 24 + k * 68; c = card(face) if (face and k == 1) else back(); yy = y - 5 if (face and k == 1) else y
        shadow(im, x, yy, 64, 96); im.paste(c, (x, yy), c)
    if ptr and not face: p = pointer(); im.paste(p, (112, y + 82), p)


def screens():
    sun = [e for e in DECK if e[1] == 'The Sun'][0]; moon = [e for e in DECK if e[1] == 'The Moon'][0]
    a = velvet(); three(a); textbox(a, ['Cassia: Which card speaks to you?'])
    b = velvet(); three(b, sun); textbox(b, ['Cassia: Ahh... The Sun.', LINES['The Sun']])
    c = battle_bg(); battle_text(c, ['The sunlight turned harsh!'])
    dd = battle_bg(); three(dd, ptr=True, y=8); battle_text(dd, ['Three turns have passed.', 'Cassia: Which card speaks to you?'])
    e = battle_bg(); three(e, moon, y=8); battle_text(e, ['Cassia: Ahh... The Moon.', LINES['The Moon']])
    ff = battle_bg(); battle_text(ff, ['An eerie moonlight makes every', 'move harder to land!'])
    shots = [(a, '1. Before the battle she deals three, face down.'), (b, '2. You pick one. She names it, with a line of her own.'),
             (c, '3. In battle, the text only says what happens.'), (dd, '4. Every three turns, you draw again.'),
             (e, '5. The new card takes the old one\'s place.'), (ff, '6. And the battle goes on under the new rule.')]
    o = Image.new('RGB', (3 * 500 + 20, 2 * 380 + 50), (44, 24, 30)); d = ImageDraw.Draw(o)
    d.text((20, 12), 'Cassia\'s table: a turn of the cards (V2)', font=FB, fill=(236, 240, 226))
    for i, (im, cap) in enumerate(shots):
        x, y = 20 + (i % 3) * 500, 44 + (i // 3) * 380
        o.paste(im.resize((480, 320), Image.NEAREST), (x, y)); d.text((x, y + 328), cap, font=F, fill=(220, 210, 215))
    out = os.path.join(HERE, 'mockups', 'tarot_screens.png'); o.save(out); print(out)


def deck_sheet():
    per = 6; cw, ch = 64 * 3, 96 * 3; rows = (len(DECK) + 1 + per - 1) // per
    o = Image.new('RGB', (20 + per * (cw + 24), 60 + rows * (ch + 110)), (44, 24, 30)); d = ImageDraw.Draw(o)
    d.text((20, 12), 'Cassia\'s tarot deck: 18 cards and the back (V2, B frames, shown 3x). Names on the cards are in the invented script.', font=FB, fill=(236, 240, 226))
    items = [(back(), 'The back', 'Pale, with her gold spot, as in her hand')] + [(card(e), f'{roman(e[0]) if e[0] else "0"}  {e[1]}  ({e[2].title()})', e[4]) for e in DECK]
    for k, (im, t, rule) in enumerate(items):
        x, y = 20 + (k % per) * (cw + 24), 44 + (k // per) * (ch + 110)
        o.paste(im.resize((cw, ch), Image.NEAREST), (x, y), im.resize((cw, ch), Image.NEAREST))
        d.text((x, y + ch + 6), t, font=F, fill=(240, 225, 190))
        line, yy = '', y + ch + 24
        for w in rule.split():
            if d.textlength(line + w, font=F) > cw + 14: d.text((x, yy), line, font=F, fill=(210, 200, 205)); yy += 16; line = ''
            line += w + ' '
        d.text((x, yy), line, font=F, fill=(210, 200, 205))
        if k:
            line, yy = '', yy + 18
            for w in ('"' + LINES[DECK[k - 1][1]] + '"').split():
                if d.textlength(line + w, font=F) > cw + 14: d.text((x, yy), line, font=F, fill=(230, 190, 120)); yy += 16; line = ''
                line += w + ' '
            d.text((x, yy), line, font=F, fill=(230, 190, 120))
    out = os.path.join(HERE, 'mockups', 'tarot_deck.png'); o.save(out); print(out)


# ---------------------------------------------------------------- for the game: graphics/tarot (src/tarot.c)
def indexed(im, path):
    """RGBA to a 16-colour PNG, index 0 see-through"""
    im = im.convert('RGBA'); cols = []
    for p in im.getdata():
        if p[3] and p[:3] not in cols: cols.append(p[:3])
    assert len(cols) <= 15, (path, len(cols))
    out = Image.new('P', im.size); out.putpalette([255, 0, 255] + [v for c in cols for v in c] + [0] * 3 * (15 - len(cols)))
    out.putdata([cols.index(p[:3]) + 1 if p[3] else 0 for p in im.getdata()]); out.save(path)


def mon_layer(entry):
    """the Pokémon as it sits on the card, cut to the panel: 64x64, drawn over the card at (0, 13)"""
    full = card(entry); bare = frame(*entry[3]); layer = Image.new('RGBA', (64, 64))
    fp, bp, lp = full.load(), bare.load(), layer.load()
    for y in range(64):
        for x in range(7, 57):
            if fp[x, y + 13] != bp[x, y + 13] and not (entry[1] in ('The Moon', 'The Star', 'Death', 'The High Priestess') and fp[x, y + 13][:3] == CREAM):
                lp[x, y] = fp[x, y + 13]
    return layer


def face_frame(entry):
    """the card without its Pokémon: what the Pokémon layer goes over"""
    full = card(entry); layer = mon_layer(entry); c = full.copy(); cp, lp = c.load(), layer.load(); bare = frame(*entry[3]).load()
    for y in range(64):
        for x in range(64):
            if lp[x, y][3]: cp[x, y + 13] = bare[x, y + 13]
    return c


def export():
    d = os.path.join(ROOT, 'graphics', 'tarot'); os.makedirs(d, exist_ok=True)
    indexed(back(), os.path.join(d, 'back.png'))
    for k, e in enumerate(DECK):
        indexed(face_frame(e), os.path.join(d, 'card_%02d.png' % k)); indexed(mon_layer(e), os.path.join(d, 'mon_%02d.png' % k))
    print(d)


if __name__ == '__main__':
    deck_sheet(); screens()
    if 'install' in sys.argv[1:]: export()
