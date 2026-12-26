"""Options sheets for the owner: how a run through the Battle Garden could go (mockups/garden_routes.png), and three luck challenges
Cassia could run at the Juran City casino (mockups/cassia_table.png). Diagrams only: the gardens get real tile mockups once a route is picked.

    .venv/bin/python -B dev_scripts/battle_garden/options.py
"""
import os
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
F = ImageFont.truetype('/Library/Fonts/Arial Unicode.ttf', 13)
FB = ImageFont.truetype('/Library/Fonts/Arial Unicode.ttf', 17)
BG, INK, SOFT = (34, 44, 36), (236, 240, 226), (170, 186, 170)
GARDEN = {'orchid': (214, 110, 170), 'rain': (60, 140, 70), 'chinese': (196, 70, 60), 'japanese': (120, 160, 110), 'mangrove': (90, 130, 120),
          'herb': (170, 170, 70), 'glass': (120, 190, 210), 'meadow': (150, 200, 110), 'pond': (80, 140, 200), 'spring': (240, 170, 200),
          'summer': (110, 190, 90), 'autumn': (220, 130, 60), 'winter': (190, 210, 230)}


def wrap(d, x, y, text, width, font=F, fill=INK):
    line = ''
    for w in text.split():
        if d.textlength(line + w, font=font) > width: d.text((x, y), line, font=font, fill=fill); y += 17; line = ''
        line += w + ' '
    d.text((x, y), line, font=font, fill=fill); return y + 17


def box(d, x, y, w, h, colour, label, sub=''):
    d.rounded_rectangle((x, y, x + w, y + h), 8, fill=colour, outline=(20, 24, 20), width=2)
    dark = sum(colour) < 330
    d.text((x + 8, y + 6), label, font=F, fill=(250, 250, 245) if dark else (20, 24, 20))
    if sub: d.text((x + 8, y + 24), sub, font=F, fill=(230, 230, 225) if dark else (40, 44, 40))


def arrow(d, x0, y0, x1, y1):
    d.line((x0, y0, x1, y1), fill=INK, width=3)
    d.polygon([(x1, y1), (x1 - 8, y1 - 5), (x1 - 8, y1 + 5)] if x1 > x0 else [(x1, y1), (x1 - 5, y1 - 8), (x1 + 5, y1 - 8)], fill=INK)


def routes():
    o = Image.new('RGB', (1180, 900), BG); d = ImageDraw.Draw(o)
    d.text((20, 14), 'The Battle Garden: three ways a set could run', font=FB, fill=INK)
    wrap(d, 20, 40, 'Today a set is one square field of tall grass, then seven battles in a borrowed Battle Tower room. In each of these you walk through a chain of gardens instead, one gate to the next. The gardens are the Tosa Reserve\'s show gardens, planted by its Rangers, so each one is a habitat or a Singapore garden. Shown with a full set of seven battles; the Head Gardener ends sets 3 and 7 in the last garden.', 1130, fill=SOFT)
    y = 120
    # A
    d.text((20, y), 'A  Catch first, then battle (today\'s rules, new places)', font=FB, fill=INK); y += 28
    wrap(d, 20, y, 'Four gardens to catch in, one after another, with rarer Pokémon in the later ones and the same 15 Park Balls and step limit for the lot. Then a second path of seven pavilions, a battle in each.', 1130, fill=SOFT); y += 42
    names = [('meadow', 'Meadow', 'catch'), ('pond', 'Lotus pond', 'catch'), ('rain', 'Rainforest', 'catch'), ('orchid', 'Orchid garden', 'catch, rarest')]
    for i, (k, n, s) in enumerate(names):
        box(d, 20 + i * 140, y, 124, 50, GARDEN[k], n, s)
        if i: arrow(d, 20 + i * 140 - 16, y + 25, 20 + i * 140 - 2, y + 25)
    arrow(d, 560 - 16, y + 25, 572, y + 25)
    for i in range(7):
        box(d, 580 + i * 84, y, 72, 50, (150, 120, 90) if i < 6 else GARDEN['glass'], 'Pavilion' if i < 6 else 'Glass-', str(i + 1) if i < 6 else 'house')
    y += 84
    # B
    d.text((20, y), 'B  A garden for every battle (recommended)', font=FB, fill=INK); y += 28
    wrap(d, 20, y, 'Seven gardens. Each has a bed or two to catch from, a few Park Balls, and a Trainer at the gate to the next garden. Your team grows as you go, and the Trainers bring as many Pokémon as you have. You can swap a Pokémon for a new catch in any garden. It changes the rules most, and is the most fun to walk through.', 1130, fill=SOFT); y += 60
    names = [('meadow', 'Meadow', '4 balls'), ('pond', 'Lotus pond', '3 balls'), ('herb', 'Kampong herbs', '2 balls'), ('chinese', 'Chinese garden', '2 balls'),
             ('rain', 'Rainforest', '2 balls'), ('mangrove', 'Mangrove walk', '2 balls'), ('orchid', 'Orchid garden', 'Head Gardener')]
    for i, (k, n, s) in enumerate(names):
        box(d, 20 + i * 162, y, 146, 62, GARDEN[k], n, s)
        d.text((24 + i * 162, y + 42), 'catch, then battle' if i < 6 else 'sets 3 and 7', font=F, fill=(250, 250, 245) if sum(GARDEN[k]) < 330 else (30, 34, 30))
        if i: arrow(d, 20 + i * 162 - 15, y + 31, 20 + i * 162 - 2, y + 31)
    y += 96
    # C
    d.text((20, y), 'C  Four seasons', font=FB, fill=INK); y += 28
    wrap(d, 20, y, 'Four gardens, one for each of the court\'s seasons. You catch in each and battle twice in its pavilion, and the battle stays in that garden\'s season instead of turning every two turns. The glasshouse at the end has all four, turning as now.', 1130, fill=SOFT); y += 42
    names = [('spring', 'Spring', 'blossom: 2 battles'), ('summer', 'Summer', 'lotus: 2 battles'), ('autumn', 'Autumn', 'maples: 2 battles'), ('winter', 'Winter', 'pines: 1 battle'), ('glass', 'Glasshouse', 'Head Gardener')]
    for i, (k, n, s) in enumerate(names):
        box(d, 20 + i * 200, y, 180, 50, GARDEN[k], n, s)
        if i: arrow(d, 20 + i * 200 - 18, y + 25, 20 + i * 200 - 2, y + 25)
    y += 84
    d.text((20, y), 'Garden ideas, to pick from for any of them', font=FB, fill=INK); y += 26
    ideas = ['Orchid garden: the national flower, rows of orchids under arches (the game is called Orchid, after all)', 'Lotus pond: stepping stones and lily pads, Lotad and Surskit',
             'Chinese garden: a moon gate, a red pavilion, a stone bridge', 'Rainforest: tall trees, a boardwalk, a waterfall', 'Mangrove walk: a boardwalk over the roots at low tide',
             'Kampong herbs: lemongrass, pandan and chilli in raised beds by a wooden house', 'Glasshouse: a cool dome of ferns and mist, like the Cloud Forest', 'Japanese garden: raked gravel and a teahouse, as the Garden\'s hall outside already is']
    for t in ideas: y = wrap(d, 34, y, '• ' + t, 1110)
    out = os.path.join(HERE, 'mockups', 'garden_routes.png'); o.save(out); print(out)


def table():
    o = Image.new('RGB', (1180, 700), (44, 24, 30)); d = ImageDraw.Draw(o)
    d.text((20, 14), 'Cassia\'s table: three luck challenges for the Juran City casino', font=FB, fill=INK)
    wrap(d, 20, 40, 'Cassia is the casino\'s new manager, the city\'s choice after Tycoon Lee. Her challenge is a room off the casino floor: a run of battles against her croupiers, then her. You win coins, and the first full run wins a prize from her. Each idea below is a different way luck comes in.', 1130, fill=SOFT)
    shot = '/private/tmp/claude-501/s/989566156548/scratchpad/s13/silver_battle.png'
    bg = Image.open(shot).convert('RGB') if os.path.exists(shot) else Image.new('RGB', (240, 160), (200, 200, 200))
    cols = [('A  The cards (recommended)', 'Before each battle she deals three cards face down and you turn one over. Each card is a rule for that battle, for both sides: The Sun (harsh sun), The Tower (Trick Room), The Moon (every move can miss), The Wheel (your lead Pokémon is swapped at random), The Star (both sides heal at the end of each turn), and so on. Her own battle uses all three.'),
            ('B  The wheel', 'The lucky wheel above the arena spins every third turn and lands on something new: a weather, a terrain, Gravity, Trick Room, or every Pokémon\'s stats reset. Nobody can plan for more than two turns. It reuses the casino\'s wheel.'),
            ('C  High stakes', 'You bet coins before each battle, and pull a slot machine for your team: three reels, three rental Pokémon. Win and the pot doubles, and you can walk away or bet it all on the next. Her battle is double or nothing.')]
    for i, (t, about) in enumerate(cols):
        x = 20 + i * 386
        d.text((x, 110), t, font=FB, fill=INK)
        b = bg.resize((360, 240), Image.NEAREST); bd = ImageDraw.Draw(b)
        if i == 0:
            for k in range(3):
                cx = 60 + k * 90; bd.rounded_rectangle((cx, 40, cx + 60, 130), 6, fill=(230, 189, 65) if k != 1 else (250, 250, 250), outline=(32, 24, 40), width=3)
                if k == 1: bd.text((cx + 12, 70), 'The\nSun', font=F, fill=(205, 57, 82))
                else: bd.ellipse((cx + 20, 75, cx + 40, 95), fill=(164, 123, 32))
        elif i == 1:
            bd.ellipse((120, 20, 240, 140), fill=(240, 220, 160), outline=(60, 20, 30), width=4)
            for k, c in enumerate([(205, 57, 82), (90, 160, 220), (240, 200, 60), (110, 190, 90), (160, 90, 200), (240, 140, 60)]):
                bd.pieslice((124, 24, 236, 136), k * 60, k * 60 + 60, fill=c)
            bd.text((160, 140), 'Trick Room!', font=F, fill=(60, 20, 30))
        else:
            for k in range(3):
                cx = 70 + k * 80; bd.rectangle((cx, 50, cx + 64, 120), fill=(250, 245, 230), outline=(60, 20, 30), width=3)
                bd.text((cx + 10, 76), ['Pikachu', 'Seviper', 'Snorlax'][k], font=F, fill=(60, 20, 30))
            bd.rectangle((100, 14, 260, 40), fill=(250, 245, 230), outline=(60, 20, 30), width=2); bd.text((128, 18), 'Pot: 400 coins', font=F, fill=(60, 20, 30))
        o.paste(b, (x, 140)); wrap(d, x, 396, about, 360)
    out = os.path.join(HERE, 'mockups', 'cassia_table.png'); o.save(out); print(out)


if __name__ == '__main__':
    routes(); table()
